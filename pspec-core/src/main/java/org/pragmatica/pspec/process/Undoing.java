package org.pragmatica.pspec.process;

import java.util.ArrayList;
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


/// Works out the undo of one failed step. `possible` holds the changes that may be in place by then, in position.
/// `repeats` says in which repetitions each step stands.
record Undoing(Step failed,
               Order order,
               Map<String, Call> calls,
               Map<String, List<Repeat>> repeats,
               List<Step> possible) {
    static Undoing undoing(Step failed,
                           Order order,
                           Map<String, Call> calls,
                           Map<String, List<Repeat>> repeats,
                           List<Step> possible) {
        return new Undoing(failed, order, calls, repeats, possible);
    }

    private record Placed(List<Repeat> repeats, Undo.Reversal reversal) {
        static Placed placed(List<Repeat> repeats, Undo.Reversal reversal) {
            return new Placed(repeats, reversal);
        }

        boolean isWithin(Repeat repeat, int depth) {
            return repeats.size() > depth && repeats.get(depth)
                                                    .loop()
                                                    .equals(repeat.loop());
        }
    }

    Undo undo() {
        var irreversible = possible.stream().filter(Step::isIrreversible).toList();

        return irreversible.stream()
                           .anyMatch(step -> isDoneForSure(step, failed))
               ? Undo.Fixed.RECORDED_FOR_A_PERSON
               : Undo.Reversed.reversed(parts(reversals(), 0), first(irreversible));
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

    /// The same, and not only for each item: a list may have none.
    private boolean isDoneForSure(Step step, Step later) {
        return isDoneBy(step, later) && repeatsOf(later).containsAll(repeatsOf(step));
    }

    private List<Repeat> repeatsOf(Step step) {
        return repeats.getOrDefault(step.name(), List.of());
    }

    /// Of steps that are done one after another, the first says enough.
    private List<String> first(List<Step> irreversible) {
        return irreversible.stream()
                           .filter(step -> irreversible.stream()
                                                       .noneMatch(other -> isDoneForSure(other, step)))
                           .map(Step::name)
                           .map(Undoing::shown)
                           .distinct()
                           .toList();
    }

    /// Among all items the one that fails is nothing special, so a name means the step for each of them.
    private static String shown(String name) {
        return name.split(Scope.MARK, 2) [0];
    }

    /// One call of a transaction changes nothing until all of them are done.
    private static String whole(Step step) {
        return shown(step.transaction().or(step.name()));
    }

    /// What stands in one repetition stands together.
    private static List<Undo.Part> parts(List<Placed> all, int depth) {
        var parts = new ArrayList<Undo.Part>();
        int next = 0;

        while (next < all.size()) {
            var first = all.get(next);

            if (first.repeats().size() == depth) {
                parts.add(first.reversal());
                next++;
                continue;
            }

            var repeat = first.repeats().get(depth);
            var together = all.stream().skip(next).takeWhile(placed -> placed.isWithin(repeat, depth)).toList();

            parts.add(Undo.ForEach.forEach(repeat.item(), parts(together, depth + 1)));
            next += together.size();
        }

        return List.copyOf(parts);
    }

    /// The steps for the item that fails are left out: what is said for the others holds for it too.
    private List<Placed> reversals() {
        return possible.reversed()
                       .stream()
                       .filter(step -> !step.isIrreversible()
                                       && !isGone(step)
                                       && isLastOfTransaction(step))
                       .map(step -> Placed.placed(repeatsOf(step),
                                                  reversal(step)))
                       .filter(placed -> !placed.reversal()
                                                .name()
                                                .contains(Scope.MARK))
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
                                      both(unlessDone(step),
                                           forThis(step).flatMap(this::removals)
                                                  .filter(Undoing::isOfThis)
                                                  .map(this::ofThis)),
                                      both(unlessNotUndone(step),
                                           forThis(step).flatMap(this::returning)
                                                  .filter(Undoing::isOfThis)
                                                  .filter(steps -> mayFail(steps.getLast()))
                                                  .map(this::ofThis)),
                                      inverse.isPresent(),
                                      inverse.map(Call::failures).or(List.of()));
    }

    // ---- what holds only for the item that fails
    /// A specification that runs for the item that fails stands here with its steps, and for the others as one step. So its
    /// steps may take a change of that item out of place, and no other item has them.
    private Stream<Step> forThis(Step step) {
        return possible.stream()
                       .filter(other -> other.name()
                                             .startsWith(step.name() + Scope.MARK));
    }

    /// Who uses up what such a step gave is another one of them, so the last says enough.
    private static boolean isOfThis(List<Step> steps) {
        return steps.getLast()
                    .name()
                    .contains(Scope.OF_THIS);
    }

    /// Without those that are done whenever another one is.
    private List<String> ofThis(List<Step> steps) {
        return steps.stream()
                    .filter(one -> steps.stream()
                                        .noneMatch(other -> other != one && isDoneBy(one, other)))
                    .map(Undoing::whole)
                    .distinct()
                    .toList();
    }

    private static List<List<String>> both(List<List<String>> all, Stream<List<String>> forThis) {
        return Stream.concat(all.stream(),
                             forThis)
                     .distinct()
                     .toList();
    }

    private boolean mayFail(Step step) {
        return inverse(step).filter(call -> !call.failures()
                                                 .isEmpty())
                      .isPresent();
    }

    /// Certainly replaced for good.
    private boolean isGone(Step step) {
        return removals(step).anyMatch(steps -> steps.stream()
                                                     .allMatch(one -> hasRun(one, step)));
    }

    /// What is certain, or follows from another step of the same removal, need not be said. Nor need a removal of which
    /// a part is enough.
    private List<List<String>> unlessDone(Step step) {
        var all = removals(step).map(steps -> open(steps, step)).distinct().toList();

        return all.stream()
                  .filter(steps -> all.stream()
                                      .noneMatch(other -> other != steps && steps.containsAll(other)))
                  .toList();
    }

    private List<String> open(List<Step> steps, Step removed) {
        return steps.stream()
                    .filter(one -> !hasRun(one, removed)
                                   && steps.stream()
                                           .noneMatch(other -> other != one && isDoneBy(one, other)))
                    .map(Undoing::whole)
                    .distinct()
                    .toList();
    }

    /// For the item that fails this may be certain, and still not for the others.
    private boolean hasRun(Step one, Step removed) {
        return isDoneBy(one, failed) && repeatsOf(one).stream()
                                                 .filter(Repeat::own)
                                                 .allMatch(repeatsOf(removed)::contains);
    }

    /// The ways in which this change goes out of place for good, each with the steps that must all have run: one that
    /// replaced it and does not restore it, or one that would restore it with what takes that one out of place. One that
    /// cannot be undone stops the undo anyway.
    private Stream<List<Step>> removals(Step step) {
        return possible.stream()
                       .filter(other -> !other.isIrreversible() && replaces(other, step))
                       .flatMap(other -> restores(other, step)
                                         ? removals(other).map(more -> with(other, more))
                                         : Stream.of(List.of(other)));
    }

    /// Only what may fail is named, last. Before it stand the steps by way of which the change went to it, when that is not
    /// certain once it is done. A way on which the change is gone for good anyway says nothing new.
    private List<List<String>> unlessNotUndone(Step step) {
        var gone = unlessDone(step);

        return returning(step).filter(steps -> mayFail(steps.getLast()))
                        .map(this::way)
                        .filter(way -> gone.stream()
                                           .noneMatch(way::containsAll))
                        .distinct()
                        .toList();
    }

    private List<String> way(List<Step> steps) {
        var last = steps.getLast();

        return Stream.concat(steps.stream()
                                  .filter(step -> step != last
                                                  && !hasRun(step, last)
                                                  && !isDoneBy(step, last))
                                  .map(Undoing::whole),
                             Stream.of(whole(last)))
                     .distinct()
                     .toList();
    }

    private Stream<List<Step>> returning(Step step) {
        return possible.stream()
                       .filter(other -> !other.isIrreversible()
                                        && replaces(other, step)
                                        && restores(other, step))
                       .flatMap(other -> Stream.concat(Stream.of(List.of(other)),
                                                       returning(other).map(more -> with(other, more))));
    }

    private static List<Step> with(Step first, List<Step> more) {
        return Stream.concat(Stream.of(first),
                             more.stream())
                     .toList();
    }

    /// A transaction is undone as one, so it matters to all of it when something of it is used up. When never both run,
    /// `later` uses up what another step gave.
    private boolean replaces(Step later, Step step) {
        return ! later.isTogetherWith(step)
               && !later.excludes(step)
               && later.change()
                       .filter(call -> !Collections.disjoint(call.replaces(),
                                                             given(step)))
                       .isPresent();
    }

    private Set<String> given(Step step) {
        return together(step).stream()
                       .flatMap(one -> one.gives()
                                          .stream())
                       .collect(Collectors.toSet());
    }

    private boolean restores(Step later, Step step) {
        return inverse(later).filter(call -> !Collections.disjoint(call.restores(),
                                                                   given(step)))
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
