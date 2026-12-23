package org.pragmatica.pspec.process;

import org.junit.jupiter.api.Test;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Step;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeSet;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.LongStream;

import static org.assertj.core.api.Assertions.assertThat;

/// Runs random processes in every way the facts and conditions allow, fails each step, and compares what the
/// language says is undone with what `Undo` tells the reader.
class UndoTest {
    /// The values of the two facts the conditions of `RandomProcess` look at.
    private static final List<Set<String>> WORLDS = List.of(Set.of("A is x", "B is x"), Set.of("A is y", "B is x"), Set.of("A is x"), Set.of("A is y"));

    @Test
    void undo_saysWhatHappens_withoutConditions() {
        LongStream.range(0, 20_000).forEach(seed -> assertSaysWhatHappens(seed, false));
    }

    @Test
    void undo_saysWhatHappens_withConditions() {
        LongStream.range(0, 20_000).forEach(seed -> assertSaysWhatHappens(seed, true));
    }

    private static void assertSaysWhatHappens(long seed, boolean conditions) {
        var process = RandomProcess.randomProcess(seed, 2 + (int) (seed % 5), conditions);

        process.order().steps().forEach(failed -> WORLDS.stream().filter(world -> runs(failed, world)).forEach(world -> assertInWorld(seed, process, failed, world)));
    }

    private static void assertInWorld(long seed, RandomProcess process, Step failed, Set<String> world) {
        var order = process.order();
        var running = order.steps().stream().filter(step -> runs(step, world)).toList();
        var said = Undo.undo(failed, order, process.calls(), Map.of());

        IntStream.range(0, 1 << running.size())
                 .mapToObj(bits -> IntStream.range(0, running.size()).filter(i -> (bits >> i & 1) == 1).mapToObj(running::get).toList())
                 .filter(done -> isPossible(done, running, failed, order))
                 .peek(done -> assertWhenUndoingFails(seed, process, failed, said, done))
                 .forEach(done -> assertThat(told(said, done)).as("seed %d, %s fails after %s, told %s", seed, failed.name(), names(done), said)
                                                             .isEqualTo(undone(done, process)));
    }

    /// Undoing goes on when it fails for one step, and a person is told of that one. What it would have given back is not
    /// undone. Nothing that was not there can have been used up.
    private static void assertWhenUndoingFails(long seed, RandomProcess process, Step failed, Undo said, List<Step> done) {
        if (!done.stream().allMatch(step -> step.change().map(Call::replaces).or(Set.of()).stream().allMatch(fact -> giver(fact, done, process) >= 0))) {
            return;
        }
        done.stream().filter(step -> step.change().isPresent()).map(Step::name).map(Set::of)
            .forEach(fails -> assertThat(told(said, done, fails)).as("seed %d, %s fails after %s, undoing %s fails, told %s", seed, failed.name(), names(done), fails, said)
                                                                .isEqualTo(undone(done, process, fails)));
    }

    private static boolean runs(Step step, Set<String> world) {
        return step.when().filter(when -> !world.contains(when.text())).isEmpty();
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

    private static List<String> undone(List<Step> done, RandomProcess process, Set<String> fails) {
        var inPlace = new TreeSet<Integer>();
        var result = new ArrayList<String>();

        if (done.stream().anyMatch(Step::isIrreversible)) {
            return List.of();
        }
        done.stream().filter(step -> step.change().isPresent()).forEach(step -> {
            step.change().map(Call::replaces).or(Set.of()).forEach(fact -> inPlace.remove(giver(fact, done, process)));
            inPlace.add(process.order().position(step));
        });
        while (!inPlace.isEmpty()) {
            var step = process.order().steps().get(inPlace.pollLast());

            result.add(step.name());
            if (fails.contains(step.name())) {
                continue;
            }
            Option.option(process.calls().get("undo" + step.name().substring(1))).map(Call::restores).or(Set.of()).forEach(fact -> done.stream().filter(other -> other.gives().contains(fact) && other.change().isPresent()).forEach(other -> inPlace.add(process.order().position(other))));
        }
        return result;
    }

    /// Of steps that exclude each other, the one that ran.
    private static int giver(String fact, List<Step> done, RandomProcess process) {
        return done.stream().filter(step -> step.gives().contains(fact)).map(process.order()::position).findFirst().orElse(-1);
    }

    /// What a reader who knows which steps are done takes from the text.
    private static List<String> told(Undo undo, List<Step> done) {
        return told(undo, done, Set.of());
    }

    private static List<String> told(Undo undo, List<Step> done, Set<String> fails) {
        return switch (undo) {
            case Undo.Fixed _ -> List.of();
            case Undo.Reversed(var parts, var unlessDone) -> names(done).stream().anyMatch(unlessDone::contains)
                                                                ? List.of()
                                                                : parts.stream().map(Undo.Reversal.class::cast).filter(reversal -> reversal.certain() || names(done).contains(reversal.name())).filter(reversal -> reversal.unlessDone().stream().noneMatch(names(done)::containsAll)).filter(reversal -> reversal.unlessNotUndone().stream().noneMatch(way -> names(done).containsAll(way) && fails.contains(way.getLast()))).map(Undo.Reversal::name).toList();
        };
    }

    private static Set<String> names(List<Step> steps) {
        return steps.stream().map(Step::name).collect(Collectors.toSet());
    }
}
