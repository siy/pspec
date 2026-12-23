package org.pragmatica.pspec.reading;

import java.nio.charset.StandardCharsets;
import java.util.List;
import java.util.regex.Pattern;
import java.util.stream.Stream;

import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.lang.utils.Causes;
import org.pragmatica.peg.Parser;
import org.pragmatica.peg.PegParser;
import org.pragmatica.peg.cst.ParseResult;
import org.pragmatica.pspec.content.Sharing;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;
import org.pragmatica.pspec.refusal.Refused;


/// Reads specifications: text in, a checked `Spec` or every reason against it out.
public record Language(Parser parser, Vocabulary vocabulary) {
    private static final Pattern SHARED = Pattern.compile("(?m)^guarantees: (\\S+)$");
    private static final Pattern FINAL = Pattern.compile("\\A---\\n(?:(?!---\\n)[^\\n]*\\n)*?state: final\\n");
    private static final Cause NO_RESOURCE = Causes.cause("the grammar is missing from the pspec jar");

    /// A parsed file: its text as the parser saw it, and what the parser made of it.
    private record Parsed(String input, ParseResult result) {
        static Parsed parsed(String input, ParseResult result) {
            return new Parsed(input, result);
        }

        Option<Node> root() {
            return result.isSuccess()
                   ? Option.some(Node.root(result.cst()))
                   : Option.none();
        }
    }

    public static Result<Language> language() {
        return Result.all(resource("pspec.peg").flatMap(PegParser::fromGrammar),
                          resource("vocabulary.tsv").map(Vocabulary::vocabulary))
                     .map(Language::new);
    }

    /// `file` is only a name for messages. `sibling` finds the text of another file beside it, by name.
    public Result<Spec> read(String file, String text, Fn1<Option<String>, String> sibling) {
        var shared = Option.from(SHARED.matcher(text)
                                       .results()
                                       .map(match -> match.group(1) + ".guarantees.md")
                                       .findFirst());
        var sharedText = shared.flatMap(sibling);
        var missing = shared.filter(_ -> sharedText.isEmpty())
                            .map(name -> Refusal.refusal(Fault.GUARANTEES_FILE,
                                                         file,
                                                         1,
                                                         "the guarantees file " + name + " was not found"));
        var onText = Stream.concat(missing.stream(),
                                   TextRules.textRules(file,
                                                       text,
                                                       sharedText.or(""),
                                                       vocabulary).refusals().stream())
                           .toList();
        var parsed = parse(text);
        var sharedRoot = sharedText.map(this::parse).flatMap(Parsed::root);

        return parsed.root()
                     .fold(() -> Refused.refused(Stream.concat(onText.stream(),
                                                               syntax(file, parsed)).toList()).<Spec> result(),
                           root -> check(file,
                                         root,
                                         sharedRoot,
                                         onText,
                                         FINAL.matcher(text).find()));
    }

    private Result<Spec> check(String file, Node root, Option<Node> sharedRoot, List<Refusal> onText, boolean isFinal) {
        var shared = sharedRoot.map(Declared::declared).or(Declared.NOTHING);
        var draft = Draft.draft(root);
        var resolved = Resolver.resolver(file, draft, shared).resolve();
        var all = Refused.inFileOrder(Stream.of(onText,
                                                TreeRules.treeRules(file, root, draft, shared, vocabulary).refusals(),
                                                resolved.refusals())
                                            .flatMap(List::stream)
                                            .toList());
        var refused = !all.isEmpty() && (isFinal || all.stream()
                                                       .anyMatch(refusal -> refusal.fault()
                                                                                   .reach() == Fault.Reach.FILE));

        return refused
               ? Refused.refused(all).result()
               : Result.success(Spec.spec(draft.title(), !isFinal, all, resolved.process(), content(root, sharedRoot)));
    }

    private static Fields content(Node root, Option<Node> shared) {
        var own = Contents.contents(root, shared).read();

        return shared.map(node -> Contents.contents(node,
                                                    Option.none())
                                          .read())
                     .fold(() -> own,
                           all -> Sharing.withShared(own, all));
    }

    private Parsed parse(String text) {
        var input = "\n" + text + "\n";

        return Parsed.parsed(input, parser.parse(input, 1));
    }

    private static Stream<Refusal> syntax(String file, Parsed parsed) {
        return parsed.result()
                     .diagnostics()
                     .stream()
                     .limit(1)
                     .map(diagnostic -> {
                              int line = Node.lineOf(parsed.input(),
                                                     diagnostic.offset());

                              return Refusal.refusal(Fault.SYNTAX,
                                                     file,
                                                     line,
                                                     "not understood: `" + lineText(parsed.input(),
                                                                                    line)
                                                    + "` (" + diagnostic.message()
                                                    + ")");
                          });
    }

    private static String lineText(String input, int line) {
        return input.lines()
                    .skip(line)
                    .findFirst()
                    .orElse("")
                    .strip();
    }

    private static Result<String> resource(String name) {
        return Option.option(Language.class.getResourceAsStream("/org/pragmatica/pspec/" + name))
                     .toResult(NO_RESOURCE)
                     .flatMap(stream -> Result.lift(() -> new String(stream.readAllBytes(),
                                                                     StandardCharsets.UTF_8)));
    }
}
