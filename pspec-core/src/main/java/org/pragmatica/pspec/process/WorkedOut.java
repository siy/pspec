package org.pragmatica.pspec.process;

import java.util.Map;
import java.util.stream.Stream;

import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Step;


/// Finds where a step uses up what a rule worked out from something that a change gave. A rule says nothing of what became
/// of that: it may have left out some, or put two into one. So nobody could say of the change whether it is still in place,
/// unless what was used up surely comes back.
public record WorkedOut(Order order, Scope scope, Leftover leftover) {
    private static WorkedOut workedOut(Order order, Scope scope) {
        return new WorkedOut(order, scope, Leftover.leftover(scope));
    }

    public static Stream<OneByOne.Found> found(Order order, Map<String, Call> calls) {
        var scope = Scope.scope(order, calls);

        return Placed.all(order).flatMap(workedOut(order, scope)::found);
    }

    private Stream<OneByOne.Found> found(Placed placed) {
        return placed.step()
                     .change()
                     .stream()
                     .filter(call -> !call.isIrreversible())
                     .flatMap(call -> call.replaces()
                                          .stream())
                     .map(fact -> placed.each()
                                        .filter(each -> each.item()
                                                            .equals(fact))
                                        .map(Action.ForEach::list)
                                        .or(fact))
                     .filter(fact -> isWorkedOut(fact, placed) && !comesBack(fact, placed))
                     .sorted()
                     .map(fact -> OneByOne.Found.found(placed,
                                                       "uses up " + fact
                                                      + ", which a rule works out from what a change gave, so it is not known what is left of that change; "
                                                      + "use up what the change gave, or let the inverse restore it and never fail"));
    }

    private boolean comesBack(String fact, Placed placed) {
        return scope.order()
                    .find(scope.nameOf(placed))
                    .filter(leftover::comesBack)
                    .isPresent() && placed.step()
                                          .opened()
                                          .filter(process -> Leftover.missing(process).contains(fact))
                                          .isEmpty();
    }

    private boolean isWorkedOut(String fact, Placed user) {
        return givers(fact, user).anyMatch(step -> step.action() instanceof Action.Applies(var rule) && rule.uses()
                                                                                                            .stream()
                                                                                                            .anyMatch(from -> isChanged(from,
                                                                                                                                        user)));
    }

    private boolean isChanged(String fact, Placed user) {
        return givers(fact, user).anyMatch(step -> switch (step.action()) {
            case Action.Calls _, Action.Runs _ -> mayBeUndone(step);
            case Action.Applies(var rule) -> rule.uses().stream().anyMatch(from -> isChanged(from, user));
            case Action.ForEach each -> each.steps().steps().stream().anyMatch(WorkedOut::mayBeUndone);
        });
    }

    private static boolean mayBeUndone(Step step) {
        return step.change()
                   .isPresent() && !step.isIrreversible();
    }

    /// Beside the user in its `For each`, or outside.
    private Stream<Step> givers(String fact, Placed user) {
        return Stream.concat(user.each().stream().flatMap(each -> each.steps()
                                                                      .steps()
                                                                      .stream()),
                             order.steps().stream())
                     .filter(step -> step != user.step() && step.gives()
                                                                .contains(fact));
    }
}
