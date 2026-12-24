package org.pragmatica.pspec.reading;

import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// The calls of a transaction happen together or not at all, and are undone as one. That is true only of steps that all run
/// when one does. That nothing stands between them follows from the order: who uses what one of them gives waits for all.
record Transactions(String file, Draft draft, Order order, Map<String, Call> calls) {
    static Transactions transactions(String file, Draft draft, Order order, Map<String, Call> calls) {
        return new Transactions(file, draft, order, calls);
    }

    List<Refusal> refusals() {
        return Stream.concat(levels().flatMap(this::level),
                             all().filter(step -> step.transaction()
                                                      .isPresent())
                                .collect(Collectors.groupingBy(Transactions::name))
                                .entrySet()
                                .stream()
                                .sorted(Map.Entry.comparingByKey())
                                .flatMap(entry -> whole(entry.getKey(),
                                                        entry.getValue())))
                     .toList();
    }

    private Stream<List<Step>> levels() {
        return Stream.concat(Stream.of(order.steps()),
                             order.steps()
                                  .stream()
                                  .flatMap(step -> step.action() instanceof Action.ForEach each
                                                   ? Stream.of(each.steps().steps())
                                                   : Stream.empty()));
    }

    private Stream<Step> all() {
        return levels().flatMap(List::stream);
    }

    private static String name(Step step) {
        return step.transaction()
                   .or("");
    }

    // ---- all or none run
    private Stream<Refusal> level(List<Step> steps) {
        var fallbacks = steps.stream()
                             .filter(step -> step.transaction()
                                                 .isPresent() && (step.fallback() || step.instead()
                                                                                         .isPresent()))
                             .map(step -> refusal(step,
                                                  "belongs to the transaction " + name(step)
                                                 + ", so it cannot be a fallback or have one: when one of its calls fails, nothing of it is left"));
        var conditions = steps.stream()
                              .flatMap(step -> first(step, steps).filter(first -> !parts(first).equals(parts(step)))
                                                    .stream()
                                                    .map(first -> refusal(step,
                                                                          "belongs to the transaction " + name(step)
                                                                         + ", as step " + first.name()
                                                                         + " does; so both need the same `runs when`")));

        return Stream.concat(fallbacks, conditions);
    }

    private static Option<Step> first(Step step, List<Step> steps) {
        return Option.from(steps.stream().filter(step::isTogetherWith).findFirst());
    }

    private static Set<String> parts(Step step) {
        return step.when()
                   .map(Condition::parts)
                   .or(Set.of());
    }

    // ---- each call once
    private Stream<Refusal> whole(String transaction, List<Step> steps) {
        var done = new HashSet<String>();
        var again = steps.stream()
                         .filter(step -> !done.add(call(step)))
                         .map(step -> refusal(step,
                                              "does " + call(step)
                                             + " once more; the transaction " + transaction
                                             + " has it once"))
                         .toList();
        var missing = calls.values()
                           .stream()
                           .filter(call -> call.inverse() instanceof Inverse.OfTransaction(String name, _) && name.equals(transaction))
                           .map(Call::name)
                           .filter(name -> !done.contains(name))
                           .sorted()
                           .map(name -> refusal(steps.getFirst(),
                                                "belongs to the transaction " + transaction
                                               + ", which also has " + name
                                               + "; no step does that"));

        return Stream.of(again.stream(),
                         missing,
                         isInOnePlace(steps)
                         ? usedUp(transaction, steps)
                         : Stream.<Refusal> empty())
                     .flatMap(refusals -> refusals);
    }

    /// If not, that is said already.
    private boolean isInOnePlace(List<Step> steps) {
        return levels().anyMatch(level -> level.containsAll(steps));
    }

    private static String call(Step step) {
        return step.call()
                   .map(Call::name)
                   .or("");
    }

    // ---- what is used up comes back
    /// The transaction is undone as a whole. If a later step used up something of it for good, or used up what stands for it,
    /// there would be nothing whole to undo, and the rest of it would be forgotten.
    private Stream<Refusal> usedUp(String transaction, List<Step> steps) {
        var kept = steps.stream().flatMap(step -> step.gives()
                                                      .stream()).collect(Collectors.toCollection(HashSet::new));
        var users = new HashSet<Step>();

        all().filter(step -> !steps.contains(step)).forEach(_ -> addUsers(kept, users, steps));

        return all().filter(users::contains)
                  .flatMap(step -> replaced(step).filter(kept::contains)
                                           .filter(fact -> !restored(step).contains(fact))
                                           .sorted()
                                           .map(fact -> Refusal.refusal(Fault.USED_UP_IN_PARTS,
                                                                        file,
                                                                        draft.line(step.name()),
                                                                        "step " + step.name()
                                                                       + " uses up " + fact
                                                                       + ", and the transaction " + transaction
                                                                       + " can only be undone as a whole; let the inverse restore " + fact)));
    }

    /// One round for each step is enough: every round but the last finds one more.
    private void addUsers(Set<String> kept, Set<Step> users, List<Step> members) {
        all().filter(step -> !members.contains(step) && !step.isIrreversible())
           .filter(step -> !Collections.disjoint(replaced(step).toList(),
                                                 kept))
           .forEach(step -> {
               users.add(step);
               kept.addAll(step.gives());
           });
    }

    private static Stream<String> replaced(Step step) {
        return step.change()
                   .stream()
                   .flatMap(call -> call.replaces()
                                        .stream());
    }

    private Set<String> restored(Step step) {
        return step.change()
                   .flatMap(call -> inverse(call.inverse()))
                   .flatMap(name -> Option.option(calls.get(name)))
                   .map(Call::restores)
                   .or(Set.of());
    }

    private static Option<String> inverse(Inverse inverse) {
        return switch (inverse) {
            case Inverse.By(String name) -> Option.some(name);
            case Inverse.OfTransaction(_, String name) -> Option.some(name);
            case Inverse.Absent _ -> Option.none();
        };
    }

    private Refusal refusal(Step step, String text) {
        return Refusal.refusal(Fault.TRANSACTION_SPLIT,
                               file,
                               draft.line(step.name()),
                               "step " + step.name() + " " + text);
    }
}
