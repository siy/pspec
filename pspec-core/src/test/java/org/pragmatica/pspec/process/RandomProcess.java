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
        var random = new Random(seed);
        var calls = new HashMap<String, Call>();
        var steps = new ArrayList<Step>();

        IntStream.range(0, size).forEach(i -> steps.add(step(i, random, calls, conditions, List.copyOf(steps))));

        return new RandomProcess(Order.order(steps).fold(() -> { throw new AssertionError("a random process has no cycle"); }, order -> order), Map.copyOf(calls));
    }

    private static Step step(int i, Random random, Map<String, Call> calls, boolean conditions, List<Step> before) {
        var uses = new HashSet<String>();
        double density = random.nextDouble();

        IntStream.range(0, i).filter(_ -> random.nextDouble() < density).forEach(j -> uses.add("F" + j));
        boolean changes = random.nextInt(4) > 0;
        boolean irreversible = changes && random.nextInt(4) == 0;
        var replaces = changes && random.nextInt(2) == 0 ? replaceable(uses, before) : Option.<String>none();
        var restores = random.nextInt(3) == 0 ? Option.<String>none() : replaces;
        var inverse = irreversible ? Inverse.Absent.IMPOSSIBLE : changes ? Inverse.By.by("undo" + i) : Inverse.Absent.UNSTATED;
        var call = Call.call("do" + i, Set.copyOf(uses), Option.some("F" + i), List.of("Failed" + i), changes, inverse, set(replaces), Set.of());
        var when = conditions && random.nextInt(3) == 0 ? Option.some(CONDITIONS.get(random.nextInt(CONDITIONS.size()))) : Option.<String>none();

        calls.put("undo" + i, Call.call("undo" + i, Set.of("F" + i), Option.none(), List.of(), true, Inverse.Absent.UNSTATED, Set.of(), set(restores)));
        calls.put("do" + i, call);
        return Step.step("s" + i, Action.Calls.calls(call), Set.copyOf(uses), Set.of("F" + i), call.failures(),
                         when.map(text -> Condition.condition(text, Set.of())), false, Option.none(), List.of());
    }

    private static Set<String> set(Option<String> name) {
        return name.stream().collect(java.util.stream.Collectors.toSet());
    }

    /// A fact is replaced once, and only one that is certainly there: a specification that replaces a fact its process
    /// may not have is wrong in itself.
    private static Option<String> replaceable(Set<String> uses, List<Step> before) {
        var replaced = before.stream().flatMap(step -> step.change().stream().flatMap(call -> call.replaces().stream())).toList();

        return Option.from(before.stream().filter(step -> step.when().isEmpty()).flatMap(step -> step.gives().stream()).filter(uses::contains).filter(fact -> !replaced.contains(fact)).findFirst());
    }
}
