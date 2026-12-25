package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.OneByOne;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Placed;
import org.pragmatica.pspec.process.WorkedOut;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What the steps of a `For each` may not do, because nobody could say what is undone then.
record Repetitions(String file, Draft draft, Order order, Map<String, Call> calls) {
    static Repetitions repetitions(String file, Draft draft, Order order, Map<String, Call> calls) {
        return new Repetitions(file, draft, order, calls);
    }

    List<Refusal> refusals() {
        var shared = Placed.all(order).flatMap(this::shared).toList();

        return Stream.of(shared.isEmpty()
                         ? oneByOne()
                         : shared.stream(),
                         transactions())
                     .flatMap(all -> all)
                     .toList();
    }

    // ---- what is used up
    private Stream<Refusal> oneByOne() {
        return Stream.concat(OneByOne.found(order, calls),
                             WorkedOut.found(order, calls))
                     .map(found -> refusal(Fault.USED_UP_IN_PARTS,
                                           found.placed(),
                                           found.text()));
    }

    /// The first item would leave nothing for the second.
    private Stream<Refusal> shared(Placed placed) {
        return placed.each()
                     .stream()
                     .flatMap(each -> replaced(placed.step()).filter(fact -> !fact.equals(each.item()) && !isGivenInside(fact,
                                                                                                                         each)))
                     .map(fact -> refusal(Fault.USED_UP_BY_EACH,
                                          placed,
                                          "replaces " + fact
                                         + ", which all items share; only the item itself, or what was given for it, can be used up inside `For each`"));
    }

    private static Stream<String> replaced(Step step) {
        return step.change()
                   .stream()
                   .flatMap(call -> call.replaces()
                                        .stream());
    }

    private static boolean isGivenInside(String fact, Action.ForEach each) {
        return each.steps()
                   .steps()
                   .stream()
                   .anyMatch(step -> step.gives()
                                         .contains(fact));
    }

    // ---- transactions
    /// A transaction happens as one. If it stood both inside and outside, it would be one for all items and one for each.
    private Stream<Refusal> transactions() {
        var first = new HashMap<String, Option<Step>>();

        return Placed.all(order)
                     .filter(placed -> placed.step()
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
