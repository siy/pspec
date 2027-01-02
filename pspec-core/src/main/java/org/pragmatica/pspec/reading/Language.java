package org.pragmatica.pspec.reading;

import java.nio.charset.StandardCharsets;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.lang.utils.Causes;
import org.pragmatica.peg.cst.ParseResult;
import org.pragmatica.pspec.content.Sharing;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;
import org.pragmatica.pspec.refusal.Refused;


/// Reads specifications: text in, a checked `Spec` or every reason against it out.
public record Language(Vocabulary vocabulary) {
    /// What the name of a specification file ends in. It is Markdown, and still seen to be a specification.
    public static final String ENDING = ".ps.md";
    private static final Pattern SHARED = Pattern.compile("(?m)^guarantees: (\\S+)$");
    private static final Pattern FINAL = Pattern.compile("\\A---\\n(?:(?!---\\n)[^\\n]*\\n)*?state: final\\n");

    private static final Pattern ACTS = Pattern.compile("\\A---\\n(?:(?!---\\n)[^\\n]*\\n)*?(?=kind: (?:use case|workflow)\\n)");

    private static final Set<String> ACTING = Set.of("use case", "workflow");
    private static final Cause NO_PROCESS = Causes.cause("that file is neither a use case nor a workflow");
    private static final Cause NO_SUBSYSTEM = Causes.cause("that file has no `## Parts`");
    private static final List<String> LEVELS = List.of(".subsystem", ".system", ".group");
    private static final Cause NO_RESOURCE = Causes.cause("the vocabulary is missing from the pspec jar");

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
        return resource("vocabulary.tsv").map(Vocabulary::vocabulary)
                       .map(Language::new);
    }

    /// `file` is only a name for messages. `sibling` finds the text of another file beside it, by name.
    public Result<Spec> read(String file, String text, Fn1<Option<String>, String> sibling) {
        return readPlain(file,
                         plain(text),
                         name -> sibling.apply(name)
                                        .map(Language::plain),
                         List.of(file.replaceFirst("^.*[/\\\\]", "").replaceFirst("(?:\\.ps)?\\.md$",
                                                                                  ""))).map(Checked::spec);
    }

    /// A specification with what another one needs of it.
    private record Checked(Spec spec, Draft draft, Map<String, String> types, Others others, Whole whole, Option<String> records) {
        static Checked checked(Spec spec, Draft draft, Map<String, String> types, Others others, Whole whole, Option<String> records) {
            return new Checked(spec, draft, types, others, whole, records);
        }
    }

    /// Windows line ends and a byte order mark say nothing.
    private static String plain(String text) {
        return text.replaceFirst("^\uFEFF", "")
                   .replace("\r\n", "\n");
    }

    /// `open` names the specifications that are being read, each run by the one before it.
    private Result<Checked> readPlain(String file,
                                      String text,
                                      Fn1<Option<String>, String> sibling,
                                      List<String> open) {
        var shared = guarantees(text);
        var sharedText = shared.flatMap(sibling);
        var sharedRoot = sharedText.map(Language::parse).flatMap(Parsed::root);
        var missing = shared.filter(_ -> sharedRoot.isEmpty())
                            .map(name -> Refusal.refusal(Fault.GUARANTEES_FILE,
                                                         file,
                                                         1,
                                                         "the guarantees file " + name + (sharedText.isEmpty()
                                                                                          ? " was not found"
                                                                                          : " cannot be read; check it first")));
        var onText = Stream.concat(missing.stream(),
                                   TextRules.textRules(file,
                                                       text,
                                                       sharedText.or(""),
                                                       vocabulary).refusals().stream())
                           .toList();
        var parsed = parse(text);
        var onLines = lineFaults(file, text, parsed);

        return parsed.root()
                     .filter(_ -> onLines.isEmpty())
                     .fold(() -> Refused.refused(Stream.concat(onText.stream(),
                                                               onLines.stream()).toList()).<Checked> result(),
                           root -> check(file,
                                         root,
                                         sharedRoot,
                                         onText,
                                         FINAL.matcher(text).find(),
                                         withoutSteps(file, text, root),
                                         sibling,
                                         open));
    }

    /// A use case does something, and a workflow has steps or states.
    private static List<Refusal> withoutSteps(String file, String text, Node root) {
        if (Stream.of("Steps", "States").anyMatch(section -> root.all(section)
                                                                 .findFirst()
                                                                 .isPresent())) {
            return List.of();
        }

        return ACTS.matcher(text)
                   .results()
                   .map(before -> Refusal.refusal(Fault.NO_STEPS,
                                                  file,
                                                  (int) before.group().lines().count() + 1,
                                                  "nothing says what the process does; write its steps under `## Steps`"))
                   .toList();
    }

    private static Option<String> guarantees(String text) {
        return Option.from(SHARED.matcher(text)
                                 .results()
                                 .map(match -> match.group(1) + ".guarantees" + ENDING)
                                 .findFirst());
    }

    // ---- other specifications
    private Result<Opened> open(String name, Fn1<Option<String>, String> sibling, List<String> open) {
        return checked(name, sibling, open).flatMap(checked -> opened(name, checked));
    }

    private Result<Machine.Part> part(String name, Fn1<Option<String>, String> sibling, List<String> open) {
        return checked(name, sibling, open).flatMap(checked -> opened(name, checked).map(opened -> Machine.Part.part(opened,
                                                                                                                     checked.spec()
                                                                                                                            .content())));
    }

    // ---- levels above the process
    private Result<Member> member(String name, Fn1<Option<String>, String> sibling, List<String> open) {
        return checked(name, sibling, open).filter(NO_PROCESS, Language::acts)
                      .map(checked -> Member.member(name,
                                                    checked.spec().content(),
                                                    checked.spec().draft(),
                                                    checked.types(),
                                                    checked.others().outputs(),
                                                    checked.records()));
    }

    private static Option<String> records(Node root) {
        return root.first("Contract")
                   .flatMap(contract -> Keys.keys(contract.children(),
                                                  "ContractKey").text("reconciliation"));
    }

    private static boolean acts(Checked checked) {
        return checked.spec()
                      .content()
                      .text("kind")
                      .filter(ACTING::contains)
                      .isPresent();
    }

    private Result<Whole.Opened> subsystem(String name, Fn1<Option<String>, String> sibling, List<String> open) {
        return found(name, sibling).flatMap(found -> checked(found.file(),
                                                             found.sibling(),
                                                             open).filter(NO_SUBSYSTEM,
                                                                          checked -> !checked.spec()
                                                                                             .content()
                                                                                             .items("parts")
                                                                                             .isEmpty() || checked.whole()
                                                                                                                  .isApart())
                                                                  .map(checked -> Whole.Opened.opened(checked.whole().everything(),
                                                                                                      checked.spec().draft(),
                                                                                                      checked.whole().isApart(),
                                                                                                      checked.whole().areas(),
                                                                                                      checked.whole().adapters(),
                                                                                                      checked.whole().asking(),
                                                                                                      checked.whole().questions())));
    }

    /// Where the file of a level is, and how the files beside it are found.
    private record Found(String file, Fn1<Option<String>, String> sibling) {
        static Found found(String file, Fn1<Option<String>, String> sibling) {
            return new Found(file, sibling);
        }
    }

    /// The files of a level stand beside the one that lists it, or all of them in a folder of its name.
    private static Result<Found> found(String name, Fn1<Option<String>, String> sibling) {
        Fn1<Option<String>, String> inFolder = file -> sibling.apply(name + "/" + file);

        return Option.from(Stream.of(sibling, inFolder)
                                 .flatMap(files -> LEVELS.stream()
                                                         .map(level -> name + level)
                                                         .filter(file -> files.apply(file + ENDING)
                                                                              .isPresent())
                                                         .map(file -> Found.found(file, files)))
                                 .findFirst())
                     .toResult(Causes.cause("there is no file " + name + ".subsystem" + ENDING
                                           + ", nor one of a system or a group, beside this one or in a folder " + name));
    }

    /// Two subsystems may well use each other, so the other file is only looked into.
    private static Result<Set<String>> offered(String name, Fn1<Option<String>, String> sibling) {
        return found(name, sibling).flatMap(found -> found.sibling()
                                                          .apply(found.file() + ENDING)
                                                          .flatMap(text -> parse(text).root())
                                                          .map(Subsystem::offeredIn)
                                                          .toResult(Causes.cause(found.file() + ENDING
                                                                                + " cannot be read; check it first")));
    }

    private Result<Checked> checked(String name, Fn1<Option<String>, String> sibling, List<String> open) {
        if (open.contains(name)) {
            return Causes.cause("that specification runs itself: " + String.join(" runs ", open) + " runs " + name).result();
        }

        return sibling.apply(name + ENDING)
                      .toResult(Causes.cause("there is no file " + name + ENDING + " beside this one"))
                      .flatMap(text -> readPlain(name + ENDING,
                                                 text,
                                                 sibling,
                                                 Stream.concat(open.stream(),
                                                               Stream.of(name)).toList()).mapError(why -> Causes.cause("it cannot be used before it is right: " + why.message()
                                                                                                                                                                     .lines()
                                                                                                                                                                     .findFirst()
                                                                                                                                                                     .orElse(""))));
    }

    private static Result<Opened> opened(String name, Checked checked) {
        return checked.spec()
                      .process()
                      .map(process -> Opened.opened(name,
                                                    checked.draft(),
                                                    process,
                                                    checked.spec().draft(),
                                                    checked.types()))
                      .toResult(Causes.cause(checked.spec()
                                                    .questions()
                                                    .stream()
                                                    .filter(question -> question.fault()
                                                                                .reach() == Fault.Reach.ORDER)
                                                    .findFirst()
                                                    .map(question -> "the order of its steps is not known: " + question.message())
                                                    .orElse("it has no steps")));
    }

    private static Option<Others.Outline> outline(String name, Fn1<Option<String>, String> sibling) {
        return sibling.apply(name + ENDING)
                      .flatMap(text -> parse(text).root()
                                            .map(root -> outline(root, text, sibling)));
    }

    private static Others.Outline outline(Node root, String text, Fn1<Option<String>, String> sibling) {
        var draft = Draft.draft(root);
        var shared = guarantees(text).flatMap(sibling)
                               .map(Language::parse)
                               .flatMap(Parsed::root)
                               .map(Declared::declared);

        return Others.Outline.outline(draft,
                                      draft.declared().callsWith(shared.or(Declared.NOTHING)));
    }

    /// What each fact is declared as, however the line is broken.
    private static Map<String, String> types(Node root, Option<Node> shared) {
        return Stream.concat(shared.stream(),
                             Stream.of(root))
                     .flatMap(node -> node.all("FactDecl"))
                     .map(Node::pair)
                     .collect(Collectors.toMap(Node.Pair::key,
                                               Declared::declaredType,
                                               (_, own) -> own));
    }

    /// A wrong heading moves the lines below it to another place, so their values are looked at only when there is none.
    private List<Refusal> lineFaults(String file, String text, Parsed parsed) {
        if (!TextRules.hasFrontmatter(text)) {
            return List.of();
        }

        var lines = Placed.lines(text, vocabulary);
        var onHeadings = HeadingRules.headingRules(file, lines, vocabulary).refusals();
        var onLines = Stream.concat(onHeadings.stream(),
                                    LineRules.lineRules(file, lines, vocabulary).refusals().stream())
                            .toList();

        if (parsed.result().isSuccess() || !onHeadings.isEmpty()) {
            return onLines;
        }

        return Stream.concat(onLines.stream(),
                             values(file, parsed, lines, onLines).stream())
                     .toList();
    }

    private List<Refusal> values(String file, Parsed parsed, List<Placed> lines, List<Refusal> onLines) {
        return ValueRules.valueRules(file, lines, onLines, vocabulary, Language::parsed).refusals(parsed.input());
    }

    private Result<Checked> check(String file,
                                  Node root,
                                  Option<Node> sharedRoot,
                                  List<Refusal> onText,
                                  boolean isFinal,
                                  List<Refusal> withoutSteps,
                                  Fn1<Option<String>, String> sibling,
                                  List<String> open) {
        var shared = sharedRoot.map(Declared::declared).or(Declared.NOTHING);
        var draft = Draft.draft(root);
        var types = types(root, sharedRoot);
        var content = content(root, sharedRoot);
        var machine = Machine.machine(file,
                                      root,
                                      content,
                                      Typing.typing(file, root, sharedRoot).kinds(),
                                      name -> part(name, sibling, open));
        var others = Others.others(draft,
                                   draft.declared().callsWith(shared),
                                   name -> open(name, sibling, open),
                                   name -> outline(name, sibling));
        var subsystem = Subsystem.subsystem(file,
                                            root,
                                            content,
                                            name -> member(name, sibling, open),
                                            name -> offered(name, sibling));
        var whole = Whole.whole(file, root, content, subsystem, name -> subsystem(name, sibling, open));
        var kinds = withOutputs(machine.kinds(), others);
        var onNames = machine.isThere()
                      ? machine.refusals()
                      : FactRules.factRules(file, root, draft, shared, others).refusals();
        var onValues = Stream.concat(onNames.stream(),
                                     Typing.typing(file, root, sharedRoot).refusals().stream())
                             .toList();
        var onTables = Tabled.tabled(file, root, kinds, onValues).refusals();
        var onFormulas = Calculations.calculations(file, root, kinds).refusals();
        var resolved = Resolver.resolver(file, draft, shared, others, types).resolve();
        var reconciled = Reconciled.reconciled(file,
                                               root,
                                               sharedRoot,
                                               draft.declared().callsWith(shared));
        var found = Refused.inFileOrder(Stream.of(onText,
                                                  TreeRules.treeRules(file, root, draft, shared, vocabulary).refusals(),
                                                  onValues,
                                                  onFormulas,
                                                  onTables,
                                                  Exampled.exampled(file,
                                                                    root,
                                                                    Tabled.tabled(file,
                                                                                  root,
                                                                                  kinds,
                                                                                  Stream.of(onValues,
                                                                                            onTables,
                                                                                            onFormulas)
                                                                                        .flatMap(List::stream)
                                                                                        .toList()))
                                                          .refusals(),
                                                  Once.once(file,
                                                            draft,
                                                            Stream.concat(sharedRoot.stream(),
                                                                          Stream.of(root)))
                                                      .refusals(resolved.process()),
                                                  Contradictions.contradictions(file,
                                                                                root,
                                                                                draft,
                                                                                draft.declared().callsWith(shared))
                                                                .refusals(resolved.process()),
                                                  Supplied.supplied(file,
                                                                    Stream.concat(sharedRoot.stream(),
                                                                                  Stream.of(root))
                                                                          .toList(),
                                                                    draft,
                                                                    kinds.names(),
                                                                    others)
                                                          .refusals(resolved.process()),
                                                  LeftOut.leftOut(file,
                                                                  Stream.concat(sharedRoot.stream(),
                                                                                Stream.of(root))
                                                                        .toList(),
                                                                  draft,
                                                                  kinds.names())
                                                         .refusals(resolved.process()),
                                                  resolved.process()
                                                          .map(process -> MayBeEmpty.mayBeEmpty(file,
                                                                                                root,
                                                                                                draft,
                                                                                                process).refusals())
                                                          .or(List.of()),
                                                  reconciled.refusals(),
                                                  whole.everything().refusals(whole.isApart()),
                                                  whole.refusals(),
                                                  resolved.refusals())
                                              .flatMap(List::stream)
                                              .toList());
        // Said only when nothing else is wrong: until then the steps are not what is missing, nor is their order what it will be.
        var all = found.isEmpty()
                  ? Stream.concat(withoutSteps.stream(),
                                  resolved.process()
                                          .map(process -> onUndo(file, draft, process, reconciled))
                                          .or(List.of())
                                          .stream())
                          .toList()
                  : found;
        var refused = !all.isEmpty() && (isFinal || all.stream()
                                                       .anyMatch(refusal -> refusal.fault()
                                                                                   .reach() == Fault.Reach.FILE));

        return refused
               ? Refused.refused(all).result()
               : Result.success(Checked.checked(Spec.spec(draft.title(),
                                                          !isFinal,
                                                          all,
                                                          resolved.process(),
                                                          whole.division(),
                                                          content),
                                                draft,
                                                types,
                                                others,
                                                whole,
                                                records(root).orElse(() -> sharedRoot.flatMap(Language::records))));
    }

    /// What a specification that is run gives can be used without being declared again.
    private static Kinds withOutputs(Kinds kinds, Others others) {
        return Kinds.kinds(kinds.names()
                                .with(others.opened()
                                            .values()
                                            .stream()
                                            .flatMap(Result::stream)
                                            .flatMap(opened -> opened.given()
                                                                     .stream())
                                            .filter(fact -> !kinds.names()
                                                                  .types()
                                                                  .containsKey(fact.key()))
                                            .toList()),
                           kinds.named());
    }

    /// Whether something can be left for a person is known when the order is right.
    private static List<Refusal> onUndo(String file, Draft draft, Process process, Reconciled reconciled) {
        var early = TooEarly.tooEarly(file, draft, process).refusals().toList();

        return early.isEmpty()
               ? reconciled.refusals(draft, process)
               : early;
    }

    private static Fields content(Node root, Option<Node> shared) {
        var own = Contents.contents(root, shared).read();

        return shared.map(node -> Contents.contents(node,
                                                    Option.none())
                                          .read())
                     .fold(() -> own,
                           all -> Sharing.withShared(own, all));
    }

    private static Parsed parse(String text) {
        var input = "\n" + text + "\n";

        return Parsed.parsed(input, parsed(input));
    }

    /// `SpecLexer` and `SpecParser` are generated from `language/pspec.peg` by the build.
    static ParseResult parsed(String input) {
        return SpecParser.parse(SpecLexer.lex(input), 1);
    }

    private static Result<String> resource(String name) {
        return Option.option(Language.class.getResourceAsStream("/org/pragmatica/pspec/" + name))
                     .toResult(NO_RESOURCE)
                     .flatMap(stream -> Result.lift(() -> new String(stream.readAllBytes(),
                                                                     StandardCharsets.UTF_8)));
    }
}
