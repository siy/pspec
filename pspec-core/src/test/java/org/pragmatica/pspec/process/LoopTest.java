package org.pragmatica.pspec.process;

import org.junit.jupiter.api.Test;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Condition;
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
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.LongStream;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// Writes out random processes with repetitions, one step for each item, fails each step in turn, and compares what the
/// language says is undone with what `Scope` tells the reader. The first repetition collects what one of its steps
/// gives, the second one goes through that and may use it up, and any step may run another specification.
class LoopTest {
    private static final int MOST_WAYS = 32;

    /// Everything about one random process. `runner` runs `inner`, if there is one.
    private record Sample(long seed, Process process, Option<Step> runner, Option<Process> inner) {}

    /// One step for one item. `item` is 0 outside repetitions, and `loop` is then empty. `inside` marks a step of the
    /// other specification, which stands in the place of `raw`.
    private record Node(Option<Step> loop, int item, Step raw, Option<Step> inside, String shown) {
        Step step() {
            return inside.or(raw);
        }

        Step container() {
            return loop.or(raw);
        }

        String label() {
            return shown + " " + item;
        }
    }

    private record World(int items, String shared, List<String> kinds) {}

    @Test
    void undo_saysWhatHappens_inRepetitions() {
        var checked = LongStream.range(0, 4_000).parallel().mapToObj(LoopTest::sample).mapToInt(LoopTest::assertSaysWhatHappens).sum();

        assertThat(checked).isGreaterThan(150_000);
    }

    private static int assertSaysWhatHappens(Sample sample) {
        var random = new Random(sample.seed);
        var worlds = Stream.generate(() -> new World(random.nextInt(3), kind(random), List.of("", kind(random), kind(random)))).limit(3).toList();
        var top = Scope.scope(sample.process);
        int checked = 0;

        for (var raw : sample.process.order().steps()) {
            if (raw.action() instanceof Action.ForEach each) {
                var scope = top.inside(raw, each);

                for (var step : each.steps().steps()) {
                    checked += assertFails(sample, worlds, Option.some(raw), step, scope, random);
                }
            } else {
                checked += assertFails(sample, worlds, Option.none(), raw, top, random);
            }
        }
        return checked;
    }

    private static int assertFails(Sample sample, List<World> worlds, Option<Step> loop, Step step, Scope scope, Random random) {
        if (sample.runner.filter(runner -> runner == step).isEmpty()) {
            return worlds.stream().mapToInt(world -> assertInWorld(sample, world, loop, step, Option.none(), scope.undo(step), random)).sum();
        }
        var inner = sample.inner.unwrap();
        var inside = scope.inside(step, inner);

        return inner.order().steps().stream().mapToInt(one -> worlds.stream().mapToInt(world -> assertInWorld(sample, world, loop, step, Option.some(one), inside.undo(one), random)).sum()).sum();
    }

    private static int assertInWorld(Sample sample, World world, Option<Step> loop, Step step, Option<Step> inside, Undo said, Random random) {
        return loop.isEmpty()
               ? assertFor(sample, world, loop, 0, step, inside, said, random)
               : IntStream.rangeClosed(1, world.items).map(item -> assertFor(sample, world, loop, item, step, inside, said, random)).sum();
    }

    private static int assertFor(Sample sample, World world, Option<Step> loop, int item, Step step, Option<Step> inside, Undo said, Random random) {
        var all = nodes(sample, world, loop, item, step, inside);
        var failed = all.stream().filter(node -> node.raw == step && node.item == item && node.inside.equals(inside)).findFirst().orElseThrow();

        if (!runs(failed, world)) {
            return 0;
        }
        var running = all.stream().filter(node -> runs(node, world)).toList();
        var open = running.stream().filter(node -> node != failed && !isBefore(node, failed, sample) && !isBefore(failed, node, sample)).toList();
        var ways = ways(open, random).map(bits -> done(bits, open, running, failed, sample)).distinct().toList();

        ways.forEach(done -> assertThat(told(said, done, item, world)).as("seed %d in %s: %s fails after %s, told %s", sample.seed, world, failed.label(), done.stream().map(Node::label).toList(), said)
                                                                    .isEqualTo(undone(done, all, sample, world)));
        assertExact(said, ways, open.size() <= 5, all, failed, sample);
        return ways.size();
    }

    /// What is certain is always done. What is not may be missing, and may be there: looked at only where all ways were
    /// tried, and for steps without a condition. In the repetition that fails, nothing is certain of the other items.
    private static void assertExact(Undo said, List<List<Node>> ways, boolean isComplete, List<Node> all, Node failed, Sample sample) {
        if (said instanceof Undo.Reversed(var parts, _)) {
            reversals(parts).forEach(reversal -> {
                var meant = all.stream().filter(node -> node.shown.equals(reversal.name())).toList();
                boolean isBeside = failed.loop.isPresent() && meant.stream().anyMatch(node -> node.loop.equals(failed.loop) && node.inside.isEmpty());

                if (reversal.certain()) {
                    assertThat(ways).as("%s in seed %d", reversal, sample.seed).allMatch(done -> done.containsAll(meant));
                } else if (isComplete && !isBeside && !meant.isEmpty() && meant.stream().allMatch(node -> node.raw.when().isEmpty())) {
                    assertThat(ways).as("%s in seed %d", reversal, sample.seed).anyMatch(done -> !done.containsAll(meant)).anyMatch(done -> meant.stream().anyMatch(done::contains));
                }
            });
        }
    }

    private static Stream<Undo.Reversal> reversals(List<Undo.Part> parts) {
        return parts.stream().flatMap(part -> switch (part) {
            case Undo.ForEach(_, var inside) -> reversals(inside);
            case Undo.Reversal reversal -> Stream.of(reversal);
        });
    }

    // ---- every way to get there
    private static Stream<Integer> ways(List<Node> open, Random random) {
        return open.size() <= 5
               ? IntStream.range(0, 1 << open.size()).boxed()
               : IntStream.range(0, MOST_WAYS).mapToObj(_ -> random.nextInt(1 << open.size()));
    }

    /// Of the chosen steps only those are done for which nothing is missing.
    private static List<Node> done(int bits, List<Node> open, List<Node> running, Node failed, Sample sample) {
        var chosen = IntStream.range(0, open.size()).filter(i -> (bits >> i & 1) == 1).mapToObj(open::get).collect(Collectors.toSet());
        var before = running.stream().filter(node -> node != failed && isBefore(node, failed, sample)).collect(Collectors.toSet());

        return running.stream().filter(node -> before.contains(node) || chosen.contains(node) && running.stream().filter(other -> isBefore(other, node, sample)).allMatch(other -> before.contains(other) || chosen.contains(other))).toList();
    }

    private static boolean isBefore(Node one, Node other, Sample sample) {
        if (one.container() != other.container()) {
            return sample.process.order().isBefore(one.container(), other.container());
        }
        if (one.item != other.item || one.loop.isEmpty() && one.inside.isEmpty()) {
            return false;
        }
        if (one.raw == other.raw) {
            return one.inside.isPresent() && sample.inner.unwrap().order().isBefore(one.inside.unwrap(), other.inside.unwrap());
        }
        return each(one.loop.unwrap()).steps().isBefore(one.raw, other.raw);
    }

    private static boolean runs(Node node, World world) {
        return node.raw.when().filter(when -> !holds(when.text(), node.item, world)).isEmpty();
    }

    private static boolean holds(String condition, int item, World world) {
        return condition.equals("Shared is " + world.shared) || item > 0 && condition.matches("(A|B)Item is " + world.kinds.get(item));
    }

    // ---- what the language says
    private static List<String> undone(List<Node> done, List<Node> all, Sample sample, World world) {
        var inPlace = new TreeSet<Integer>();
        var result = new ArrayList<String>();

        if (done.stream().anyMatch(node -> node.step().isIrreversible())) {
            return List.of();
        }
        done.stream().filter(node -> node.step().change().isPresent()).forEach(node -> {
            givers(node.step().change().map(Call::replaces).or(Set.of()), node, done, sample, world).forEach(giver -> inPlace.remove(all.indexOf(giver)));
            inPlace.add(all.indexOf(node));
        });
        while (!inPlace.isEmpty()) {
            var last = all.get(inPlace.pollLast());

            result.add(last.label());
            givers(restored(last, sample), last, done, sample, world).forEach(giver -> inPlace.add(all.indexOf(giver)));
        }
        return result;
    }

    private static Set<String> restored(Node node, Sample sample) {
        var calls = node.inside.isPresent() ? sample.inner.unwrap().calls() : sample.process.calls();
        var inverse = node.step().change().flatMap(call -> call.inverse() instanceof org.pragmatica.pspec.model.Inverse.By(String name) ? Option.some(name) : Option.none());

        return inverse.flatMap(name -> Option.option(calls.get(name))).map(Call::restores).or(Set.of());
    }

    private static Stream<Node> givers(Set<String> facts, Node user, List<Node> done, Sample sample, World world) {
        var wanted = facts.stream().flatMap(fact -> meant(fact, user, sample, world)).collect(Collectors.toSet());

        return done.stream().filter(node -> node.step().change().isPresent() && given(node, sample).anyMatch(wanted::contains));
    }

    /// The facts that a name means at this place: one for each item where it means a list.
    private static Stream<String> meant(String fact, Node user, Sample sample, World world) {
        if (user.inside.isPresent() && !user.raw.call().unwrap().takes().contains(fact)) {
            return Stream.of("inside " + fact + user.item);
        }
        if (user.loop.isEmpty()) {
            return fact.equals("Bs") ? IntStream.rangeClosed(1, world.items).mapToObj(i -> "Bs " + i) : Stream.of(fact);
        }
        return fact.equals("BItem") ? Stream.of("Bs " + user.item) : Stream.of(fact + " " + user.item);
    }

    private static Stream<String> given(Node node, Sample sample) {
        if (node.inside.isPresent()) {
            return node.step().gives().stream().map(fact -> "inside " + fact + node.item);
        }
        return node.step().gives().stream().flatMap(fact -> node.loop.isEmpty() ? Stream.of(fact)
                                                            : fact.equals(each(node.loop.unwrap()).element()) ? Stream.of(fact + " " + node.item, "Bs " + node.item)
                                                            : Stream.of(fact + " " + node.item));
    }

    // ---- what a reader takes from the text
    private static List<String> told(Undo undo, List<Node> done, int failedItem, World world) {
        return switch (undo) {
            case Undo.Fixed _ -> List.of();
            case Undo.Reversed(var parts, var unlessDone) -> done.stream().map(Node::shown).anyMatch(unlessDone::contains)
                                                            ? List.of()
                                                            : told(parts, 0, done, failedItem, world).toList();
        };
    }

    private static Stream<String> told(List<Undo.Part> parts, int item, List<Node> done, int failedItem, World world) {
        return parts.stream().flatMap(part -> switch (part) {
            case Undo.ForEach(_, var inside) -> IntStream.iterate(world.items, i -> i > 0, i -> i - 1).boxed().flatMap(i -> told(inside, i, done, failedItem, world));
            case Undo.Reversal reversal -> told(reversal, item, done, failedItem);
        });
    }

    private static Stream<String> told(Undo.Reversal reversal, int item, List<Node> done, int failedItem) {
        if (reversal.name().contains(" of this ") && item != failedItem) {
            return Stream.empty();
        }
        var isDone = isDone(reversal.name(), item, done);

        return reversal.unlessDone().stream().anyMatch(name -> (!name.contains(" of this ") || item == failedItem) && isDone(name, item, done)) ? Stream.empty()
               : isDone ? Stream.of(reversal.name() + " " + item)
               : reversal.certain() ? Stream.of("not done: " + reversal.name() + " " + item)
               : Stream.empty();
    }

    /// Seen from an item, a name means the step for that item; outside, a step that stands outside too.
    private static boolean isDone(String name, int item, List<Node> done) {
        return done.stream().anyMatch(node -> node.shown.equals(name) && (node.item == item || node.item == 0));
    }

    // ---- writing it out
    private static List<Node> nodes(Sample sample, World world, Option<Step> loop, int item, Step failed, Option<Step> inside) {
        var taken = sample.process.order().steps().stream().filter(step -> step != failed || inside.isEmpty()).map(Step::name).collect(Collectors.toCollection(HashSet::new));
        var loopTaken = sample.process.order().steps().stream().map(Step::name).collect(Collectors.toCollection(HashSet::new));
        var shown = new HashMap<Step, String>();

        for (var step : sample.process.order().steps()) {
            if (step.action() instanceof Action.ForEach each) {
                each.steps().steps().forEach(one -> shown.put(one, loopTaken.contains(one.name()) ? one.name() + " of each " + each.item() : one.name()));
                each.steps().steps().forEach(one -> loopTaken.add(shown.get(one)));
                each.steps().steps().forEach(one -> taken.add(shown.get(one)));
            } else {
                shown.put(step, step.name());
            }
        }
        var result = new ArrayList<Node>();

        for (var step : sample.process.order().steps()) {
            if (step.action() instanceof Action.ForEach each) {
                IntStream.rangeClosed(1, world.items).forEach(i -> each.steps().steps().forEach(one -> {
                    if (one == failed && i == item && inside.isPresent()) {
                        sample.inner.unwrap().order().steps().forEach(deep -> result.add(new Node(Option.some(step), i, one, Option.some(deep), deep.name() + " of this " + each.item())));
                    } else {
                        result.add(new Node(Option.some(step), i, one, Option.none(), shown.get(one)));
                    }
                }));
            } else if (step == failed && inside.isPresent()) {
                sample.inner.unwrap().order().steps().forEach(deep -> result.add(new Node(Option.none(), 0, step, Option.some(deep), taken.contains(deep.name()) ? deep.name() + " of " + step.name() : deep.name())));
            } else {
                result.add(new Node(Option.none(), 0, step, Option.none(), shown.get(step)));
            }
        }
        return result;
    }

    private static Action.ForEach each(Step loop) {
        return (Action.ForEach) loop.action();
    }

    private static String kind(Random random) {
        return random.nextBoolean() ? "x" : "y";
    }

    // ---- making one
    private static Sample sample(long seed) {
        var random = new Random(seed);
        var calls = new HashMap<String, Call>();
        var around = RandomProcess.randomProcess(seed, 1 + random.nextInt(4), false);
        var first = steps(seed + 1_000_000, "A", 1 + random.nextInt(3), random, calls);
        var element = first.getLast().gives().iterator().next();
        var second = steps(seed + 2_000_000, "B", 1 + random.nextInt(2), random, calls);

        if (random.nextBoolean()) {
            second = usingUp("BItem", second, calls, random);
        }
        calls.putAll(around.calls());
        var steps = new ArrayList<Step>();
        var given = around.order().steps().stream().filter(_ -> random.nextInt(3) == 0).flatMap(step -> step.gives().stream()).collect(Collectors.toSet());

        steps.add(loop("AItem", "As", element, first, given, Set.of("Bs")));
        if (random.nextBoolean()) {
            steps.add(loop("BItem", "Bs", "none", second, Set.of("Bs"), Set.of("Cs")));
        }
        boolean isUsedUp = second.stream().anyMatch(step -> step.change().map(Call::replaces).or(Set.of()).contains("BItem")) && steps.size() > 1;

        steps.addAll(around.order().steps().stream().map(step -> given.isEmpty() && random.nextInt(3) == 0 ? alsoUsing("Bs", step) : step).toList());
        if (!isUsedUp && given.isEmpty() && random.nextInt(2) == 0) {
            var last = RandomProcess.randomProcess(seed + 3_000_000, 1, false);
            var named = Level.level(name -> "z", fact -> "Z" + fact, fact -> fact, call -> "Z" + call);

            last.calls().values().forEach(call -> calls.put("Z" + call.name(), named.renamed(call)));
            steps.addAll(usingUp("Bs", List.of(named.renamed(last.order().steps().getFirst(), Option.none())), calls, random));
        }
        return random.nextInt(3) == 0 ? withInner(seed, steps, calls, random) : finished(seed, steps, calls, Option.none(), Option.none());
    }

    private static List<Step> steps(long seed, String key, int size, Random random, Map<String, Call> calls) {
        var process = RandomProcess.randomProcess(seed, size, false);
        var named = Level.level(name -> name, fact -> key + fact, fact -> key + fact, call -> key + call);

        process.calls().values().forEach(call -> calls.put(key + call.name(), named.renamed(call)));
        var steps = process.order().steps();
        var needed = steps.stream().flatMap(step -> step.change().stream()).flatMap(call -> call.replaces().stream()).collect(Collectors.toCollection(HashSet::new));

        needed.addAll(steps.getLast().gives());
        return steps.stream().map(step -> named.renamed(step, step.gives().stream().anyMatch(needed::contains) ? Option.none() : condition(key, random))).toList();
    }

    /// Not for a step whose fact is used up later or collected: a process may not use up what it may not have.
    private static Option<Condition> condition(String key, Random random) {
        return random.nextInt(4) > 0 ? Option.none()
               : random.nextBoolean() ? Option.some(Condition.condition("Shared is " + kind(random), Set.of("Shared")))
               : Option.some(Condition.condition(key + "Item is " + kind(random), Set.of(key + "Item")));
    }

    private static Step loop(String item, String list, String element, List<Step> steps, Set<String> uses, Set<String> gives) {
        return Step.step("for each " + item, Action.ForEach.forEach(item, list, element, Order.order(steps).unwrap()), uses, gives, List.of(), Option.none(), false, Option.none(), List.of());
    }

    private static Step alsoUsing(String fact, Step step) {
        return Step.step(step.name(), step.action(), Level.both(step.uses(), Set.of(fact)), step.gives(), step.failures(), step.when(), step.fallback(), step.instead(), step.checks());
    }

    private static List<Step> usingUp(String fact, List<Step> steps, Map<String, Call> calls, Random random) {
        var user = steps.stream().filter(step -> step.change().filter(call -> call.replaces().isEmpty()).isPresent()).findFirst();

        if (user.isEmpty()) {
            return steps;
        }
        var call = user.get().change().unwrap();
        var using = Call.call(call.name(), Level.both(call.takes(), Set.of(fact)), call.gives(), call.failures(), true, call.inverse(), Set.of(fact), Set.of());

        calls.put(call.name(), using);
        if (call.inverse() instanceof org.pragmatica.pspec.model.Inverse.By(String undo)) {
            var back = calls.get(undo);

            calls.put(undo, Call.call(undo, back.takes(), back.gives(), back.failures(), true, back.inverse(), Set.of(), random.nextBoolean() ? Set.of(fact) : Set.of()));
        }
        return steps.stream().map(step -> step == user.get() ? with(alsoUsing(fact, step), Action.Calls.calls(using)) : step).toList();
    }

    private static Step with(Step step, Action action) {
        return Step.step(step.name(), action, step.uses(), step.gives(), step.failures(), step.when(), step.fallback(), step.instead(), step.checks());
    }

    /// Any step may run another specification. It then says from outside what the call said.
    private static Sample withInner(long seed, List<Step> steps, Map<String, Call> calls, Random random) {
        var inner = RandomProcess.randomProcess(seed + 4_000_000, 1 + random.nextInt(3), false);
        var process = Process.process(Request.request(List.of(), List.of(), Option.none()), inner.order(), inner.calls(), Set.of(), Option.none());
        var candidates = steps.stream().flatMap(step -> step.action() instanceof Action.ForEach each ? each.steps().steps().stream() : Stream.of(step)).filter(step -> step.change().map(call -> !call.replaces().isEmpty()).or(false) || random.nextBoolean()).toList();

        if (candidates.isEmpty()) {
            return finished(seed, steps, calls, Option.none(), Option.none());
        }
        var chosen = candidates.get(random.nextInt(candidates.size()));
        var call = chosen.call().unwrap();
        var own = inner.order().steps().stream().flatMap(step -> step.gives().stream()).collect(Collectors.toSet());
        var takes = call.takes().stream().filter(fact -> !own.contains(fact)).collect(Collectors.toSet());
        var runner = with(chosen, Action.Runs.runs(Call.call(call.name(), takes, Option.none(), call.failures(), call.changes(), call.inverse(), call.replaces(), call.restores()), process));
        var all = steps.stream().map(step -> step == chosen ? runner
                                             : step.action() instanceof Action.ForEach each && each.steps().steps().contains(chosen)
                                               ? loop(each.item(), each.list(), each.element(), each.steps().steps().stream().map(one -> one == chosen ? runner : one).toList(), step.uses(), step.gives())
                                             : step).toList();

        return finished(seed, all, calls, Option.some(runner), Option.some(process));
    }

    private static Sample finished(long seed, List<Step> steps, Map<String, Call> calls, Option<Step> runner, Option<Process> inner) {
        return new Sample(seed, Process.process(Request.request(List.of(), List.of(), Option.none()), Order.order(steps).unwrap(), Map.copyOf(calls), Set.of(), Option.none()), runner, inner);
    }
}
