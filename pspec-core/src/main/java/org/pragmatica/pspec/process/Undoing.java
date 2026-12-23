package org.pragmatica.pspec.process;

import java.util.Collections;
import java.util.List;
import java.util.Map;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;


/// Works out the undo of one failed step. `possible` holds the changes that may be in place by then, in position.
record Undoing(Step failed, Order order, Map<String, Call> calls, List<Step> possible) {
    static Undoing undoing(Step failed, Order order, Map<String, Call> calls, List<Step> possible) {
        return new Undoing(failed, order, calls, possible);
    }

    Undo undo() {
        var irreversible = possible.stream().filter(Step::isIrreversible).toList();

        return irreversible.stream()
                           .anyMatch(step -> isDoneBy(step, failed))
               ? Undo.Fixed.RECORDED_FOR_A_PERSON
               : Undo.Reversed.reversed(reversals(), first(irreversible));
    }

    /// Whether `step` is certainly done when `later` runs. One with a condition of its own may have been skipped, and
    /// one with a fallback may have been replaced by it.
    private boolean isDoneBy(Step step, Step later) {
        return order.isBefore(step, later)
               && step.instead()
                      .isEmpty()
               && !step.fallback()
               && step.when()
                      .filter(when -> later.when()
                                           .filter(when::holdsWith)
                                           .isEmpty())
                      .isEmpty();
    }

    /// Of steps that are done one after another, the first says enough.
    private List<String> first(List<Step> irreversible) {
        return irreversible.stream()
                           .filter(step -> irreversible.stream()
                                                       .noneMatch(other -> isDoneBy(other, step)))
                           .map(Step::name)
                           .toList();
    }

    private List<Undo.Reversal> reversals() {
        return possible.reversed()
                       .stream()
                       .filter(step -> !step.isIrreversible()
                                       && !isGone(step)
                                       && isLastOfTransaction(step))
                       .map(this::reversal)
                       .toList();
    }

    private boolean isLastOfTransaction(Step step) {
        return step.transaction()
                   .isEmpty() || together(step).getLast() == step;
    }

    private List<Step> together(Step step) {
        return step.transaction()
                   .isEmpty()
               ? List.of(step)
               : possible.stream()
                         .filter(other -> other.transaction()
                                               .equals(step.transaction()))
                         .toList();
    }

    private Undo.Reversal reversal(Step step) {
        var inverse = inverse(step);

        return Undo.Reversal.reversal(step.transaction().or(step.name()),
                                      together(step).stream().anyMatch(other -> isDoneBy(other, failed)),
                                      removers(step).filter(remover -> !isDoneBy(remover, failed))
                                              .map(Step::name)
                                              .distinct()
                                              .toList(),
                                      inverse.isPresent(),
                                      inverse.map(Call::failures).or(List.of()));
    }

    /// Certainly replaced for good.
    private boolean isGone(Step step) {
        return removers(step).anyMatch(remover -> isDoneBy(remover, failed));
    }

    /// The steps that take this change out of place for good: those that replaced it and do not restore it, and those
    /// that do the same to a step that would have restored it. One that cannot be undone stops the undo anyway.
    private Stream<Step> removers(Step step) {
        return possible.stream()
                       .filter(other -> !other.isIrreversible() && replaces(other, step))
                       .flatMap(other -> restores(other, step)
                                         ? removers(other)
                                         : Stream.of(other));
    }

    private static boolean replaces(Step later, Step step) {
        return later.change()
                    .filter(call -> !Collections.disjoint(call.replaces(),
                                                          step.gives()))
                    .isPresent();
    }

    private boolean restores(Step later, Step step) {
        return inverse(later).filter(call -> !Collections.disjoint(call.restores(),
                                                                   step.gives()))
                      .isPresent();
    }

    private Option<Call> inverse(Step step) {
        return step.call()
                   .flatMap(call -> inverseName(call.inverse()))
                   .flatMap(name -> Option.option(calls.get(name)));
    }

    private static Option<String> inverseName(Inverse inverse) {
        return switch (inverse) {
            case Inverse.By(String name) -> Option.some(name);
            case Inverse.OfTransaction(_, String name) -> Option.some(name);
            case Inverse.Absent _ -> Option.none();
        };
    }
}
