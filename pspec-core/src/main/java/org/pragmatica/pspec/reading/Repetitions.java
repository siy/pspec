package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Rule;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What the steps of a `For each` may not do, because nobody could say what is undone then. `oneByOne` has, for each
/// specification that a step runs, the lists whose items it uses up one after another.
record Repetitions(String file, Draft draft, Order order, Map<String, Call> calls, Map<String, Set<String>> oneByOne) {
    static Repetitions repetitions(String file,
                                   Draft draft,
                                   Order order,
                                   Map<String, Call> calls,
                                   Map<String, Set<String>> oneByOne) {
        return new Repetitions(file, draft, order, calls, oneByOne);
    }

    /// A step, and the `For each` it stands in.
    private record Placed(Step step, Option<Step> loop) {
        static Placed placed(Step step, Option<Step> loop) {
            return new Placed(step, loop);
        }
    }

    List<Refusal> refusals() {
        return Stream.concat(placed().flatMap(this::usedUp),
                             transactions())
                     .toList();
    }

    /// The lists that came in and whose items are used up one after another, and not put back by what undoes that.
    static Set<String> oneByOne(Order order,
                                Map<String, Call> calls,
                                Map<String, Set<String>> others,
                                Set<String> asked) {
        return withLoops(order).flatMap(placed -> lists(placed, calls, others))
                        .filter(asked::contains)
                        .collect(Collectors.toSet());
    }

    private static Stream<Placed> withLoops(Order order) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step.action() instanceof Action.ForEach each
                                     ? each.steps()
                                           .steps()
                                           .stream()
                                           .map(inner -> Placed.placed(inner,
                                                                       Option.some(step)))
                                     : Stream.of(Placed.placed(step,
                                                               Option.none())));
    }

    private Stream<Placed> placed() {
        return withLoops(order);
    }

    private static Option<Action.ForEach> each(Placed placed) {
        return placed.loop()
                     .flatMap(loop -> loop.action() instanceof Action.ForEach each
                                      ? Option.some(each)
                                      : Option.none());
    }

    /// The lists whose items this step uses up, one each time it runs or one after another.
    private static Stream<String> lists(Placed placed, Map<String, Call> calls, Map<String, Set<String>> others) {
        var item = each(placed).filter(each -> replaced(placed.step()).anyMatch(each.item()::equals) && !isPutBack(placed.step(),
                                                                                                                   each.item(),
                                                                                                                   calls))
                       .map(Action.ForEach::list);
        var inside = placed.step().call().map(call -> others.getOrDefault(call.name(), Set.of())).or(Set.of());

        return Stream.concat(item.stream(), inside.stream());
    }

    private static Stream<String> replaced(Step step) {
        return step.change()
                   .stream()
                   .flatMap(call -> call.replaces()
                                        .stream());
    }

    private static boolean isPutBack(Step step, String fact, Map<String, Call> calls) {
        return step.change()
                   .flatMap(call -> inverse(call.inverse()))
                   .flatMap(name -> Option.option(calls.get(name)))
                   .filter(call -> call.restores()
                                       .contains(fact))
                   .isPresent();
    }

    private static Option<String> inverse(Inverse inverse) {
        return switch (inverse) {
            case Inverse.By(String name) -> Option.some(name);
            case Inverse.OfTransaction(_, String name) -> Option.some(name);
            case Inverse.Absent _ -> Option.none();
        };
    }

    // ---- what is used up
    private Stream<Refusal> usedUp(Placed placed) {
        return Stream.concat(shared(placed),
                             lists(placed, calls, oneByOne).filter(list -> isGivenAsOne(list, placed))
                                  .map(list -> refusal(Fault.USED_UP_IN_PARTS,
                                                       placed,
                                                       "uses up the items of " + list
                                                      + " one after another, and the change that gave them can only be undone as a whole; "
                                                      + "give them in a `For each`, or let the inverse restore the item")));
    }

    /// The first item would leave nothing for the second.
    private Stream<Refusal> shared(Placed placed) {
        return each(placed).stream()
                   .flatMap(each -> replaced(placed.step()).filter(fact -> !fact.equals(each.item()) && !isGivenInside(fact,
                                                                                                                       each)))
                   .map(fact -> refusal(Fault.USED_UP_BY_EACH,
                                        placed,
                                        "replaces " + fact
                                       + ", which all items share; only the item itself, or what was given for it, can be used up inside `For each`"));
    }

    private static boolean isGivenInside(String fact, Action.ForEach each) {
        return each.steps()
                   .steps()
                   .stream()
                   .anyMatch(step -> step.gives()
                                         .contains(fact));
    }

    private boolean isGivenAsOne(String list, Placed user) {
        return givers(list, user).anyMatch(step -> switch (step.action()) {
            case Action.Calls _, Action.Runs _ -> step.change().isPresent();
            case Action.Applies(Rule rule) -> rule.uses().stream().anyMatch(fact -> isChanged(fact, user));
            case Action.ForEach _ -> false;
        });
    }

    /// A rule may leave out some of the items, so it is not known which of the changes behind it are used up.
    private boolean isChanged(String fact, Placed user) {
        return givers(fact, user).anyMatch(step -> switch (step.action()) {
            case Action.Calls _, Action.Runs _ -> step.change().isPresent();
            case Action.Applies(Rule rule) -> rule.uses().stream().anyMatch(other -> isChanged(other, user));
            case Action.ForEach each -> each.steps().steps().stream().anyMatch(inner -> inner.change()
                                                                                             .isPresent());
        });
    }

    private Stream<Step> givers(String fact, Placed user) {
        var beside = each(user).stream().flatMap(each -> each.steps()
                                                             .steps()
                                                             .stream());

        return Stream.concat(beside,
                             order.steps().stream())
                     .filter(step -> step != user.step() && step.gives()
                                                                .contains(fact));
    }

    // ---- transactions
    /// A transaction happens as one. If it stood both inside and outside, it would be one for all items and one for each.
    private Stream<Refusal> transactions() {
        var first = new HashMap<String, Option<Step>>();

        return placed().filter(placed -> placed.step()
                                               .transaction()
                                               .filter(name -> !first.computeIfAbsent(name,
                                                                                      _ -> placed.loop())
                                                                     .equals(placed.loop()))
                                               .isPresent())
                     .map(placed -> refusal(Fault.TRANSACTION_SPLIT,
                                            placed,
                                            "belongs to the transaction " + placed.step()
                                                                                  .transaction()
                                                                                  .or("")
                                           + ", whose other calls are not in the same `For each`"));
    }

    private Refusal refusal(Fault fault, Placed placed, String text) {
        return Refusal.refusal(fault,
                               file,
                               line(placed),
                               "step " + placed.step().name() + " " + text);
    }

    private int line(Placed placed) {
        return draft.steps()
                    .stream()
                    .flatMap(part -> switch (part) {
                                 case Draft.One one -> placed.loop().isEmpty()
                                                       ? Stream.of(one)
                                                       : Stream.<Draft.One> empty();
                                 case Draft.Each each -> placed.loop().filter(loop -> loop.name()
                                                                                          .equals(each.name())).isPresent()
                                                         ? each.steps().stream()
                                                         : Stream.<Draft.One> empty();
                             })
                    .filter(one -> one.name()
                                      .equals(placed.step().name()))
                    .map(Draft.One::line)
                    .findFirst()
                    .orElse(1);
    }
}
