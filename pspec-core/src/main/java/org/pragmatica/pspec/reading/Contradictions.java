package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeSet;
import java.util.function.Predicate;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Invariant;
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
                             process.stream()
                                    .flatMap(one -> Stream.of(steps(one.order()),
                                                              notUndone(one.order()),
                                                              neverAsked(one.order()))
                                                          .flatMap(refusals -> refusals)))
                     .toList();
    }

    // ---- what would be left out in silence
    /// An inverse, and the call that records what is left, need no inverse of their own. So it is asked for where a step
    /// makes the change, once for each call.
    private Stream<Refusal> notUndone(Order order) {
        var asked = new HashSet<String>();

        return Opened.withItems(order).flatMap(step -> step.change()
                                                           .filter(call -> call.inverse() == Inverse.Absent.UNSTATED)
                                                           .filter(call -> asked.add(call.name()))
                                                           .stream()
                                                           .map(call -> refusal(Fault.CALL_INCOMPLETE,
                                                                                step,
                                                                                changes(step, call)
                                                                               + ", and nothing says how that is undone; name its `inverse`, "
                                                                               + "or write `inverse: cannot be undone`")));
    }

    private static String changes(Step step, Call call) {
        return step.action() instanceof Action.Runs
               ? "runs " + call.name() + ", which changes something"
               : "does " + call.name() + ", which has an effect";
    }

    /// An invariant that refuses does so before the steps that need it, and nowhere else.
    private Stream<Refusal> neverAsked(Order order) {
        var asked = Opened.withItems(order)
                          .flatMap(step -> step.checks()
                                               .stream())
                          .map(Invariant::name)
                          .collect(Collectors.toSet());

        return draft.invariants()
                    .stream()
                    .filter(invariant -> !asked.contains(invariant.name()))
                    .flatMap(invariant -> invariant.failure()
                                                   .stream()
                                                   .map(failure -> Refusal.refusal(Fault.NEVER_ASKED,
                                                                                   file,
                                                                                   invariant.line(),
                                                                                   invariant.name()
                                                                                  + " fails with " + failure
                                                                                  + ", but no step needs it, so it never refuses anything; "
                                                                                  + "write `- needs: " + invariant.name()
                                                                                  + "` in every step that must not run without it")));
    }

    // ---- one call
    private Stream<Refusal> call(Node leaf, Call call) {
        return Stream.of(idle(call),
                         notTaken(call),
                         spared(call,
                                Keys.keys(leaf.children(),
                                          "LeafKey").list("takes").toList(),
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

    private static Stream<String> spared(Call call, List<String> takes, List<String> spared) {
        return spared.stream()
                     .flatMap(fact -> Stream.concat(said(!call.takes().contains(fact) && !takes.contains(fact),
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
        var all = Opened.withItems(order).toList();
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
                                                    .flatMap(other -> both(step, other, all))),
                         steps.stream()
                              .filter(Step::fallback)
                              .flatMap(step -> fallback(step,
                                                        triedBefore(step, steps).toList(),
                                                        steps)),
                         steps.stream().flatMap(this::onlyFor),
                         inside)
                     .flatMap(refusals -> refusals);
    }

    /// If two steps could fail in one run, it would have to run twice; and what the one that did not fail has changed would
    /// be forgotten when the fallback fails.
    private Stream<Refusal> fallback(Step step, List<Step> tried, List<Step> steps) {
        if (tried.isEmpty()) {
            return Stream.of(refusal(Fault.WRONG_FALLBACK,
                                     step,
                                     "runs as fallback, but no step says `if it fails: try " + step.name() + "`"));
        }

        return tried.stream()
                    .flatMap(one -> tried.stream()
                                         .skip(tried.indexOf(one) + 1L)
                                         .filter(other -> !isNeverWith(one, other, steps))
                                         .map(other -> refusal(Fault.WRONG_FALLBACK,
                                                               step,
                                                               "is the fallback of step " + one.name()
                                                              + " and of step " + other.name()
                                                              + "; both can run and fail, so give each its own")));
    }

    /// When another specification fails, some of its steps could end this process too and others not, and nothing says
    /// what is undone in the end.
    private Stream<Refusal> onlyFor(Step step) {
        var tries = "tries " + step.instead().or("") + " only for ";

        return step.opened()
                   .isPresent() && !step.onlyFor()
                                        .isEmpty()
               ? Stream.of(refusal(Fault.CANNOT_TRY,
                                   step,
                                   tries + String.join(", ", step.onlyFor())
                                  + ", and runs another specification; what is tried instead of one is for every failure, so leave out `only for`"))
               : step.onlyFor()
                     .stream()
                     .filter(failure -> !step.failures()
                                             .contains(failure))
                     .map(failure -> refusal(Fault.NOT_ITS_FAILURE,
                                             step,
                                             tries + failure
                                            + ", which it cannot fail with; it can fail with " + (step.failures()
                                                                                                      .isEmpty()
                                                                                                  ? "nothing"
                                                                                                  : String.join(", ",
                                                                                                                step.failures()))));
    }

    private Stream<Refusal> both(Step step, Step other, List<Step> all) {
        var given = shared(step.gives(), other.gives());
        var used = usedUpByBoth(step, other, all);

        return Stream.concat(given.stream()
                                  .map(fact -> refusal(Fault.GIVEN_TWICE,
                                                       step,
                                                       "gives " + fact
                                                      + ", and so does step " + other.name()
                                                      + "; both can run, so which one counts? "
                                                      + "Let both ask the same fact for different answers, such as `X is present` and `X is missing`")),
                             used.stream()
                                 .map(fact -> refusal(Fault.USED_UP_TWICE,
                                                      step,
                                                      "uses up " + fact
                                                     + ", and so does step " + other.name()
                                                     + "; both can run, and there is only one")));
    }

    /// A step inside a `For each` may never run together with the other one, although the whole does.
    private static Set<String> usedUpByBoth(Step step, Step other, List<Step> all) {
        var others = Opened.usedUpBy(other).toList();

        return Opened.usedUpBy(step)
                     .filter(one -> others.stream()
                                          .filter(two -> two.fact()
                                                            .equals(one.fact()))
                                          .anyMatch(two -> !isNeverWith(one.step(),
                                                                        two.step(),
                                                                        all)))
                     .map(Opened.UsedUp::fact)
                     .collect(Collectors.toCollection(TreeSet::new));
    }

    private static Set<String> shared(Set<String> one, Set<String> other) {
        var shared = new TreeSet<>(one);

        shared.retainAll(other);

        return shared;
    }

    /// Never both with success: they never run together, or one is tried only when the other has failed.
    private static boolean isEither(Step one, Step other, List<Step> steps) {
        return isInstead(one, other, steps) || isInstead(other, one, steps);
    }

    private static boolean isInstead(Step fallback, Step step, List<Step> steps) {
        return isNeverWith(fallback, step, steps) || isTriedOnlyAfter(fallback,
                                                                      steps,
                                                                      first -> first == step || isInstead(first,
                                                                                                          step,
                                                                                                          steps));
    }

    /// Never both, not even when one fails. A fallback runs only where a step that tries it was to run.
    private static boolean isNeverWith(Step one, Step other, List<Step> steps) {
        return one.excludes(other) || isTriedOnlyAfter(one, steps, first -> isNeverWith(first, other, steps)) || isTriedOnlyAfter(other,
                                                                                                                                  steps,
                                                                                                                                  first -> isNeverWith(one,
                                                                                                                                                       first,
                                                                                                                                                       steps));
    }

    /// Whichever step tries it: one is not enough, because it may be another one that fails.
    private static boolean isTriedOnlyAfter(Step fallback, List<Step> steps, Predicate<Step> such) {
        var tried = triedBefore(fallback, steps).toList();

        return ! tried.isEmpty() && tried.stream()
                                         .allMatch(such);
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
