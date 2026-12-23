package org.pragmatica.pspec.cli;

import java.io.PrintStream;
import java.nio.charset.StandardCharsets;
import java.util.List;

import org.pragmatica.lang.Contract;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.cli.Command.Outcome;
import org.pragmatica.pspec.proving.Solver;
import org.pragmatica.pspec.reading.Language;


/// The `pspec` command.
public final class Main {
    private Main() {}

    private static String solver() {
        return Option.option(System.getenv("PSPEC_SOLVER")).or("z3");
    }

    @Contract
    public static void main(String[] args) {
        var outcome = Language.language()
                              .map(language -> Command.command(language,
                                                               Solver.installed(solver())))
                              .map(command -> command.run(List.of(args)))
                              .fold(cause -> Outcome.outcome(2,
                                                             "",
                                                             cause.message() + "\n"),
                                    done -> done);

        new PrintStream(System.out, true, StandardCharsets.UTF_8).print(outcome.out());
        new PrintStream(System.err, true, StandardCharsets.UTF_8).print(outcome.err());
        System.exit(outcome.exit());
    }
}
