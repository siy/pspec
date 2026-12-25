package org.pragmatica.pspec.process;

import java.util.List;
import java.util.Set;
import java.util.stream.Stream;

import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Step;


/// What is missing after a specification has failed. Whoever runs it and tries something else then goes on as if it had
/// never run, so what it was given must all be there again.
public record Leftover(Scope scope, Changes changes) {
    static Leftover leftover(Scope scope) {
        return new Leftover(scope,
                            Changes.changes(scope.order().steps(),
                                            scope.calls()));
    }

    /// The facts it was given that may be gone when it has failed and everything is undone.
    public static List<String> missing(Process process) {
        return usedUp(Scope.scope(process),
                      process.order()).distinct()
                     .sorted()
                     .toList();
    }

    private static Stream<String> usedUp(Scope scope, Order steps) {
        return steps.steps()
                    .stream()
                    .flatMap(step -> Stream.concat(step.canFailProcess()
                                                   ? leftover(scope).before(step)
                                                   : Stream.empty(),
                                                   inside(scope, step)));
    }

    private static Stream<String> inside(Scope scope, Step step) {
        return switch (step.action()) {
            case Action.ForEach each -> usedUp(scope.inside(step, each), each.steps());
            case Action.Runs(_, Process inner) when step.canFailProcess() -> usedUp(scope.inside(step, inner),
                                                                                    inner.order());
            case Action.Runs _, Action.Calls _, Action.Applies _ -> Stream.empty();
        };
    }

    /// What may be gone when `failed` fails.
    private Stream<String> before(Step failed) {
        return scope.find(failed)
                    .stream()
                    .flatMap(end -> changes.steps()
                                           .stream()
                                           .filter(step -> Undo.mayBeInPlace(step,
                                                                             end,
                                                                             scope.order()) && !comesBack(step))
                                           .flatMap(this::given));
    }

    private Stream<String> given(Step step) {
        return step.change()
                   .stream()
                   .flatMap(call -> call.replaces()
                                        .stream())
                   .filter(fact -> changes.steps()
                                          .stream()
                                          .noneMatch(other -> other.gives()
                                                                   .contains(fact)));
    }

    /// Undoing the step cannot fail and puts back all that it used up, and so does whatever uses up what it gave. After one
    /// that cannot be undone, nothing is.
    boolean comesBack(Step step) {
        return changes.inverse(step)
                      .filter(call -> call.failures()
                                          .isEmpty() && call.restores()
                                                            .containsAll(step.change().map(Call::replaces).or(Set.of())))
                      .isPresent()
               && changes.users(step)
                         .allMatch(user -> user.isIrreversible() || comesBack(user));
    }
}
