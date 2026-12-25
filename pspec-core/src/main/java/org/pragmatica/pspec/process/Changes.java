package org.pragmatica.pspec.process;

import java.util.Collections;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;


/// What the changes of `steps` do to each other. A transaction is one change, so it matters to all of it when something of
/// it is used up.
record Changes(List<Step> steps, Map<String, Call> calls) {
    static Changes changes(List<Step> steps, Map<String, Call> calls) {
        return new Changes(steps, calls);
    }

    /// When never both run, `later` uses up what another step gave. What a step gives itself comes too late for it to use up.
    boolean replaces(Step later, Step step) {
        return later != step
               && !later.isTogetherWith(step)
               && !later.excludes(step)
               && later.change()
                       .filter(call -> !Collections.disjoint(call.replaces(),
                                                             given(step)))
                       .isPresent();
    }

    Stream<Step> users(Step step) {
        return steps.stream()
                    .filter(other -> replaces(other, step));
    }

    /// Whether undoing `later` gives back all that it used up of what `step` gave.
    boolean restores(Step later, Step step) {
        var usedUp = later.change().map(Call::replaces).or(Set.of());

        return inverse(later).filter(call -> given(step).stream()
                                                  .filter(usedUp::contains)
                                                  .allMatch(call.restores()::contains))
                      .isPresent();
    }

    List<Step> together(Step step) {
        return step.transaction()
                   .isEmpty()
               ? List.of(step)
               : steps.stream()
                      .filter(other -> other.transaction()
                                            .equals(step.transaction()))
                      .toList();
    }

    Option<Call> inverse(Step step) {
        return step.call()
                   .flatMap(call -> name(call.inverse()))
                   .flatMap(name -> Option.option(calls.get(name)));
    }

    private Set<String> given(Step step) {
        return together(step).stream()
                       .flatMap(one -> one.gives()
                                          .stream())
                       .collect(Collectors.toSet());
    }

    private static Option<String> name(Inverse inverse) {
        return switch (inverse) {
            case Inverse.By(String name) -> Option.some(name);
            case Inverse.OfTransaction(_, String name) -> Option.some(name);
            case Inverse.Absent _ -> Option.none();
        };
    }
}
