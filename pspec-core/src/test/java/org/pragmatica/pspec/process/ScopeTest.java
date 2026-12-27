package org.pragmatica.pspec.process;

import org.junit.jupiter.api.Test;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Request;
import org.pragmatica.pspec.model.Step;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.Set;
import java.util.TreeSet;
import java.util.stream.IntStream;
import java.util.stream.LongStream;

import static org.assertj.core.api.Assertions.assertThat;

/// Lets one step of a random process run another random process, whose steps, facts and calls have the same names, fails
/// each step inside, and compares what the language says is undone with what `Scope` tells the reader. An inner step
/// may use up a fact of the outer process.
class ScopeTest {
    private static final int OUTER = 5;

    /// `inner` marks a step of the specification that is run.
    private record Done(boolean inner, Step step) {}

    private record Nested(RandomProcess outer, Step runner, RandomProcess inner) {}

    @Test
    void undo_saysWhatHappens_insideAnotherSpecification() {
        var checked = LongStream.range(0, 20_000).mapToObj(ScopeTest::nested).mapToInt(ScopeTest::assertSaysWhatHappens).sum();

        assertThat(checked).isGreaterThan(100_000);
    }

    @Test
    void inside_leavesOutTheOuterProcess_whenSomethingElseIsTried() {
        LongStream.range(0, 2_000).mapToObj(ScopeTest::nested).forEach(nested -> {
            var tried = with(nested.runner, nested.runner.action(), Option.some("other"));
            var inner = process(nested.inner);
            var scope = Scope.scope(nested.outer.order(), nested.outer.calls()).inside(tried, inner);

            inner.order().steps().forEach(step -> assertThat(scope.undo(step)).isEqualTo(Scope.scope(inner).undo(step)));
        });
    }

    private static int assertSaysWhatHappens(Nested nested) {
        var inner = process(nested.inner);
        var scope = Scope.scope(nested.outer.order(), nested.outer.calls()).inside(asSpecification(nested), inner);

        return inner.order().steps().stream().mapToInt(failed -> assertFails(nested, failed, scope.undo(failed))).sum();
    }

    /// It takes nothing that is given inside: such a name means the inner fact.
    private static Step asSpecification(Nested nested) {
        var call = nested.runner.call().unwrap();
        var takes = new HashSet<>(call.takes());

        nested.inner.order().steps().stream().map(Step::gives).forEach(takes::removeAll);
        return with(nested.runner, Action.Runs.runs(Call.call("inner-one", takes, call.gives(), call.failures(), call.changes(), call.inverse(), call.replaces(), call.restores()), process(nested.inner)), Option.none());
    }

    private static int assertFails(Nested nested, Step failed, Undo said) {
        var outer = nested.outer.order();
        var inner = nested.inner.order();
        int checked = 0;
        var always = new HashSet<String>();
        var ever = new HashSet<String>();

        for (var around : subsets(outer.steps().stream().filter(step -> step != nested.runner).toList())) {
            if (!isPossible(around, outer, nested.runner)) {
                continue;
            }
            for (var inside : subsets(inner.steps().stream().filter(step -> step != failed).toList())) {
                if (isPossible(inside, inner, failed)) {
                    assertThat(told(said, around, inside, nested)).as("%s fails after %s and inner %s, told %s, in %s", failed.name(), names(around), names(inside), said, nested)
                                                                  .isEqualTo(undone(around, inside, nested));
                    var shown = shown(around, inside, nested).keySet();

                    if (checked++ == 0) {
                        always.addAll(shown);
                    }
                    always.retainAll(shown);
                    ever.addAll(shown);
                }
            }
        }
        assertExact(said, always, ever, nested);
        return checked;
    }

    /// It says "if done" only of what may not be done, and names nothing that cannot be done by then.
    private static void assertExact(Undo said, Set<String> always, Set<String> ever, Nested nested) {
        if (said instanceof Undo.Reversed(var parts, var unlessDone)) {
            var reversals = parts.stream().map(Undo.Reversal.class::cast).toList();

            assertThat(ever).as("%s in %s", said, nested).containsAll(unlessDone);
            reversals.forEach(reversal -> assertThat(ever).as("%s in %s", said, nested).contains(reversal.name()).containsAll(reversal.unlessDone().stream().flatMap(List::stream).toList()));
            reversals.forEach(reversal -> assertThat(reversal.certain()).as("%s of %s in %s", reversal.name(), said, nested).isEqualTo(always.contains(reversal.name())));
        }
    }

    private static List<List<Step>> subsets(List<Step> steps) {
        return IntStream.range(0, 1 << steps.size()).mapToObj(bits -> IntStream.range(0, steps.size()).filter(i -> (bits >> i & 1) == 1).mapToObj(steps::get).toList()).toList();
    }

    private static boolean isPossible(List<Step> done, Order order, Step failed) {
        return done.stream().noneMatch(step -> order.isBefore(failed, step))
               && order.steps().stream().filter(step -> !done.contains(step)).noneMatch(step -> order.isBefore(step, failed) || done.stream().anyMatch(later -> order.isBefore(step, later)));
    }

    /// The language: latest position first, where the inner steps stand in the place of the one that runs them.
    private static List<String> undone(List<Step> around, List<Step> inside, Nested nested) {
        var all = new ArrayList<Done>();
        var outer = nested.outer.order();

        outer.steps().stream().filter(step -> outer.position(step) < outer.position(nested.runner)).filter(around::contains).forEach(step -> all.add(new Done(false, step)));
        nested.inner.order().steps().stream().filter(inside::contains).forEach(step -> all.add(new Done(true, step)));
        outer.steps().stream().filter(step -> outer.position(step) > outer.position(nested.runner)).filter(around::contains).forEach(step -> all.add(new Done(false, step)));

        if (all.stream().anyMatch(done -> done.step.isIrreversible())) {
            return List.of();
        }
        var inPlace = new TreeSet<Integer>();

        IntStream.range(0, all.size()).filter(i -> all.get(i).step.change().isPresent()).forEach(i -> {
            replaced(all.get(i)).forEach(fact -> giver(fact, all.get(i).inner, all, nested).ifPresent(inPlace::remove));
            inPlace.add(i);
        });
        var result = new ArrayList<String>();

        while (!inPlace.isEmpty()) {
            var last = all.get(inPlace.pollLast());

            result.add(label(last));
            restored(last, nested).forEach(fact -> giver(fact, last.inner, all, nested).ifPresent(inPlace::add));
        }
        return result;
    }

    private static Set<String> replaced(Done done) {
        return done.step.change().map(Call::replaces).or(Set.of());
    }

    private static Set<String> restored(Done done, Nested nested) {
        var calls = done.inner ? nested.inner.calls() : nested.outer.calls();

        return Option.option(calls.get("undo" + done.step.name().substring(1))).map(Call::restores).or(Set.of());
    }

    /// An inner name means the inner fact, unless only the outer process has it.
    private static java.util.OptionalInt giver(String fact, boolean inner, List<Done> all, Nested nested) {
        boolean own = inner && nested.inner.order().steps().stream().anyMatch(step -> step.gives().contains(fact));

        return IntStream.range(0, all.size()).filter(i -> all.get(i).inner == own && all.get(i).step.change().isPresent() && all.get(i).step.gives().contains(fact)).findFirst();
    }

    private static String label(Done done) {
        return done.inner ? "inner " + done.step.name() : done.step.name();
    }

    private static List<String> told(Undo undo, List<Step> around, List<Step> inside, Nested nested) {
        var shown = shown(around, inside, nested);

        return switch (undo) {
            case Undo.Fixed _ -> List.of();
            case Undo.Reversed(var parts, var unlessDone) -> unlessDone.stream().anyMatch(shown::containsKey)
                                                                ? List.of()
                                                                : parts.stream()
                                                                           .map(Undo.Reversal.class::cast)
                                                                           .filter(reversal -> reversal.certain() || shown.containsKey(reversal.name()))
                                                                           .filter(reversal -> reversal.unlessDone().stream().noneMatch(shown.keySet()::containsAll))
                                                                           .map(reversal -> shown.getOrDefault(reversal.name(), "not done: " + reversal.name()))
                                                                           .toList();
        };
    }

    /// What the tool calls each step that is done, and what it is.
    private static Map<String, String> shown(List<Step> around, List<Step> inside, Nested nested) {
        var outerNames = nested.outer.order().steps().stream().filter(step -> step != nested.runner).map(Step::name).toList();
        var shown = new HashMap<String, String>();

        around.forEach(step -> shown.put(step.name(), step.name()));
        inside.forEach(step -> shown.put(outerNames.contains(step.name()) ? step.name() + " of " + nested.runner.name() : step.name(), "inner " + step.name()));
        return shown;
    }

    private static List<String> names(List<Step> steps) {
        return steps.stream().map(Step::name).toList();
    }

    // ---- making one
    private static Nested nested(long seed) {
        var random = new Random(seed);
        var outer = RandomProcess.randomProcess(seed, OUTER, false);
        var runner = outer.order().steps().get(1 + random.nextInt(OUTER - 1));
        var inner = RandomProcess.randomProcess(seed + 1_000_000, 1 + random.nextInt(3), false);
        var free = runner.uses().stream().filter(fact -> isFree(fact, runner, outer) && inner.order().steps().stream().noneMatch(step -> step.gives().contains(fact))).sorted().findFirst();

        return new Nested(outer, runner, free.map(fact -> usingUp(fact, inner, random)).orElse(inner));
    }

    /// Given for certain, and used up by nobody else.
    private static boolean isFree(String fact, Step runner, RandomProcess outer) {
        return outer.order().steps().stream().filter(step -> step != runner).noneMatch(step -> step.change().map(Call::replaces).or(Set.of()).contains(fact));
    }

    private static RandomProcess usingUp(String fact, RandomProcess inner, Random random) {
        var changing = inner.order().steps().stream().filter(step -> step.change().filter(call -> call.replaces().isEmpty()).isPresent()).findFirst();

        return changing.map(step -> usingUp(fact, step, inner, random.nextBoolean())).orElse(inner);
    }

    private static RandomProcess usingUp(String fact, Step step, RandomProcess inner, boolean restores) {
        var call = step.call().unwrap();
        var takes = new HashSet<>(call.takes());

        takes.add(fact);
        var using = Call.call(call.name(), takes, call.gives(), call.failures(), true, call.inverse(), Set.of(fact), Set.of());
        var calls = new HashMap<>(inner.calls());
        var undo = "undo" + step.name().substring(1);
        var back = calls.get(undo);

        calls.put(call.name(), using);
        calls.put(undo, Call.call(undo, back.takes(), back.gives(), back.failures(), true, back.inverse(), Set.of(), restores ? Set.of(fact) : Set.of()));
        var steps = inner.order().steps().stream().map(one -> one == step ? with(one, Action.Calls.calls(using), one.instead()) : one).toList();

        return new RandomProcess(Order.order(steps).unwrap(), Map.copyOf(calls));
    }

    private static Step with(Step step, Action action, Option<String> instead) {
        return Step.step(step.name(), action, step.uses(), step.gives(), step.failures(), step.when(), step.fallback(), instead, List.of(), step.checks());
    }

    private static Process process(RandomProcess random) {
        return Process.process(Request.request(List.of(), List.of(), Option.none()), random.order(), random.calls(), Set.of(), Option.none());
    }
}
