package org.pragmatica.pspec.process;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.Set;
import java.util.stream.IntStream;

/// A process with random dependencies and effects. Step `s3` gives `F3` and is undone by `undo3`.
record RandomProcess(Order order, Map<String, Call> calls) {
    private static final List<String> CONDITIONS = List.of("A is x", "A is y", "B is x");

    static RandomProcess randomProcess(long seed, int size, boolean conditions) {
        return randomProcess(seed, size, conditions, false);
    }

    /// With fallbacks, a step is sometimes tried when the step before it fails, and mostly gives the same.
    static RandomProcess randomProcess(long seed, int size, boolean conditions, boolean fallbacks) {
        var random = new Random(seed);
        var calls = new HashMap<String, Call>();
        var steps = new ArrayList<Step>();

        IntStream.range(0, size).forEach(i -> {
            var before = List.copyOf(steps);
            boolean fallback = fallbacks && i > 0 && random.nextInt(3) == 0;

            steps.add(step(i, random, calls, conditions, before, fallback));
            if (fallback) {
                steps.set(i - 1, trying(steps.get(i - 1), "s" + i));
            }
        });

        return new RandomProcess(Order.order(steps).fold(() -> { throw new AssertionError("a random process has no cycle"); }, order -> order), Map.copyOf(calls));
    }

    /// Some steps that stand side by side are made one transaction: both have the condition of the first, and one inverse
    /// restores what both used up. Nothing can stand between them, because steps only use what comes before them.
    static RandomProcess withTransactions(long seed, int size) {
        var random = new Random(~seed);
        var plain = randomProcess(seed, size, seed % 2 == 0);
        var steps = new ArrayList<>(IntStream.range(0, size).mapToObj(i -> plain.order().find("s" + i).unwrap()).toList());
        var calls = new HashMap<>(plain.calls());

        for (int i = 1; i < size; i++) {
            int first = Math.max(0, i - 1 - random.nextInt(3));
            var one = steps.get(first);
            var other = steps.get(i);

            if (random.nextInt(2) == 0 && canBeOne(one, other, steps)) {
                var restores = new HashSet<>(calls.get("undo" + first).restores());

                restores.addAll(calls.get("undo" + i).restores());
                restores.removeAll(one.gives());
                steps.set(first, inTransaction(one, one.when(), i));
                steps.set(i, inTransaction(other, one.when(), i));
                if (Order.order(steps).isEmpty()) {
                    steps.set(first, one);
                    steps.set(i, other);
                } else {
                    calls.put("undoT" + i, undoing("undoT" + i, restores));
                }
            }
        }
        restoreWhatTransactionsGave(steps, calls);
        return new RandomProcess(Order.order(steps).fold(() -> { throw new AssertionError("a random process has no cycle"); }, order -> order), Map.copyOf(calls));
    }

    /// What a transaction gave comes back when that which used it up is undone, and so on for what stands for it.
    private static void restoreWhatTransactionsGave(List<Step> steps, Map<String, Call> calls) {
        var kept = new HashSet<String>();

        steps.stream().filter(step -> step.transaction().isPresent()).forEach(step -> kept.addAll(step.gives()));
        steps.forEach(step -> {
            var back = new HashSet<>(step.change().map(Call::replaces).or(Set.of()));

            back.retainAll(kept);
            step.transaction().onPresent(name -> steps.stream().filter(step::isTogetherWith).forEach(other -> back.removeAll(other.gives())));
            if (!back.isEmpty()) {
                var name = step.transaction().map(all -> "undo" + all).or("undo" + step.name().substring(1));

                back.addAll(calls.get(name).restores());
                calls.put(name, undoing(name, back));
                kept.addAll(step.gives());
            }
        });
    }

    private static Call undoing(String name, Set<String> restores) {
        return Call.call(name, Set.of(), Option.none(), List.of("Not" + name), true, Inverse.Absent.UNSTATED, Set.of(), Set.copyOf(restores));
    }

    /// The second one may not be the other way to get what another step gives.
    private static boolean canBeOne(Step one, Step other, List<Step> steps) {
        return java.util.stream.Stream.of(one, other).allMatch(step -> step.change().isPresent() && !step.isIrreversible() && isOnlyGiver(step, steps))
               && one.transaction().isEmpty() && other.transaction().isEmpty()
               && (one.when().map(Condition::text).equals(other.when().map(Condition::text)) || other.when().isEmpty() && steps.stream().noneMatch(step -> step.change().map(Call::replaces).or(Set.of()).equals(other.change().map(Call::replaces).or(Set.of())) && step != other && !other.change().map(Call::replaces).or(Set.of()).isEmpty()));
    }

    private static Step inTransaction(Step step, Option<Condition> when, int i) {
        var call = step.change().unwrap();
        var inside = Call.call(call.name(), call.takes(), call.gives(), call.failures(), true, Inverse.OfTransaction.ofTransaction("T" + i, "undoT" + i), call.replaces(), call.restores());

        return Step.step(step.name(), Action.Calls.calls(inside), step.uses(), step.gives(), step.failures(), when, false, Option.none(), List.of(), step.checks());
    }

    /// With conditions, a step is sometimes the other way to get what the step before it gives.
    private static Step step(int i, Random random, Map<String, Call> calls, boolean conditions, List<Step> before, boolean fallback) {
        var uses = new HashSet<String>();
        double density = random.nextDouble();
        var last = Option.from(before.stream().skip(Math.max(0, i - 1)).findFirst());
        var other = fallback ? last : last.filter(step -> conditions && random.nextInt(3) == 0 && isOnlyGiver(step, before) && step.when().filter(when -> when.text().startsWith("A is ")).isPresent());

        var gives = other.filter(_ -> !fallback || random.nextInt(4) > 0).map(step -> step.gives().iterator().next()).or("F" + i);

        before.stream().flatMap(step -> step.gives().stream()).distinct().filter(fact -> !fact.equals(gives) && !(fallback && last.filter(step -> step.gives().contains(fact)).isPresent())).filter(_ -> random.nextDouble() < density).forEach(uses::add);
        boolean changes = random.nextInt(4) > 0;
        boolean irreversible = changes && random.nextInt(4) == 0;
        var replaces = changes && random.nextInt(2) == 0 ? replaceable(uses, before, other) : Option.<String>none();
        var restores = random.nextInt(3) == 0 ? Option.<String>none() : replaces;
        var inverse = irreversible ? Inverse.Absent.IMPOSSIBLE : changes ? Inverse.By.by("undo" + i) : Inverse.Absent.UNSTATED;
        var call = Call.call("do" + i, Set.copyOf(uses), Option.some(gives), List.of("Failed" + i), changes, inverse, set(replaces), Set.of());
        var when = fallback ? Option.<String>none() : other.flatMap(Step::when).map(first -> first.text().equals("A is x") ? "A is y" : "A is x")
                        .orElse(() -> conditions && random.nextInt(3) == 0 ? Option.some(CONDITIONS.get(random.nextInt(CONDITIONS.size()))) : Option.none());

        calls.put("undo" + i, Call.call("undo" + i, Set.of(gives), Option.none(), List.of("NotUndone" + i), true, Inverse.Absent.UNSTATED, Set.of(), set(restores)));
        calls.put("do" + i, call);
        return Step.step("s" + i, Action.Calls.calls(call), Set.copyOf(uses), Set.of(gives), call.failures(),
                         when.map(text -> Condition.condition(text, Set.of())), fallback, Option.none(), List.of(), List.of());
    }

    private static Step trying(Step step, String instead) {
        return Step.step(step.name(), step.action(), step.uses(), step.gives(), step.failures(), step.when(), step.fallback(), Option.some(instead), List.of(), step.checks());
    }

    private static Set<String> set(Option<String> name) {
        return name.stream().collect(java.util.stream.Collectors.toSet());
    }

    private static boolean isOnlyGiver(Step step, List<Step> before) {
        return before.stream().filter(other -> other.gives().equals(step.gives())).count() == 1;
    }

    /// Each fact is replaced once, or once in each of two ways that exclude each other. It may not have been given at all.
    private static Option<String> replaceable(Set<String> uses, List<Step> before, Option<Step> other) {
        var replaced = before.stream().filter(step -> other.filter(one -> one == step).isEmpty()).flatMap(step -> step.change().stream().flatMap(call -> call.replaces().stream())).toList();

        return Option.from(before.stream().flatMap(step -> step.gives().stream()).filter(uses::contains).filter(fact -> !replaced.contains(fact)).findFirst());
    }
}
