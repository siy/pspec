package org.pragmatica.pspec.process;

import org.junit.jupiter.api.Test;
import org.pragmatica.pspec.model.Step;

import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.LongStream;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// The picture loses nothing: the order read back from a flow is exactly the order it was made from.
class FlowTest {
    private record Pair(String earlier, String later) {}

    @Test
    void flow_keepsExactlyTheOrder_forRandomProcesses() {
        LongStream.range(0, 20_000).forEach(FlowTest::assertKeepsOrder);
    }

    @Test
    void flow_hasEveryShape_amongRandomProcesses() {
        var shapes = LongStream.range(0, 20_000).mapToObj(FlowTest::flow).flatMap(FlowTest::shapes).collect(Collectors.toSet());

        assertThat(shapes).containsExactlyInAnyOrder("Single", "Sequence", "Parallel", "OneOf", "Loose");
    }

    private static void assertKeepsOrder(long seed) {
        var order = process(seed).order();
        var expected = new HashSet<Pair>();

        order.steps().forEach(later -> order.steps().stream().filter(earlier -> order.isBefore(earlier, later)).forEach(earlier -> expected.add(new Pair(earlier.name(), later.name()))));
        assertThat(pairs(flow(seed))).as("seed %d", seed).isEqualTo(expected);
    }

    private static RandomProcess process(long seed) {
        return RandomProcess.randomProcess(seed, 1 + (int) (seed % 7), seed % 2 == 0);
    }

    private static Flow flow(long seed) {
        return Flow.flow(process(seed).order(), Set.of());
    }

    private static Stream<String> shapes(Flow flow) {
        return Stream.concat(Stream.of(flow.getClass().getSimpleName()), parts(flow).stream().flatMap(FlowTest::shapes));
    }

    private static List<Flow> parts(Flow flow) {
        return switch (flow) {
            case Flow.Single _, Flow.Loose _ -> List.of();
            case Flow.Sequence(List<Flow> parts) -> parts;
            case Flow.Parallel(List<Flow> branches, _) -> branches;
            case Flow.OneOf(List<Flow> branches) -> branches;
        };
    }

    private static Set<Pair> pairs(Flow flow) {
        var pairs = new HashSet<Pair>();

        parts(flow).forEach(part -> pairs.addAll(pairs(part)));
        if (flow instanceof Flow.Sequence(List<Flow> parts)) {
            IntStream.range(0, parts.size()).forEach(j -> IntStream.range(0, j).forEach(i -> steps(parts.get(i)).forEach(a -> steps(parts.get(j)).forEach(b -> pairs.add(new Pair(a.name(), b.name()))))));
        }
        if (flow instanceof Flow.Loose(List<Flow.Waiting> steps, _)) {
            steps.forEach(waiting -> addWaiting(waiting, pairs));
        }
        return pairs;
    }

    /// The steps are drawn in position, so what an earlier one waits for is known by now.
    private static void addWaiting(Flow.Waiting waiting, Set<Pair> pairs) {
        var later = waiting.step().name();

        waiting.waitsFor().forEach(near -> {
            pairs.stream().filter(pair -> pair.later().equals(near.name())).toList().forEach(pair -> pairs.add(new Pair(pair.earlier(), later)));
            pairs.add(new Pair(near.name(), later));
        });
    }

    private static List<Step> steps(Flow flow) {
        return switch (flow) {
            case Flow.Single(Step step) -> List.of(step);
            case Flow.Loose(List<Flow.Waiting> steps, _) -> steps.stream().map(Flow.Waiting::step).toList();
            default -> parts(flow).stream().flatMap(part -> steps(part).stream()).toList();
        };
    }
}
