package org.pragmatica.pspec.process;

import java.util.List;
import java.util.Map;

import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Step;


/// What is undone when a step ends the process: changes in place, latest position first. Nothing is undone once a change
/// that cannot be undone is in place. A change that another one replaced is undone only if undoing that one restores it.
public sealed interface Undo {
    enum Fixed implements Undo {
        NOTHING_TO_UNDO,
        RECORDED_FOR_A_PERSON
    }

    /// `unlessDone` names steps that cannot be undone and may be done: once one of them is, for any item, nothing is
    /// undone.
    record Reversed(List<Part> parts, List<String> unlessDone) implements Undo {
        public static Reversed reversed(List<Part> parts, List<String> unlessDone) {
            return new Reversed(parts, unlessDone);
        }
    }

    sealed interface Part {}

    /// The same for each item, the last one first. What is said of a step is true of each item by itself.
    record ForEach(String item, List<Part> parts) implements Part {
        public static ForEach forEach(String item, List<Part> parts) {
            return new ForEach(item, parts);
        }
    }

    /// `name` is a step, or a transaction undone as one. `certain` is false when it may not have been done. `unlessDone`
    /// has the ways in which the change may have gone out of place for good: once all steps of one of them are done.
    /// `unlessNotUndone` has the ways in which it was used up and comes back: when all steps of one of them are done and
    /// undoing the last one fails, the change stays gone.
    record Reversal(String name,
                    boolean certain,
                    List<List<String>> unlessDone,
                    List<List<String>> unlessNotUndone,
                    boolean stated,
                    List<String> mayFail) implements Part {
        public static Reversal reversal(String name,
                                        boolean certain,
                                        List<List<String>> unlessDone,
                                        List<List<String>> unlessNotUndone,
                                        boolean stated,
                                        List<String> mayFail) {
            return new Reversal(name, certain, unlessDone, unlessNotUndone, stated, mayFail);
        }
    }

    static Undo undo(Step failed, Order order, Map<String, Call> calls, Map<String, List<Repeat>> repeats) {
        var possible = possible(failed, order);

        return possible.isEmpty()
               ? Fixed.NOTHING_TO_UNDO
               : Undoing.undoing(failed, order, calls, repeats, possible).undo();
    }

    private static List<Step> possible(Step failed, Order order) {
        return order.steps()
                    .stream()
                    .filter(step -> mayBeInPlace(step, failed, order) && !waitsWithAnother(step, failed, order))
                    .toList();
    }

    /// The steps that cannot be undone and may be done when `failed` fails, although they could have waited for it. When both
    /// can fail and neither can be undone, waiting does not help: whichever is second may fail after the first.
    static List<Step> tooEarly(Step failed, Order order) {
        return possible(failed, order).stream()
                       .filter(Step::isIrreversible)
                       .filter(step -> !order.isBefore(step, failed))
                       .filter(step -> !(failed.isIrreversible() && step.canFailProcess()))
                       .toList();
    }

    static boolean mayBeInPlace(Step step, Step failed, Order order) {
        return step.change()
                   .isPresent()
               && step != failed
               && !order.isBefore(failed, step)
               && !step.excludes(failed)
               && !isReplacedBy(step, failed, order)
               && !step.isTogetherWith(failed);
    }

    /// A transaction leaves nothing in place as long as one of its calls waits for the step that fails.
    private static boolean waitsWithAnother(Step step, Step failed, Order order) {
        return order.steps()
                    .stream()
                    .anyMatch(other -> other.isTogetherWith(step) && order.isBefore(failed, other));
    }

    /// Whether `fallback` runs only because `step` failed, directly or through other fallbacks.
    static boolean isReplacedBy(Step step, Step fallback, Order order) {
        return step.instead()
                   .flatMap(order::find)
                   .filter(next -> next == fallback || isReplacedBy(next, fallback, order))
                   .isPresent();
    }
}
