package org.pragmatica.pspec.process;

import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Step;


/// Finds where items are used up one after another although one change gave them all. That change can only be undone as a
/// whole, so every item must come back first, or the others stay behind. And when that change used up the items of a
/// `For each` itself, the items of the two are different ones, and nobody could say which are meant.
///
/// `inner` has the steps of the specification that is opened in `scope`; it is empty when none is. What has nothing to do
/// with them was found before it was opened.
public record OneByOne(Scope scope, Changes changes, Set<String> inner) {
    /// `text` says what is wrong with the step.
    public record Found(Placed placed, String text) {
        static Found found(Placed placed, String text) {
            return new Found(placed, text);
        }
    }

    private static OneByOne oneByOne(Scope scope, Set<String> inner) {
        return new OneByOne(scope,
                            Changes.changes(scope.order().steps(),
                                            scope.calls()),
                            inner);
    }

    public static Stream<Found> found(Order order, Map<String, Call> calls) {
        var scope = Scope.scope(order, calls);
        var all = oneByOne(scope, Set.of());

        return Placed.all(order).flatMap(placed -> Stream.concat(all.texts(scope.nameOf(placed)),
                                                                 inside(scope, placed))
                                                         .distinct()
                                                         .map(text -> Found.found(placed, text)));
    }

    /// In the specification that this step runs, and in those that its steps run.
    private static Stream<String> inside(Scope around, Placed placed) {
        return placed.step()
                     .opened()
                     .stream()
                     .flatMap(process -> inside(opened(around, placed, process),
                                                process));
    }

    private static Stream<String> inside(Scope scope, Process process) {
        var names = Placed.all(process.order()).map(scope::nameOf).collect(Collectors.toSet());
        var all = oneByOne(scope, names);

        return Stream.concat(scope.order().steps().stream().map(Step::name).flatMap(all::texts),
                             Placed.all(process.order()).flatMap(placed -> inside(scope, placed)));
    }

    private static Scope opened(Scope around, Placed placed, Process process) {
        return placed.loop()
                     .flatMap(loop -> placed.each()
                                            .map(each -> around.inside(loop, each)))
                     .or(around)
                     .opened(placed.step(),
                             process);
    }

    private Stream<String> texts(String name) {
        return scope.order()
                    .find(name)
                    .stream()
                    .flatMap(step -> Stream.concat(lost(step),
                                                   mixed(step)));
    }

    // ---- an item that does not come back
    private Stream<String> lost(Step step) {
        return isRepeated(step) && !step.isIrreversible() && isNew(step)
               ? step.change()
                     .stream()
                     .flatMap(call -> call.replaces()
                                          .stream())
                     .filter(list -> isGivenAsOne(list, step))
                     .flatMap(list -> lost(step, list))
               : Stream.empty();
    }

    private Stream<String> lost(Step step, String list) {
        var isRestored = changes.inverse(step).filter(call -> call.restores()
                                                                  .contains(list)).isPresent();
        var text = "uses up the items of " + shown(list)
                 + " one after another, and the change that gave them can only be undone as a whole; ";

        return isRestored
               ? takesAway(step).map(name -> text
                                            + "but step " + name
                                            + " uses up what it gives in turn, and then the item cannot come back; let the inverse of that restore it")
               : Stream.of(text + "give them in a `For each`, or let the inverse restore the item");
    }

    /// The steps after which this change cannot be undone, and so what it used up is gone for good.
    private Stream<String> takesAway(Step step) {
        return users(step).filter(other -> !other.isIrreversible() && isNew(other))
                    .flatMap(other -> changes.restores(other, step)
                                      ? takesAway(other)
                                      : Stream.of(shown(other.name())))
                    .distinct();
    }

    private boolean isGivenAsOne(String list, Step user) {
        return givers(list, user).anyMatch(step -> !isRepeated(step)
                                                   && switch (step.action()) {
            case Action.Calls _, Action.Runs _ -> step.change().isPresent() && !step.isIrreversible();
            case Action.Applies(var rule) -> rule.uses().stream().anyMatch(fact -> isChanged(fact, user));
            case Action.ForEach _ -> false;
        });
    }

    /// A rule may leave out some of the items, so it is not known which of the changes behind it are used up.
    private boolean isChanged(String fact, Step user) {
        return givers(fact, user).anyMatch(step -> switch (step.action()) {
            case Action.Calls _, Action.Runs _ -> step.change().isPresent();
            case Action.Applies(var rule) -> rule.uses().stream().anyMatch(other -> isChanged(other, user));
            case Action.ForEach each -> each.steps().steps().stream().anyMatch(inner -> inner.change()
                                                                                             .isPresent());
        });
    }

    private Stream<Step> givers(String fact, Step user) {
        return scope.order()
                    .steps()
                    .stream()
                    .filter(step -> step != user
                                    && !user.excludes(step)
                                    && step.gives()
                                           .contains(fact));
    }

    // ---- items of one list that became those of another
    /// `step` stands outside and uses up what a `For each` gave, and what came of that is used up in one again.
    private Stream<String> mixed(Step step) {
        return isRepeated(step)
               ? Stream.empty()
               : scope.order()
                      .steps()
                      .stream()
                      .filter(this::isRepeated)
                      .filter(giver -> changes.replaces(step, giver))
                      .flatMap(giver -> repeatedAfter(step).filter(user -> isNew(giver) || isNew(step) || isNew(user)))
                      .map(user -> "uses up what a `For each` gave, and step " + shown(user.name())
                                  + " uses up the items of what it gives one after another; it is not known which items these were before, so give each item what was given for it in the same `For each`");
    }

    private Stream<Step> repeatedAfter(Step step) {
        return users(step).flatMap(user -> isRepeated(user)
                                           ? Stream.of(user)
                                           : repeatedAfter(user));
    }

    private Stream<Step> users(Step step) {
        return scope.order()
                    .steps()
                    .stream()
                    .filter(other -> changes.replaces(other, step));
    }

    private boolean isNew(Step step) {
        return inner.isEmpty() || inner.contains(step.name());
    }

    private boolean isRepeated(Step step) {
        return ! scope.repeatsOf(step)
                      .isEmpty();
    }

    private static String shown(String name) {
        return name.split(Scope.MARK, 2) [0];
    }
}
