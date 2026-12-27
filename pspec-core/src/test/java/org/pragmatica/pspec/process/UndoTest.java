package org.pragmatica.pspec.process;

import org.junit.jupiter.api.Test;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.LongStream;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// Runs random processes in every way the facts and conditions allow, fails each step, and compares what the
/// language says is undone with what `Undo` tells the reader.
class UndoTest {
    /// The values of the two facts the conditions of `RandomProcess` look at.
    private static final List<Set<String>> WORLDS = List.of(Set.of("A is x", "B is x"), Set.of("A is y", "B is x"), Set.of("A is x"), Set.of("A is y"));

    @Test
    void undo_saysWhatHappens_withoutConditions() {
        LongStream.range(0, 20_000).parallel().forEach(seed -> assertSaysWhatHappens(seed, false));
    }

    @Test
    void undo_saysWhatHappens_withConditions() {
        LongStream.range(0, 20_000).parallel().forEach(seed -> assertSaysWhatHappens(seed, true));
    }

    @Test
    void undo_saysWhatHappens_withFallbacks() {
        LongStream.range(0, 20_000).parallel().forEach(seed -> assertSaysWhatHappens(seed, RandomProcess.randomProcess(seed, 2 + (int) (seed % 5), true, true)));
    }

    @Test
    void undo_saysWhatHappens_withTransactions() {
        LongStream.range(0, 20_000).parallel().forEach(seed -> assertSaysWhatHappens(seed, RandomProcess.withTransactions(seed, 2 + (int) (seed % 5))));
    }

    @Test
    void randomProcesses_haveTransactions_thatOthersUseAndThatUseThingsUp() {
        var all = LongStream.range(0, 2_000).mapToObj(seed -> RandomProcess.withTransactions(seed, 2 + (int) (seed % 5)).order()).toList();
        var used = all.stream().filter(order -> pairs(order).anyMatch(pair -> order.steps().stream().anyMatch(step -> step.transaction().isEmpty() && order.isBefore(pair.getFirst(), step)))).count();
        var usingUp = all.stream().filter(order -> pairs(order).anyMatch(pair -> pair.stream().anyMatch(step -> !step.change().map(Call::replaces).or(Set.of()).isEmpty()))).count();
        var apart = all.stream().filter(order -> pairs(order).anyMatch(pair -> order.position(pair.getLast()) - order.position(pair.getFirst()) > 1)).count();

        assertThat(List.of(used, usingUp, apart)).allMatch(count -> count > 50);
    }

    private static Stream<List<Step>> pairs(Order order) {
        return order.steps().stream().filter(step -> step.transaction().isPresent())
                    .collect(Collectors.groupingBy(step -> step.transaction().unwrap()))
                    .values().stream();
    }

    private static void assertSaysWhatHappens(long seed, boolean conditions) {
        assertSaysWhatHappens(seed, RandomProcess.randomProcess(seed, 2 + (int) (seed % 5), conditions));
    }

    /// Only a step without a fallback fails the process.
    private static void assertSaysWhatHappens(long seed, RandomProcess process) {
        var steps = process.order().steps();
        var tried = steps.stream().filter(step -> step.instead().isPresent()).toList();

        steps.stream().filter(step -> step.instead().isEmpty())
             .forEach(failed -> WORLDS.forEach(world -> subsets(tried).filter(over -> runs(failed, world, over, steps))
                                                                      .forEach(over -> assertInWorld(seed, process, failed, world, over))));
    }

    private static Stream<List<Step>> subsets(List<Step> steps) {
        return IntStream.range(0, 1 << steps.size())
                        .mapToObj(bits -> IntStream.range(0, steps.size()).filter(i -> (bits >> i & 1) == 1).mapToObj(steps::get).toList());
    }

    /// `over` has the steps that fail and hand over to their fallback.
    private static void assertInWorld(long seed, RandomProcess process, Step failed, Set<String> world, List<Step> over) {
        var order = process.order();
        var running = order.steps().stream().filter(step -> runs(step, world, over, order.steps())).toList();

        if (!running.containsAll(over)) {
            return;
        }
        var said = Undo.undo(failed, order, process.calls(), Map.of());

        subsets(running).filter(ended -> isPossible(ended, running, failed, order))
                 .map(ended -> ended.stream().filter(step -> !over.contains(step)).toList())
                 .forEach(ended -> assertUndone(seed, process, failed, said, ended));
    }

    /// The reader sees every step that ended, also one of a transaction that is not finished, which counts for nothing.
    private static void assertUndone(long seed, RandomProcess process, Step failed, Undo said, List<Step> ended) {
        var done = withoutHalves(ended, process.order());
        var seen = Stream.concat(ended.stream().map(Step::name), done.stream().map(UndoTest::shown)).collect(Collectors.toSet());

        assertThat(told(said, seen, Set.of())).as("seed %d, %s fails after %s, told %s", seed, failed.name(), seen, said).isEqualTo(undone(done, process));
        assertWhenUndoingFails(seed, process, failed, said, done, seen);
    }

    /// Undoing goes on when it fails for one step, and a person is told of that one. What it would have given back is not
    /// undone. Nothing that was not there can have been used up.
    private static void assertWhenUndoingFails(long seed, RandomProcess process, Step failed, Undo said, List<Step> done, Set<String> seen) {
        if (!done.stream().allMatch(step -> step.change().map(Call::replaces).or(Set.of()).stream().allMatch(fact -> giver(fact, done, process) >= 0))) {
            return;
        }
        done.stream().filter(step -> step.change().isPresent()).map(UndoTest::shown).distinct().map(Set::of)
            .forEach(fails -> assertThat(told(said, seen, fails)).as("seed %d, %s fails after %s, undoing %s fails, told %s", seed, failed.name(), seen, fails, said)
                                                                .isEqualTo(undone(done, process, fails)));
    }

    /// The language: the calls of a transaction happen together or not at all.
    private static List<Step> withoutHalves(List<Step> ended, Order order) {
        return ended.stream().filter(step -> step.transaction().isEmpty() || order.steps().stream().filter(other -> other.transaction().equals(step.transaction())).allMatch(ended::contains)).toList();
    }

    /// A fallback runs when a step that runs fails and tries it.
    private static boolean runs(Step step, Set<String> world, List<Step> over, List<Step> steps) {
        return step.fallback()
               ? over.stream().anyMatch(tried -> tried.instead().filter(step.name()::equals).isPresent() && runs(tried, world, over, steps))
               : step.when().filter(when -> !world.contains(when.text())).isEmpty();
    }

    /// Everything the failed step and every finished step waited for is finished; nothing after the failed step is.
    private static boolean isPossible(List<Step> done, List<Step> running, Step failed, Order order) {
        return !done.contains(failed)
               && done.stream().noneMatch(step -> order.isBefore(failed, step))
               && running.stream().filter(step -> !done.contains(step)).noneMatch(step -> order.isBefore(step, failed) || done.stream().anyMatch(later -> order.isBefore(step, later)));
    }

    /// The language: changes in place are undone, latest position first; nothing is once one cannot be undone.
    private static List<String> undone(List<Step> done, RandomProcess process) {
        return undone(done, process, Set.of());
    }

    /// A change is in place when nothing that it gave is gone. Undoing goes from the last position to the first; a change that
    /// another one used up stands before that one, so it is looked at when the other is undone.
    private static List<String> undone(List<Step> done, RandomProcess process, Set<String> fails) {
        var result = new ArrayList<String>();

        if (done.stream().anyMatch(Step::isIrreversible)) {
            return List.of();
        }
        var gone = done.stream().flatMap(step -> step.change().stream().flatMap(call -> call.replaces().stream())).collect(Collectors.toSet());

        process.order().steps().reversed().stream().filter(done::contains).filter(step -> step.change().isPresent()).filter(step -> last(step, process) == process.order().position(step)).forEach(step -> {
            var whole = done.stream().filter(other -> other == step || other.isTogetherWith(step)).toList();
            var within = whole.stream().flatMap(other -> other.change().stream().flatMap(call -> call.replaces().stream())).collect(Collectors.toSet());

            if (whole.stream().flatMap(other -> other.gives().stream()).anyMatch(fact -> gone.contains(fact) && !within.contains(fact))) {
                return;
            }
            result.add(shown(step));
            if (!fails.contains(shown(step))) {
                gone.removeAll(process.calls().get("undo" + (step.transaction().isPresent() ? shown(step) : step.name().substring(1))).restores());
            }
        });
        return result;
    }

    /// Of steps that exclude each other, the one that ran.
    private static int giver(String fact, List<Step> done, RandomProcess process) {
        return done.stream().filter(step -> step.gives().contains(fact)).map(step -> last(step, process)).findFirst().orElse(-1);
    }

    /// A transaction is undone as one, at the position of its last call.
    private static int last(Step step, RandomProcess process) {
        return process.order().steps().stream().filter(other -> other == step || step.transaction().isPresent() && other.transaction().equals(step.transaction())).mapToInt(process.order()::position).max().orElseThrow();
    }

    private static String shown(Step step) {
        return step.transaction().or(step.name());
    }

    /// What a reader who knows which steps are done takes from the text.
    private static List<String> told(Undo undo, Set<String> done, Set<String> fails) {
        return switch (undo) {
            case Undo.Fixed _ -> List.of();
            case Undo.Reversed(var parts, var unlessDone) -> done.stream().anyMatch(unlessDone::contains)
                                                                ? List.of()
                                                                : parts.stream().map(Undo.Reversal.class::cast).filter(reversal -> reversal.certain() || done.contains(reversal.name())).filter(reversal -> reversal.unlessDone().stream().noneMatch(done::containsAll)).filter(reversal -> reversal.unlessNotUndone().stream().noneMatch(way -> done.containsAll(way) && fails.contains(way.getLast()))).map(Undo.Reversal::name).toList();
        };
    }

    /// `p` uses up Q and `q` uses up P, but never both: each gets it from another step.
    @Test
    void undo_ends_whenStepsThatExcludeEachOtherUseUpWhatTheOtherGives() {
        var steps = List.of(step("giveP", "P", Set.of(), "A is y"), step("giveQ", "Q", Set.of(), "A is x"), step("p", "P", Set.of("Q"), "A is x"), step("q", "Q", Set.of("P"), "A is y"),
                            Step.step("last", Action.Calls.calls(Call.call("last", Set.of(), Option.none(), List.of("Failed"), false, Inverse.Absent.UNSTATED, Set.of(), Set.of())), Set.of(), Set.of(), List.of("Failed"), Option.none(), false, Option.none(), List.of(), List.of()));
        var calls = steps.stream().flatMap(step -> step.call().stream()).collect(Collectors.toMap(call -> "undo-" + call.name(), call -> Call.call("undo-" + call.name(), Set.of(), Option.none(), List.of(), true, Inverse.Absent.UNSTATED, Set.of(), call.replaces())));
        var order = Order.order(steps).fold(() -> { throw new AssertionError("no cycle"); }, one -> one);

        assertThat(Undo.undo(steps.getLast(), order, calls, Map.of())).isInstanceOfSatisfying(Undo.Reversed.class, undo ->
            assertThat(undo.parts().stream().map(Undo.Reversal.class::cast).map(Undo.Reversal::name)).containsExactlyInAnyOrder("p", "q", "giveP", "giveQ"));
    }

    private static Step step(String name, String gives, Set<String> replaces, String when) {
        var call = Call.call(name, replaces, Option.some(gives), List.of(), true, Inverse.By.by("undo-" + name), replaces, Set.of());

        return Step.step(name, Action.Calls.calls(call), replaces, Set.of(gives), List.of(), Option.some(Condition.condition(when, Set.of("A"))), false, Option.none(), List.of(), List.of());
    }
}
