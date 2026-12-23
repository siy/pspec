package org.pragmatica.pspec.process;

import java.util.List;
import java.util.Map;

import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Step;


/// What is undone when a step ends the process: changes in place, latest position first. Nothing is undone once a change
/// that cannot be undone is in place. A change that another one replaced is undone only if undoing that one restores it.
public sealed interface Undo {
    enum Fixed implements Undo {
        NOTHING_TO_UNDO,
        RECORDED_FOR_A_PERSON
    }

    /// `unlessDone` names parallel steps that cannot be undone: once one of them is done, nothing is undone.
    record Reversed(List<Reversal> reversals, List<String> unlessDone) implements Undo {
        public static Reversed reversed(List<Reversal> reversals, List<String> unlessDone) {
            return new Reversed(reversals, unlessDone);
        }
    }

    /// `name` is a step, or a transaction undone as one. `certain` is false when it may not have been done. `unlessDone`
    /// names steps that take the change out of place for good, and that may or may not have been done.
    record Reversal(String name, boolean certain, List<String> unlessDone, boolean stated, List<String> mayFail) {
        public static Reversal reversal(String name,
                                        boolean certain,
                                        List<String> unlessDone,
                                        boolean stated,
                                        List<String> mayFail) {
            return new Reversal(name, certain, unlessDone, stated, mayFail);
        }
    }

    static Undo undo(Step failed, Order order, Map<String, Call> calls) {
        var possible = order.steps().stream().filter(step -> mayBeInPlace(step, failed, order)).toList();

        return possible.isEmpty()
               ? Fixed.NOTHING_TO_UNDO
               : Undoing.undoing(failed, order, calls, possible).undo();
    }

    /// Whether undo can be worked out in this order alone: not for changes inside `For each`, nor around one that can fail.
    static boolean isKnown(Order order) {
        return order.steps()
                    .stream()
                    .allMatch(step -> isKnown(step, order));
    }

    private static boolean isKnown(Step step, Order order) {
        if (! (step.action() instanceof Action.ForEach(_, Order items))) {
            return true;
        }

        var changesInside = items.steps().stream().anyMatch(item -> item.change()
                                                                        .isPresent());
        var canFail = items.steps().stream().anyMatch(Step::canFailProcess);
        var changedAround = order.steps()
                                 .stream()
                                 .anyMatch(other -> other.change()
                                                         .isPresent() && !order.isBefore(step, other));

        return ! changesInside
               && !(canFail && changedAround);
    }

    private static boolean mayBeInPlace(Step step, Step failed, Order order) {
        return step.change()
                   .isPresent()
               && step != failed
               && !order.isBefore(failed, step)
               && !step.excludes(failed)
               && !isReplacedBy(step, failed, order)
               && !(step.transaction()
                        .isPresent() && step.transaction()
                                            .equals(failed.transaction()));
    }

    /// Whether `fallback` runs only because `step` failed, directly or through other fallbacks.
    static boolean isReplacedBy(Step step, Step fallback, Order order) {
        return step.instead()
                   .flatMap(order::find)
                   .filter(next -> next == fallback || isReplacedBy(next, fallback, order))
                   .isPresent();
    }
}
