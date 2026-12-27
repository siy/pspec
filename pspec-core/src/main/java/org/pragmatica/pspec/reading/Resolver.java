package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.HashMap;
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
import org.pragmatica.pspec.process.Leftover;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.process.Scope;
import org.pragmatica.pspec.reading.Draft.Each;
import org.pragmatica.pspec.reading.Draft.One;
import org.pragmatica.pspec.reading.Draft.Part;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;
import org.pragmatica.pspec.refusal.Refused;


/// Replaces every name in the steps by what it names, and puts the steps in order.
record Resolver(String file,
                Draft draft,
                Map<String, Call> calls,
                Map<String, Invariant> invariants,
                Others others,
                Map<String, String> types) {
    private static final String LIST_OF = "list of ";

    /// `process` is absent when `refusals` hide the order of the steps, or when there are no steps.
    record Resolved(Option<Process> process, List<Refusal> refusals) {
        static Resolved resolved(Option<Process> process, List<Refusal> refusals) {
            return new Resolved(process, refusals);
        }
    }

    /// `types` has what this specification declares, with what it uses of a guarantees file.
    static Resolver resolver(String file, Draft draft, Declared shared, Others others, Map<String, String> types) {
        return new Resolver(file,
                            draft,
                            both(draft.declared().callsWith(shared),
                                 others.undoing()),
                            draft.invariants()
                                 .stream()
                                 .collect(Collectors.toMap(Invariant::name,
                                                           invariant -> invariant,
                                                           (first, _) -> first)),
                            others,
                            types);
    }

    private static Map<String, Call> both(Map<String, Call> declared, Map<String, Call> undoing) {
        var all = new HashMap<>(undoing);

        all.putAll(declared);

        return Map.copyOf(all);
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
        var refusals = Stream.of(failures(order),
                                 outputs(order),
                                 specifications(),
                                 repetitions(order),
                                 collections(order),
                                 Transactions.transactions(file, draft, order, calls).refusals().stream())
                             .flatMap(all -> all)
                             .toList();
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

    private Stream<Refusal> repetitions(Order order) {
        return Repetitions.repetitions(file, draft, order, calls)
                          .refusals()
                          .stream();
    }

    /// What a `For each` collects is declared, and some step in it gives the items.
    private Stream<Refusal> collections(Order order) {
        return loops().flatMap(each -> each.collected()
                                           .stream()
                                           .flatMap(list -> collection(each, list, order)));
    }

    private Stream<Refusal> collection(Each each, String list, Order order) {
        if (!types.containsKey(list)) {
            return Stream.of(refusal(Fault.UNDECLARED,
                                     each.line(),
                                     list
                                    + " is collected here and declared nowhere; say under `## Facts` what it is a list of, or leave out `, collected as " + list
                                    + "` when nothing uses it"));
        }

        var element = elementOf(list);

        if (element.isEmpty()) {
            return Stream.of(refusal(Fault.NEVER_FILLED,
                                     each.line(),
                                     list
                                    + " is collected here, so it is a list; it is declared as `" + types.get(list)
                                    + "`"));
        }

        return isGivenIn(order, each.name(), element)
               ? Stream.empty()
               : Stream.of(refusal(Fault.NEVER_FILLED,
                                   each.line(),
                                   list
                                  + " is a list of " + element
                                  + ", and no step here gives one; leave out `, collected as " + list
                                  + "`, or let a step give it"));
    }

    private static boolean isGivenIn(Order order, String loop, String element) {
        return order.find(loop)
                    .map(Step::action)
                    .stream()
                    .filter(Action.ForEach.class::isInstance)
                    .map(Action.ForEach.class::cast)
                    .flatMap(each -> each.steps()
                                         .steps()
                                         .stream())
                    .anyMatch(step -> step.gives()
                                          .contains(element));
    }

    // ---- names
    private Result<List<Part>> names() {
        return refuseAll(draft.steps(),
                         Stream.concat(Stream.of(draft.steps()),
                                       loops().collect(Collectors.groupingBy(Each::item))
                                            .values()
                                            .stream()
                                            .map(same -> same.stream()
                                                             .flatMap(each -> each.steps()
                                                                                  .stream())
                                                             .toList()))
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
            case Each each -> steps(each.steps()).flatMap(steps -> withoutItsOwnList(steps, each)).flatMap(steps -> ordered(steps,
                                                                                                                            each.line())).map(order -> each(each,
                                                                                                                                                            order));
        };
    }

    /// What is collected is there only when every item is done.
    private Result<List<Step>> withoutItsOwnList(List<Step> steps, Each each) {
        if (each.collected().filter(each.list()::equals).isPresent()) {
            return refusal(Fault.CYCLE,
                           each.line(),
                           "this `For each` goes over " + each.list()
                          + ", which it collects itself; what comes out needs a name of its own").result();
        }

        return refuseAll(steps,
                         steps.stream()
                              .filter(step -> each.collected()
                                                  .filter(step.uses()::contains)
                                                  .isPresent())
                              .map(step -> refusal(Fault.CYCLE,
                                                   each.line(),
                                                   "step " + step.name()
                                                  + " uses " + each.collected()
                                                                   .or("")
                                                  + ", which is complete only after the last item; move it out of this `For each`"))
                              .toList());
    }

    private Result<Step> one(One one, List<? extends Part> all) {
        return Result.all(action(one).flatMap(action -> withoutItsOwnFact(action, one)),
                          instead(one, all))
                     .map((action, instead) -> step(one, action, instead));
    }

    /// It would wait for itself. Whether a fact is missing is something that the step which gives it may well ask.
    private Result<Action> withoutItsOwnFact(Action action, One one) {
        return refuseAll(action,
                         Stream.concat(usedBy(action).stream(),
                                       one.needs().stream())
                               .filter(givenBy(action)::contains)
                               .distinct()
                               .sorted()
                               .map(fact -> refusal(Fault.CYCLE,
                                                    one.line(),
                                                    "step " + one.name()
                                                   + " uses " + fact
                                                   + ", which it gives itself; what comes out needs a name of its own"))
                               .toList());
    }

    private Result<Action> action(One one) {
        return Others.isSpecification(one.does())
               ? specification(one)
               : ownAction(one);
    }

    private Result<Action> specification(One one) {
        return Option.option(others.opened().get(one.does()))
                     .map(opened -> opened.fold(why -> refusal(Fault.SPECIFICATION,
                                                               one.line(),
                                                               "step " + one.name()
                                                              + " runs " + one.does()
                                                              + ": " + why.message()).<Action> result(),
                                                other -> checkInverse(Action.Runs.runs(other.call(),
                                                                                       other.process()),
                                                                      other.call(),
                                                                      one)))
                     .or(() -> ownAction(one));
    }

    private Result<Action> ownAction(One one) {
        return Option.option(calls.get(one.does()))
                     .map(call -> (Action) Action.Calls.calls(call))
                     .orElse(() -> Option.option(draft.rules().get(one.does())).map(Action.Applies::applies))
                     .toResult(refusal(Fault.UNKNOWN_ACTION,
                                       one.line(),
                                       unknownAction(one)))
                     .flatMap(action -> checkInverse(action, one));
    }

    private static String unknownAction(One one) {
        return "step " + one.name()
             + " does " + one.does()
             + ", which is neither a call nor a rule of this specification";
    }

    private Result<Action> checkInverse(Action action, One one) {
        return action instanceof Action.Calls(Call call)
               ? checkInverse(action, call, one)
               : Result.success(action);
    }

    private Result<Action> checkInverse(Action action, Call call, One one) {
        return call.inverse() instanceof Inverse.By(String inverse) && !calls.containsKey(inverse)
               ? refusal(Fault.UNKNOWN_INVERSE,
                         one.line(),
                         call.name()
                        + " is undone by " + inverse + (Others.isSpecification(inverse)
                                                        ? ", and there is no readable file " + inverse + Language.ENDING
                                                         + " beside this one"
                                                        : ", which is not declared")).result()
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
                         one.onlyFor(),
                         checks);
    }

    private static Set<String> usedBy(Action action) {
        return switch (action) {
            case Action.Calls(Call call) -> call.takes();
            case Action.Runs(Call call, _) -> call.takes();
            case Action.Applies(Rule rule) -> rule.uses();
            case Action.ForEach _ -> Set.of();
        };
    }

    private static Set<String> givenBy(Action action) {
        return switch (action) {
            case Action.Calls(Call call) -> call.gives().stream().collect(Collectors.toSet());
            case Action.Runs(Call call, _) -> call.gives().stream().collect(Collectors.toSet());
            case Action.Applies(Rule rule) -> rule.gives();
            case Action.ForEach _ -> Set.of();
        };
    }

    private static List<String> failuresOf(Action action) {
        return switch (action) {
            case Action.Calls(Call call) -> call.failures();
            case Action.Runs(Call call, _) -> call.failures();
            case Action.Applies(Rule rule) -> rule.failures();
            case Action.ForEach _ -> List.of();
        };
    }

    private Step each(Each each, Order order) {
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
                         Action.ForEach.forEach(each.item(),
                                                each.list(),
                                                each.collected().map(this::elementOf).or(""),
                                                order),
                         uses,
                         each.collected().stream().collect(Collectors.toSet()),
                         List.of(),
                         Option.none(),
                         false,
                         Option.none(),
                         List.of(),
                         List.of());
    }

    private String elementOf(String list) {
        return Option.option(types.get(list))
                     .filter(type -> type.startsWith(LIST_OF))
                     .map(type -> type.substring(LIST_OF.length()))
                     .or("");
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
                                                                    + " uses " + fact + inChecks(step, fact)
                                                                    + ", which nothing gives: no input, trigger, named value or step" + collected(fact,
                                                                                                                                                  known))))
                           .toList();

        return refuseAll(steps, unknown).flatMap(all -> ordered(all, firstLine()));
    }

    /// The invariants that the step needs and that ask for the fact: that is where it is written, not at the step.
    private static String inChecks(Step step, String fact) {
        var names = step.checks()
                        .stream()
                        .filter(invariant -> invariant.uses()
                                                      .contains(fact))
                        .map(Invariant::name)
                        .collect(Collectors.joining(", "));

        return names.isEmpty()
               ? ""
               : " for " + names;
    }

    /// Outside its `For each` an item is known only through the list.
    private String collected(String fact, Set<String> known) {
        return known.stream()
                    .filter(list -> elementOf(list).equals(fact))
                    .sorted()
                    .findFirst()
                    .map(list -> "; there is a list of them, so write `" + list + ".<field>`")
                    .orElse("");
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
        return Order.order(steps).toResult(refusal(Fault.CYCLE, line, waiting(steps)));
    }

    private static String waiting(List<Step> steps) {
        var names = Order.waitingForEachOther(steps);
        var transactions = steps.stream()
                                .filter(step -> names.contains(step.name()))
                                .flatMap(step -> step.transaction()
                                                     .stream())
                                .distinct()
                                .sorted()
                                .toList();

        return "these steps wait for each other, so none can start: " + String.join(", ", names) + (transactions.isEmpty()
                                                                                                    ? ""
                                                                                                    : "; what the transaction " + String.join(", ",
                                                                                                                                              transactions)
                                                                                                     + " gives is there only when all its calls are done, so no step can stand between them");
    }

    // ---- what the caller gets
    /// Failures lists what the caller can get, no more and no less.
    private Stream<Refusal> failures(Order order) {
        var reach = new TreeSet<String>();
        var listed = draft.failures().names();

        draft.request().failure().onPresent(reach::add);
        Opened.withItems(order).map(Step::ending).forEach(reach::addAll);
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

    private Stream<Refusal> outputs(Order order) {
        var known = known(order.steps());

        return Stream.concat(draft.result()
                                  .uses()
                                  .stream()
                                  .filter(use -> !known.contains(use.name()))
                                  .map(use -> refusal(Fault.OUTPUT_SOURCE,
                                                      use.line(),
                                                      "the output uses " + use.name()
                                                     + ", which nothing gives: no input, trigger, named value or step")),
                             draft.result()
                                  .fact()
                                  .stream()
                                  .filter(fact -> draft.result()
                                                       .uses()
                                                       .isEmpty() && !known.contains(fact))
                                  .map(fact -> refusal(Fault.OUTPUT_SOURCE,
                                                       draft.result().line(),
                                                       "the output is " + fact
                                                      + ", which nothing gives; let a step give it, or say under it which fields it has")));
    }

    // ---- other specifications
    private Stream<Refusal> specifications() {
        return draft.steps()
                    .stream()
                    .flatMap(part -> switch (part) {
                                 case One one -> Stream.of(one);
                                 case Each each -> each.steps().stream();
                             })
                    .flatMap(one -> Option.option(others.opened().get(one.does()))
                                          .flatMap(Result::option)
                                          .stream()
                                          .flatMap(other -> specification(one, other)));
    }

    private Stream<Refusal> specification(One one, Opened other) {
        var refusals = new ArrayList<Refusal>();
        var runs = "step " + one.name() + " runs " + one.does();

        if (other.draft()) {
            refusals.add(refusal(Fault.NOT_FINAL, one.line(), runs + ", which is still a draft"));
        }

        if (one.instead().isPresent() && Scope.mayNeedAPerson(other.process())) {
            refusals.add(refusal(Fault.CANNOT_TRY,
                                 one.line(),
                                 runs
                                + ", which can fail after a change that cannot be undone; a person must finish that, so nothing can be tried instead"));
        } else if (one.instead().isPresent()) {
            Leftover.missing(other.process()).forEach(fact -> refusals.add(refusal(Fault.CANNOT_TRY,
                                                                                   one.line(),
                                                                                   runs
                                                                                  + ", which can fail after it used up " + fact
                                                                                  + ", and undoing that may not bring it back; what is tried instead goes on as if it had never run, so let the inverse restore " + fact
                                                                                  + " and never fail")));
        }

        other.sometimesUsedUp()
             .stream()
             .sorted()
             .map(fact -> refusal(Fault.MAY_USE_UP,
                                  one.line(),
                                  runs
                                 + ", which replaces " + fact
                                 + " on some ways through and not on others; whether it is still in place afterwards must be certain"))
             .forEach(refusals::add);
        other.declaredOtherwise(types)
             .stream()
             .map(fact -> refusal(Fault.DECLARED_OTHERWISE,
                                  one.line(),
                                  runs
                                 + ", and " + fact
                                 + " is not the same there: here it is `" + types.get(fact)
                                 + "`, there `" + other.types()
                                                       .get(fact)
                                 + "`"))
             .forEach(refusals::add);
        other.output()
             .stream()
             .flatMap(output -> Agreement.differences(types, output, "here", "there")
                                         .stream()
                                         .map(difference -> refusal(Fault.DECLARED_OTHERWISE,
                                                                    one.line(),
                                                                    runs
                                                                   + ", and " + output.key()
                                                                   + " is not the same there: " + difference)))
             .forEach(refusals::add);

        return refusals.stream();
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
