package org.pragmatica.pspec.process;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Call;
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
        return isDoneBy(step, later) && isForItemsOf(step, later);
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
                                        .noneMatch(other -> other != one
                                                            && isDoneBy(one, other)
                                                            && isKnown(one, other, steps)))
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
                                                     .allMatch(one -> hasRun(one,
                                                                             with(step, steps))));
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
        var chain = with(removed, steps);

        return steps.stream()
                    .filter(one -> !hasRun(one, chain)
                                   && steps.stream()
                                           .noneMatch(other -> other != one && isSaidBy(other, one, chain)))
                    .map(Undoing::whole)
                    .distinct()
                    .toList();
    }

    /// `chain` starts with the change in question, and each of the others uses up what the one before it gave. For the item that
    /// fails `one` may be certain, and still not for the others.
    private boolean hasRun(Step one, List<Step> chain) {
        return isDoneBy(one, failed) && isKnown(one, chain.getFirst(), chain);
    }

    /// Whoever hears that `other` is done, when asking for the first of `chain`, knows that `one` is.
    private boolean goesWithoutSaying(Step one, Step other, List<Step> chain) {
        return (isDoneBy(one, failed) || isDoneBy(one, other)) && (isKnown(one, other, chain) || isKnown(one,
                                                                                                         chain.getFirst(),
                                                                                                         chain));
    }

    /// When each of two goes without saying because of the other, the later one is said.
    private boolean isSaidBy(Step other, Step one, List<Step> chain) {
        return goesWithoutSaying(one, other, chain) && (!goesWithoutSaying(other, one, chain) || chain.indexOf(other) > chain.indexOf(one));
    }

    /// Whether there is an item for `one` whenever there is one for `other`. When a step between them takes or gives the list
    /// as a whole, the list may have none.
    private boolean isKnown(Step one, Step other, List<Step> chain) {
        return isForItemsOf(one, other) || isOneByOne(one, other, chain);
    }

    private boolean isOneByOne(Step one, Step other, List<Step> chain) {
        int first = Math.min(chain.indexOf(one), chain.indexOf(other));
        int last = Math.max(chain.indexOf(one), chain.indexOf(other));

        return repeatsOf(one).stream()
                        .filter(Repeat::own)
                        .allMatch(repeatsOf(other)::contains) && chain.subList(first, last + 1)
                                                                      .stream()
                                                                      .allMatch(step -> repeatsOf(step).size() >= repeatsOf(one).size());
    }

    private boolean isForItemsOf(Step one, Step other) {
        return repeatsOf(other).containsAll(repeatsOf(one));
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
                        .map(steps -> way(steps, step))
                        .filter(way -> gone.stream()
                                           .noneMatch(way::containsAll))
                        .distinct()
                        .toList();
    }

    private List<String> way(List<Step> steps, Step removed) {
        var last = steps.getLast();
        var chain = with(removed, steps);

        return Stream.concat(steps.stream()
                                  .filter(step -> step != last && !goesWithoutSaying(step, last, chain))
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

    private Changes changes() {
        return Changes.changes(possible, calls);
    }

    private boolean replaces(Step later, Step step) {
        return changes().replaces(later, step);
    }

    private boolean restores(Step later, Step step) {
        return changes().restores(later, step);
    }

    private Option<Call> inverse(Step step) {
        return changes().inverse(step);
    }

    private List<Step> together(Step step) {
        return changes().together(step);
    }
}
