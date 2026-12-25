package org.pragmatica.pspec.cli;

import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.NoSuchFileException;
import java.nio.file.Path;
import java.util.List;
import java.util.stream.Collectors;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.lang.utils.Causes;
import org.pragmatica.pspec.content.Comparison;
import org.pragmatica.pspec.content.Difference;
import org.pragmatica.pspec.content.Json;
import org.pragmatica.pspec.content.Model;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.process.Unproved;
import org.pragmatica.pspec.proving.Finding;
import org.pragmatica.pspec.proving.Proofs;
import org.pragmatica.pspec.proving.Solver;
import org.pragmatica.pspec.reading.Language;
import org.pragmatica.pspec.refusal.Refusal;
import org.pragmatica.pspec.tree.Tree;
import org.pragmatica.pspec.writing.Written;


/// Runs one command line and says what to print where.
record Command(Language language, Solver solver) {
    static final String USAGE = """
        usage: pspec check <file>...   say whether each file is a valid specification
               pspec tree <file>       draw the process as a tree
               pspec model <file>      write everything the specification says as JSON
               pspec write <model>     write such JSON as a specification
               pspec diff <a> <b>      say where two specifications mean something else
               pspec prove <file>      say whether the invariants follow from the rules; needs the solver Z3
               pspec version           say which version this is
        """;

    /// 0: as asked; 1: a file was refused or has no tree; 2: the command line is wrong. For `diff`, 1 means that they
    /// differ, and 2 also that one of them was refused. For `prove`, 1 means that something is wrong with an invariant, and 2
    /// also that the file was refused or there is no solver. `write` prints a refused text too, as the reasons name its lines.
    record Outcome(int exit, String out, String err) {
        static Outcome outcome(int exit, String out, String err) {
            return new Outcome(exit, out, err);
        }
    }

    static Command command(Language language, Solver solver) {
        return new Command(language, solver);
    }

    Outcome run(List<String> args) {
        var command = args.isEmpty()
                      ? ""
                      : args.getFirst();
        var files = args.stream().skip(1).toList();

        return switch (command + " " + Math.min(files.size(), 3)) {
            case "check 1", "check 2", "check 3" -> check(files);
            case "tree 1" -> tree(files.getFirst());
            case "model 1" -> model(files.getFirst());
            case "write 1" -> write(files.getFirst());
            case "prove 1" -> prove(files.getFirst());
            case "version 0" -> Outcome.outcome(0, "pspec " + version() + "\n", "");
            case "diff 2" -> diff(files.getFirst(), files.getLast());
            default -> Outcome.outcome(2, "", USAGE);
        };
    }

    private static String version() {
        return Result.lift(() -> new String(Command.class.getResourceAsStream("version.txt").readAllBytes(),
                                            StandardCharsets.UTF_8))
                     .map(String::strip)
                     .or("of unknown version");
    }

    private Outcome check(List<String> files) {
        var outcomes = files.stream().map(this::check).toList();

        return Outcome.outcome(outcomes.stream().mapToInt(Outcome::exit).max().orElse(0),
                               outcomes.stream().map(Outcome::out).collect(Collectors.joining()),
                               outcomes.stream().map(Outcome::err).collect(Collectors.joining()));
    }

    private Outcome check(String file) {
        return read(file).fold(cause -> Outcome.outcome(1, "", cause.message() + "\n"),
                               spec -> Outcome.outcome(0, summary(file, spec), ""));
    }

    private static String summary(String file, Spec spec) {
        return file
             + ": " + (spec.draft()
                       ? "draft, open questions: " + spec.questions()
                                                         .size()
                       : "valid")
             + "\n" + questions(spec) + notes(spec);
    }

    private static String notes(Spec spec) {
        return spec.process()
                   .map(Unproved::notes)
                   .or(List.of())
                   .stream()
                   .map(text -> "  " + text + "\n")
                   .collect(Collectors.joining());
    }

    private static String questions(Spec spec) {
        return spec.questions()
                   .stream()
                   .map(Refusal::message)
                   .map(text -> "  " + text + "\n")
                   .collect(Collectors.joining());
    }

    private Outcome tree(String file) {
        return read(file).fold(cause -> Outcome.outcome(1, "", cause.message() + "\n"),
                               spec -> Tree.tree(spec).fold(cause -> Outcome.outcome(1,
                                                                                     "",
                                                                                     file
                                                                                    + ": " + cause.message()
                                                                                    + "\n" + questions(spec)),
                                                            text -> Outcome.outcome(0, text, "")));
    }

    private Outcome model(String file) {
        return read(file).fold(cause -> Outcome.outcome(1, "", cause.message() + "\n"),
                               spec -> Outcome.outcome(0,
                                                       Json.json(Model.model(spec)),
                                                       ""));
    }

    /// The files beside the model are the ones that the text names.
    private Outcome write(String file) {
        var path = Path.of(file);

        return text(path).flatMap(json -> Written.written(language,
                                                          file.replaceFirst("\\.json$", "") + ".md",
                                                          json,
                                                          name -> text(path.resolveSibling(name)).option())
                                                 .mapError(cause -> Causes.cause(file + ": " + cause.message())))
                   .fold(cause -> Outcome.outcome(1,
                                                  "",
                                                  cause.message() + "\n"),
                         written -> written.read()
                                           .fold(cause -> Outcome.outcome(1,
                                                                          written.text(),
                                                                          cause.message() + "\n"),
                                                 _ -> Outcome.outcome(0,
                                                                      written.text(),
                                                                      "")));
    }

    private Outcome diff(String first, String second) {
        return Result.all(read(first),
                          read(second))
                     .map(Comparison::comparison)
                     .fold(cause -> Outcome.outcome(2,
                                                    "",
                                                    cause.message() + "\n"),
                           Command::differences);
    }

    private static Outcome differences(List<Difference> differences) {
        return Outcome.outcome(differences.isEmpty()
                               ? 0
                               : 1,
                               differences.stream()
                                          .map(Difference::message)
                                          .map(text -> text + "\n")
                                          .collect(Collectors.joining()),
                               "");
    }

    private Outcome prove(String file) {
        return read(file).flatMap(spec -> Proofs.proofs(spec, solver).findings())
                   .fold(cause -> Outcome.outcome(2,
                                                  "",
                                                  cause.message() + "\n"),
                         Command::findings);
    }

    private static Outcome findings(List<Finding> findings) {
        return Outcome.outcome(findings.stream().map(Finding::verdict).allMatch(Finding.Verdict::isFine)
                               ? 0
                               : 1,
                               findings.isEmpty()
                               ? "no invariants\n"
                               : findings.stream()
                                         .map(Finding::message)
                                         .map(text -> text + "\n")
                                         .collect(Collectors.joining()),
                               "");
    }

    private Result<Spec> read(String file) {
        var path = Path.of(file);

        return text(path).flatMap(text -> language.read(file,
                                                        text,
                                                        name -> text(path.resolveSibling(name)).option()));
    }

    private static Result<String> text(Path path) {
        return Result.lift(problem -> Causes.cause(path + (problem instanceof NoSuchFileException
                                                           ? ": there is no such file"
                                                           : ": cannot be read as text"),
                                                   Option.some(Causes.fromThrowable(problem))),
                           () -> Files.readString(path));
    }
}
