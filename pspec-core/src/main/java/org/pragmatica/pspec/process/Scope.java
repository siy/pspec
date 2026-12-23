package org.pragmatica.pspec.process;

import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.function.UnaryOperator;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;


/// Everything that is undone together when one step ends the process. When a step runs another specification and has
/// nothing to try instead, a failure inside it ends the outer process too, so its steps stand here in its place, among
/// the outer ones. A specification that has finished is undone as one, by its own inverse.
///
/// `names` and `facts` say what the steps and facts of the innermost specification are called here: two specifications
/// may use one name for different things.
public record Scope(Order order, Map<String, Call> calls, UnaryOperator<String> names, UnaryOperator<String> facts) {
    private static final String OF = " of ";

    public static Scope scope(Order order, Map<String, Call> calls) {
        return new Scope(order, calls, UnaryOperator.identity(), UnaryOperator.identity());
    }

    public static Scope scope(Process process) {
        return scope(process.order(), process.calls());
    }

    /// `step` is one of the innermost specification.
    public Undo undo(Step step) {
        return find(step).map(failed -> Undo.undo(failed, order, calls))
                   .or(Undo.Fixed.NOTHING_TO_UNDO);
    }

    /// The scope of the steps inside `step`, which runs `process`.
    public Scope inside(Step step, Process process) {
        return step.instead()
                   .isPresent()
               ? scope(process)
               : find(step).map(outer -> opened(outer, step, process))
                     .or(scope(process));
    }

    /// Whether undo can be worked out for every step of `process`, and of every specification it runs.
    public static boolean isKnown(Process process) {
        return scope(process).isKnownFor(process);
    }

    private boolean isKnownFor(Process process) {
        return Undo.isKnown(order) && process.order()
                                             .steps()
                                             .stream()
                                             .allMatch(step -> step.opened()
                                                                   .filter(inner -> !inside(step, inner).isKnownFor(inner))
                                                                   .isEmpty());
    }

    /// Whether `process` can fail and leave a change in place that cannot be undone, so that a person must finish it.
    public static boolean mayNeedAPerson(Process process) {
        return scope(process).mayNeedAPersonIn(process);
    }

    private boolean mayNeedAPersonIn(Process process) {
        return process.order()
                      .steps()
                      .stream()
                      .filter(Step::canFailProcess)
                      .anyMatch(step -> needsAPerson(undo(step)) || step.opened()
                                                                        .filter(inner -> inside(step, inner).mayNeedAPersonIn(inner))
                                                                        .isPresent());
    }

    private static boolean needsAPerson(Undo undo) {
        return switch (undo) {
            case Undo.Fixed fixed -> fixed == Undo.Fixed.RECORDED_FOR_A_PERSON;
            case Undo.Reversed(_, List<String> unlessDone) -> !unlessDone.isEmpty();
        };
    }

    private Option<Step> find(Step step) {
        return order.find(names.apply(step.name()));
    }

    // ---- putting the steps of a specification in the place of the step that runs it
    private Scope opened(Step outer, Step step, Process process) {
        var around = order.steps()
                          .stream()
                          .filter(other -> other != outer && !Undo.isReplacedBy(other, outer, order))
                          .toList();
        var taken = taken(around);
        var shared = step.call().map(Scope::crossing).or(Set.of());
        var inner = new Scope(process.order(),
                              process.calls(),
                              name -> free(name, step.name(), taken),
                              fact -> shared.contains(fact)
                                      ? facts.apply(fact)
                                      : own(fact, outer));
        var inside = process.order().steps().stream().map(one -> inner.renamed(one, outer)).toList();

        return new Scope(new Order(inPlaceOf(outer, inside, around), before(outer, inside, around, inner)),
                         inner.callsWith(calls, outer),
                         inner.names,
                         inner.facts);
    }

    /// The facts that both specifications mean by their names.
    private static Set<String> crossing(Call call) {
        return Stream.concat(call.takes().stream(),
                             call.gives().stream())
                     .collect(Collectors.toSet());
    }

    private static Set<String> taken(List<Step> steps) {
        return steps.stream()
                    .flatMap(step -> Stream.concat(Stream.of(step.name()),
                                                   step.transaction().stream()))
                    .collect(Collectors.toSet());
    }

    private static String free(String name, String of, Set<String> taken) {
        return taken.contains(name)
               ? free(name + OF + of, of, taken)
               : name;
    }

    /// No name in a specification has this form.
    private static String own(String name, Step outer) {
        return name + "@" + outer.name();
    }

    private List<Step> inPlaceOf(Step outer, List<Step> inside, List<Step> around) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step == outer
                                     ? inside.stream()
                                     : Stream.of(step))
                    .filter(step -> inside.contains(step) || around.contains(step))
                    .toList();
    }

    private Map<String, Set<String>> before(Step outer, List<Step> inside, List<Step> around, Scope inner) {
        var before = new HashMap<String, Set<String>>();
        var insideNames = inside.stream().map(Step::name).collect(Collectors.toSet());

        around.forEach(step -> before.put(step.name(),
                                          order.isBefore(outer, step)
                                          ? both(order.before().get(step.name()),
                                                 insideNames)
                                          : order.before()
                                                 .get(step.name())));
        inner.order.steps()
                   .forEach(step -> before.put(inner.names.apply(step.name()),
                                               both(all(inner.order.before().get(step.name()),
                                                        inner.names),
                                                    order.before().get(outer.name()))));

        return Map.copyOf(before);
    }

    private Map<String, Call> callsWith(Map<String, Call> around, Step outer) {
        var all = new HashMap<>(around);

        calls.forEach((name, call) -> all.put(own(name, outer), renamed(call, outer)));

        return Map.copyOf(all);
    }

    /// What the step does is left as it is written for a specification that it runs in turn, which is opened by its own
    /// names.
    private Step renamed(Step step, Step outer) {
        return Step.step(names.apply(step.name()),
                         step.call().map(call -> (Action) Action.Calls.calls(renamed(call, outer))).or(step.action()),
                         all(step.uses(), facts),
                         all(step.gives(), facts),
                         step.failures(),
                         conditions(step, outer),
                         step.fallback(),
                         step.instead().map(names::apply),
                         step.checks());
    }

    private Option<Condition> conditions(Step step, Step outer) {
        var own = step.when().map(when -> when.renamed(facts));

        return own.map(when -> outer.when()
                                    .map(when::and)
                                    .or(when))
                  .orElse(outer::when);
    }

    private Call renamed(Call call, Step outer) {
        return Call.call(own(call.name(), outer),
                         all(call.takes(), facts),
                         call.gives().map(facts::apply),
                         call.failures(),
                         call.changes(),
                         renamed(call.inverse(), outer),
                         all(call.replaces(), facts),
                         all(call.restores(), facts));
    }

    private Inverse renamed(Inverse inverse, Step outer) {
        return switch (inverse) {
            case Inverse.By(String call) -> Inverse.By.by(own(call, outer));
            case Inverse.OfTransaction(String transaction, String call) -> Inverse.OfTransaction.ofTransaction(names.apply(transaction),
                                                                                                               own(call,
                                                                                                                   outer));
            case Inverse.Absent absent -> absent;
        };
    }

    private static Set<String> all(Set<String> some, UnaryOperator<String> name) {
        return some.stream()
                   .map(name)
                   .collect(Collectors.toUnmodifiableSet());
    }

    private static Set<String> both(Set<String> some, Set<String> others) {
        var all = new HashSet<>(some);

        all.addAll(others);

        return Set.copyOf(all);
    }
}
