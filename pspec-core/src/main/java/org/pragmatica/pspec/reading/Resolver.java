package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeSet;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.model.Rule;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.reading.Draft.Each;
import org.pragmatica.pspec.reading.Draft.One;
import org.pragmatica.pspec.reading.Draft.Part;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;
import org.pragmatica.pspec.refusal.Refused;


/// Replaces every name in the steps by what it names, and puts the steps in order.
record Resolver(String file, Draft draft, Map<String, Call> calls, Map<String, Invariant> invariants) {
    /// `process` is absent when `refusals` hide the order of the steps, or when there are no steps.
    record Resolved(Option<Process> process, List<Refusal> refusals) {
        static Resolved resolved(Option<Process> process, List<Refusal> refusals) {
            return new Resolved(process, refusals);
        }
    }

    static Resolver resolver(String file, Draft draft, Declared shared) {
        return new Resolver(file,
                            draft,
                            draft.declared().callsWith(shared),
                            draft.invariants()
                                 .stream()
                                 .collect(Collectors.toMap(Invariant::name,
                                                           invariant -> invariant,
                                                           (first, _) -> first)));
    }

    Resolved resolve() {
        if (draft.steps().isEmpty()) {
            return Resolved.resolved(Option.none(), List.of());
        }

        return names().flatMap(_ -> steps(draft.steps()))
                    .flatMap(this::connected)
                    .fold(cause -> Resolved.resolved(Option.none(),
                                                     refusals(cause)),
                          this::complete);
    }

    private Resolved complete(Order order) {
        var refusals = Stream.concat(failures(order), outputs(order)).toList();
        var output = draft.result()
                          .uses()
                          .stream()
                          .map(Draft.Named::name)
                          .collect(Collectors.toCollection(HashSet::new));

        draft.result().fact().onPresent(output::add);

        return Resolved.resolved(Option.some(Process.process(draft.request(),
                                                             order,
                                                             calls,
                                                             Set.copyOf(output),
                                                             draft.result().fact())),
                                 refusals);
    }

    // ---- names
    private Result<List<Part>> names() {
        return refuseAll(draft.steps(),
                         Stream.concat(Stream.of(draft.steps()),
                                       loops().map(Each::steps))
                               .flatMap(this::duplicates)
                               .toList());
    }

    private Stream<Each> loops() {
        return draft.steps()
                    .stream()
                    .filter(Each.class::isInstance)
                    .map(Each.class::cast);
    }

    private Stream<Refusal> duplicates(List<? extends Part> parts) {
        var seen = new HashSet<String>();

        return parts.stream()
                    .filter(part -> !seen.add(part.name()))
                    .map(part -> refusal(Fault.DUPLICATE_STEP,
                                         part.line(),
                                         "there is already a step named " + part.name()))
                    .toList()
                    .stream();
    }

    private Result<List<Step>> steps(List<? extends Part> parts) {
        var resolved = parts.stream().map(part -> step(part, parts)).toList();

        return refuseAll(resolved.stream().flatMap(Result::stream).toList(),
                         resolved.stream()
                                 .flatMap(step -> step.fold(cause -> refusals(cause).stream(),
                                                            _ -> Stream.<Refusal> empty()))
                                 .toList());
    }

    private Result<Step> step(Part part, List<? extends Part> all) {
        return switch (part) {
            case One one -> one(one, all);
            case Each each -> steps(each.steps()).flatMap(steps -> ordered(steps, each.line())).map(order -> each(each,
                                                                                                                  order));
        };
    }

    private Result<Step> one(One one, List<? extends Part> all) {
        return Result.all(action(one), instead(one, all)).map((action, instead) -> step(one, action, instead));
    }

    private Result<Action> action(One one) {
        return Option.option(calls.get(one.does()))
                     .map(call -> (Action) Action.Calls.calls(call))
                     .orElse(() -> Option.option(draft.rules().get(one.does())).map(Action.Applies::applies))
                     .toResult(refusal(Fault.UNKNOWN_ACTION,
                                       one.line(),
                                       unknownAction(one)))
                     .flatMap(action -> checkInverse(action, one));
    }

    private static String unknownAction(One one) {
        return one.does()
                  .contains("-")
               ? "step " + one.name()
                + " runs the specification " + one.does()
                + "; opening another specification is not supported yet"
               : "step " + one.name()
                + " does " + one.does()
                + ", which is neither a call nor a rule of this specification";
    }

    private Result<Action> checkInverse(Action action, One one) {
        return action instanceof Action.Calls(Call call) && call.inverse() instanceof Inverse.By(String inverse) && !calls.containsKey(inverse)
               ? refusal(Fault.UNKNOWN_INVERSE,
                         one.line(),
                         call.name() + " is undone by " + inverse + ", which is not declared").result()
               : Result.success(action);
    }

    private Result<Option<String>> instead(One one, List<? extends Part> all) {
        var known = one.instead()
                       .filter(name -> all.stream()
                                          .noneMatch(part -> part instanceof One other
                                                             && other.fallback()
                                                             && other.name()
                                                                     .equals(name)));

        return known.fold(() -> Result.success(one.instead()),
                          name -> refusal(Fault.UNKNOWN_STEP,
                                          one.line(),
                                          "step " + one.name()
                                         + " tries " + name
                                         + " when it fails; no step of that name `runs when: as fallback`").result());
    }

    private Step step(One one, Action action, Option<String> instead) {
        var checks = one.needs().stream().filter(invariants::containsKey).map(invariants::get).toList();
        var uses = new LinkedHashSet<String>();

        uses.addAll(usedBy(action));
        one.when().map(Condition::uses).onPresent(uses::addAll);
        one.needs().stream().filter(need -> !invariants.containsKey(need)).forEach(uses::add);
        checks.stream().map(Invariant::uses).forEach(uses::addAll);

        return Step.step(one.name(),
                         action,
                         uses,
                         givenBy(action),
                         failuresOf(action),
                         one.when(),
                         one.fallback(),
                         instead,
                         checks);
    }

    private static Set<String> usedBy(Action action) {
        return switch (action) {
            case Action.Calls(Call call) -> call.takes();
            case Action.Applies(Rule rule) -> rule.uses();
            case Action.ForEach _ -> Set.of();
        };
    }

    private static Set<String> givenBy(Action action) {
        return switch (action) {
            case Action.Calls(Call call) -> call.gives().stream().collect(Collectors.toSet());
            case Action.Applies(Rule rule) -> rule.gives();
            case Action.ForEach _ -> Set.of();
        };
    }

    private static List<String> failuresOf(Action action) {
        return switch (action) {
            case Action.Calls(Call call) -> call.failures();
            case Action.Applies(Rule rule) -> rule.failures();
            case Action.ForEach _ -> List.of();
        };
    }

    private static Step each(Each each, Order order) {
        var inside = order.steps().stream().flatMap(step -> step.gives()
                                                                .stream()).collect(Collectors.toSet());
        var uses = order.steps()
                        .stream()
                        .flatMap(step -> step.uses()
                                             .stream())
                        .filter(fact -> !inside.contains(fact) && !fact.equals(each.item()))
                        .collect(Collectors.toCollection(LinkedHashSet::new));

        uses.add(each.list());

        return Step.step(each.name(),
                         Action.ForEach.forEach(each.item(), order),
                         uses,
                         Set.of(each.collected()),
                         List.of(),
                         Option.none(),
                         false,
                         Option.none(),
                         List.of());
    }

    // ---- order
    private Result<Order> connected(List<Step> steps) {
        var known = known(steps);
        var lines = draft.steps().stream().collect(Collectors.toMap(Part::name, Part::line));
        var unknown = steps.stream()
                           .flatMap(step -> step.uses()
                                                .stream()
                                                .filter(fact -> Node.isFact(fact) && !known.contains(fact))
                                                .map(fact -> refusal(Fault.UNKNOWN_FACT,
                                                                     lines.get(step.name()),
                                                                     "step " + step.name()
                                                                    + " uses " + fact
                                                                    + ", which nothing gives: no input, trigger, named value or step")))
                           .toList();

        return refuseAll(steps, unknown).flatMap(all -> ordered(all, firstLine()));
    }

    private int firstLine() {
        return draft.steps()
                    .stream()
                    .mapToInt(Part::line)
                    .min()
                    .orElse(1);
    }

    private Set<String> known(List<Step> steps) {
        var known = new HashSet<>(draft.known().given());

        known.addAll(draft.known().named());
        steps.stream().map(Step::gives).forEach(known::addAll);

        return known;
    }

    private Result<Order> ordered(List<Step> steps, int line) {
        return Order.order(steps).toResult(refusal(Fault.CYCLE,
                                                   line,
                                                   "these steps wait for each other, so none can start: " + String.join(", ",
                                                                                                                        Order.waitingForEachOther(steps))));
    }

    // ---- what the caller gets
    /// Failures lists what the caller can get, no more and no less.
    private Stream<Refusal> failures(Order order) {
        var reach = new TreeSet<String>();
        var listed = draft.failures().names();

        draft.request().failure().onPresent(reach::add);
        withItems(order).filter(step -> step.instead()
                                            .isEmpty()).map(Step::failures).forEach(reach::addAll);
        draft.invariants().stream().flatMap(invariant -> invariant.failure()
                                                                  .stream()).forEach(reach::add);
        var extra = listed.stream().filter(name -> !reach.contains(name)).toList();
        var missing = reach.stream().filter(name -> !listed.contains(name)).toList();
        var refusals = new ArrayList<Refusal>();

        if (!extra.isEmpty()) {
            refusals.add(refusal(Fault.FAILURES_LIST,
                                 draft.failures().line(),
                                 "Failures lists " + String.join(", ", extra) + ", which never reaches the caller"));
        }

        if (!missing.isEmpty()) {
            refusals.add(refusal(Fault.FAILURES_LIST,
                                 draft.failures().line(),
                                 "Failures leaves out " + String.join(", ", missing) + ", which the caller can get"));
        }

        return refusals.stream();
    }

    private static Stream<Step> withItems(Order order) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step.action() instanceof Action.ForEach(_, Order items)
                                     ? Stream.concat(Stream.of(step),
                                                     items.steps().stream())
                                     : Stream.of(step));
    }

    private Stream<Refusal> outputs(Order order) {
        var known = known(order.steps());

        return draft.result()
                    .uses()
                    .stream()
                    .filter(use -> !known.contains(use.name()))
                    .map(use -> refusal(Fault.OUTPUT_SOURCE,
                                        use.line(),
                                        "the output uses " + use.name()
                                       + ", which nothing gives: no input, trigger, named value or step"));
    }

    // ---- refusals
    private static <T> Result<T> refuseAll(T value, List<Refusal> refusals) {
        return refusals.isEmpty()
               ? Result.success(value)
               : Refused.refused(refusals).result();
    }

    private static List<Refusal> refusals(Cause cause) {
        return cause.stream()
                    .flatMap(Resolver::flatten)
                    .toList();
    }

    private static Stream<Refusal> flatten(Cause cause) {
        return switch (cause) {
            case Refusal refusal -> Stream.of(refusal);
            case Refused refused -> refused.refusals().stream();
            default -> Stream.empty();
        };
    }

    private Refusal refusal(Fault fault, int line, String text) {
        return Refusal.refusal(fault, file, line, text);
    }
}
