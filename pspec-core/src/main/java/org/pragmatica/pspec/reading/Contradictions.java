package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeSet;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What a call says of itself must fit together, and no fact is given or used up twice in one run. Otherwise nobody could
/// say what is in place, and what must be undone.
record Contradictions(String file, Node root, Draft draft, Map<String, Call> calls) {
    static Contradictions contradictions(String file, Node root, Draft draft, Map<String, Call> calls) {
        return new Contradictions(file, root, draft, calls);
    }

    List<Refusal> refusals(Option<Process> process) {
        return Stream.concat(root.all("Leaf")
                                 .flatMap(leaf -> Option.option(calls.get(Declared.callName(leaf)))
                                                        .stream()
                                                        .flatMap(call -> call(leaf, call))),
                             process.stream().flatMap(one -> steps(one.order())))
                     .toList();
    }

    // ---- one call
    private Stream<Refusal> call(Node leaf, Call call) {
        return Stream.of(idle(call),
                         notTaken(call),
                         spared(call,
                                Declared.canDoWithout(leaf)),
                         inverse(call))
                     .flatMap(faults -> faults)
                     .map(fault -> Refusal.refusal(Fault.CALL_CONTRADICTS,
                                                   file,
                                                   leaf.line(),
                                                   call.name() + " " + fault));
    }

    private static Stream<String> idle(Call call) {
        if (call.changes()) {
            return Stream.empty();
        }

        return Stream.of(said(!call.replaces().isEmpty(),
                              "uses up " + words(call.replaces())),
                         said(!call.restores().isEmpty(),
                              "restores " + words(call.restores())),
                         said(call.inverse() != Inverse.Absent.UNSTATED,
                              "says how it is undone"))
                     .flatMap(faults -> faults)
                     .map(does -> does + ", and has no effect; one of the two is wrong");
    }

    private static Stream<String> said(boolean isSaid, String text) {
        return isSaid
               ? Stream.of(text)
               : Stream.empty();
    }

    private static Stream<String> notTaken(Call call) {
        return call.replaces()
                   .stream()
                   .filter(fact -> !call.takes()
                                        .contains(fact))
                   .sorted()
                   .map(fact -> "replaces " + fact + ", which it does not take");
    }

    private static Stream<String> spared(Call call, List<String> spared) {
        return spared.stream()
                     .flatMap(fact -> Stream.concat(said(!call.takes().contains(fact),
                                                         "can do without " + fact + ", which it does not take"),
                                                    said(call.replaces().contains(fact),
                                                         "replaces " + fact + ", and can do without it")));
    }

    private Stream<String> inverse(Call call) {
        return switch (call.inverse()) {
            case Inverse.By(String name) -> inverse(name, call.replaces());
            case Inverse.OfTransaction(String transaction, String name) -> inverse(name, replacedIn(transaction));
            case Inverse.Absent _ -> Stream.empty();
        };
    }

    private Set<String> replacedIn(String transaction) {
        return calls.values()
                    .stream()
                    .filter(call -> call.inverse() instanceof Inverse.OfTransaction(String other, _) && other.equals(transaction))
                    .flatMap(call -> call.replaces()
                                         .stream())
                    .collect(Collectors.toSet());
    }

    private Stream<String> inverse(String name, Set<String> replaced) {
        return Option.option(calls.get(name))
                     .stream()
                     .flatMap(inverse -> Stream.concat(said(!inverse.changes(),
                                                            "is undone by " + name + ", which has no effect"),
                                                       inverse.restores()
                                                              .stream()
                                                              .filter(fact -> !replaced.contains(fact))
                                                              .sorted()
                                                              .map(fact -> "is undone by " + name
                                                                          + ", which restores " + fact
                                                                          + "; but it was never used up")));
    }

    // ---- steps that can both run
    private Stream<Refusal> steps(Order order) {
        var steps = order.steps();
        var inside = steps.stream()
                          .map(Step::action)
                          .filter(Action.ForEach.class::isInstance)
                          .map(Action.ForEach.class::cast)
                          .flatMap(each -> steps(each.steps()));
        var given = steps.stream()
                         .flatMap(step -> shared(step.gives(),
                                                 draft.known().given()).stream()
                                                .map(fact -> refusal(Fault.GIVEN_TWICE,
                                                                     step,
                                                                     "gives " + fact + ", which is there from the start")));

        return Stream.of(given,
                         steps.stream()
                              .flatMap(step -> steps.stream()
                                                    .filter(other -> order.position(other) < order.position(step) && !isEither(step,
                                                                                                                               other,
                                                                                                                               steps))
                                                    .flatMap(other -> both(step, other))),
                         inside)
                     .flatMap(refusals -> refusals);
    }

    private Stream<Refusal> both(Step step, Step other) {
        var given = shared(step.gives(), other.gives());
        var used = shared(replaced(step), replaced(other));

        return Stream.concat(given.stream()
                                  .map(fact -> refusal(Fault.GIVEN_TWICE,
                                                       step,
                                                       "gives " + fact
                                                      + ", and so does step " + other.name()
                                                      + "; both can run, so which one counts? "
                                                      + "Give them conditions that exclude each other")),
                             used.stream()
                                 .map(fact -> refusal(Fault.USED_UP_TWICE,
                                                      step,
                                                      "uses up " + fact
                                                     + ", and so does step " + other.name()
                                                     + "; both can run, and there is only one")));
    }

    private static Set<String> replaced(Step step) {
        return step.change()
                   .map(Call::replaces)
                   .or(Set.of());
    }

    private static Set<String> shared(Set<String> one, Set<String> other) {
        var shared = new TreeSet<>(one);

        shared.retainAll(other);

        return shared;
    }

    /// Never both: their conditions exclude each other, or one is tried when the other has failed. A fallback runs only
    /// where the step before it was to run.
    private static boolean isEither(Step one, Step other, List<Step> steps) {
        return one.excludes(other) || triedBefore(one, steps).anyMatch(first -> first == other || isEither(first,
                                                                                                           other,
                                                                                                           steps)) || triedBefore(other,
                                                                                                                                  steps).anyMatch(first -> first == one || isEither(one,
                                                                                                                                                                                    first,
                                                                                                                                                                                    steps));
    }

    private static Stream<Step> triedBefore(Step fallback, List<Step> steps) {
        return steps.stream()
                    .filter(step -> step.instead()
                                        .filter(fallback.name()::equals)
                                        .isPresent());
    }

    private static String words(Set<String> facts) {
        return facts.stream()
                    .sorted()
                    .collect(Collectors.joining(", "));
    }

    private Refusal refusal(Fault fault, Step step, String text) {
        return Refusal.refusal(fault,
                               file,
                               draft.line(step.name()),
                               "step " + step.name() + " " + text);
    }
}
