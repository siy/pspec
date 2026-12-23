package org.pragmatica.pspec.proving;

import java.nio.charset.StandardCharsets;
import java.util.List;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.lang.utils.Causes;


/// Something that answers questions in the language SMT-LIB 2.
public interface Solver {
    Result<String> answer(String question);

    /// Z3, or a program that takes the same options. It is not part of this tool. The time limit inside a question is what
    /// ends a hard one.
    static Solver installed(String program) {
        return question -> Result.lift(problem -> Causes.cause("`" + program
                                                              + "` cannot be run; `pspec prove` needs the solver Z3 (https://github.com/Z3Prover/z3) on the path, or its place in PSPEC_SOLVER",
                                                               Option.some(Causes.fromThrowable(problem))),
                                       () -> {
                                           var process = new ProcessBuilder(List.of(program, "-in", "-smt2")).redirectErrorStream(true)
                                                                                                             .start();

                                           try (var input = process.getOutputStream()) {
                                               input.write(question.getBytes(StandardCharsets.UTF_8));
                                           }

                                           return new String(process.getInputStream().readAllBytes(),
                                                             StandardCharsets.UTF_8);
                                       });
    }
}
