package org.pragmatica.pspec.cli;

import java.nio.file.Files;
import java.nio.file.NoSuchFileException;
import java.nio.file.Path;
import java.util.List;
import java.util.stream.Collectors;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.lang.utils.Causes;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.reading.Language;
import org.pragmatica.pspec.refusal.Refusal;
import org.pragmatica.pspec.tree.Tree;


/// Runs one command line and says what to print where.
record Command(Language language) {
    static final String USAGE = """
        usage: pspec check <file>...   say whether each file is a valid specification
               pspec tree <file>       draw the process as a tree
        """;

    /// 0: as asked; 1: a file was refused or has no tree; 2: the command line is wrong.
    record Outcome(int exit, String out, String err) {
        static Outcome outcome(int exit, String out, String err) {
            return new Outcome(exit, out, err);
        }
    }

    static Command command(Language language) {
        return new Command(language);
    }

    Outcome run(List<String> args) {
        if (args.size() >= 2 && args.getFirst().equals("check")) {
            return check(args.subList(1, args.size()));
        }

        return args.size() == 2 && args.getFirst()
                                       .equals("tree")
               ? tree(args.getLast())
               : Outcome.outcome(2, "", USAGE);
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
             + "\n" + questions(spec);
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
