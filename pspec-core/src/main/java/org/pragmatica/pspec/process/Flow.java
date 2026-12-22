package org.pragmatica.pspec.process;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.IntStream;

import org.pragmatica.pspec.model.Step;


/// The order of the steps as a shape. `gives` names the facts of parallel work that something after it uses.
public sealed interface Flow {
    record Single(Step step) implements Flow {
        public static Single single(Step step) {
            return new Single(step);
        }
    }

    record Sequence(List<Flow> parts) implements Flow {
        public static Sequence sequence(List<Flow> parts) {
            return new Sequence(parts);
        }
    }

    record Parallel(List<Flow> branches, List<String> gives) implements Flow {
        public static Parallel parallel(List<Flow> branches, List<String> gives) {
            return new Parallel(branches, gives);
        }
    }

    record OneOf(List<Flow> branches) implements Flow {
        public static OneOf oneOf(List<Flow> branches) {
            return new OneOf(branches);
        }
    }

    /// An order that does not nest: each step names the steps it waits for.
    record Loose(List<Waiting> steps, List<String> gives) implements Flow {
        public static Loose loose(List<Waiting> steps, List<String> gives) {
            return new Loose(steps, gives);
        }
    }

    record Waiting(Step step, List<Step> waitsFor, boolean last) {
        public static Waiting waiting(Step step, List<Step> waitsFor, boolean last) {
            return new Waiting(step, waitsFor, last);
        }
    }

    /// Fallback steps are left out: each belongs to the step it stands in for.
    static Flow flow(Order order, Set<String> output) {
        return shape(order.steps().stream().filter(step -> !step.fallback()).toList(),
                     order,
                     output);
    }

    private static Flow shape(List<Step> steps, Order order, Set<String> output) {
        if (steps.size() == 1) {
            return Single.single(steps.getFirst());
        }

        var parts = connected(steps, order, false);

        if (parts.size() != 1) {
            return Sequence.sequence(shapes(parts, order, output));
        }

        var branches = connected(steps, order, true);

        if (branches.size() == 1) {
            return Loose.loose(waiting(steps, order), used(steps, order, output));
        }

        return isChoice(branches)
               ? OneOf.oneOf(shapes(branches, order, output))
               : Parallel.parallel(shapes(branches, order, output), used(steps, order, output));
    }

    private static List<Flow> shapes(List<List<Step>> groups, Order order, Set<String> output) {
        return groups.stream()
                     .map(group -> shape(group, order, output))
                     .toList();
    }

    /// Connected parts of the graph of ordered steps (the branches), or of its complement (the parts of a sequence).
    private static List<List<Step>> connected(List<Step> steps, Order order, boolean byOrder) {
        var left = new LinkedHashSet<>(steps);
        var groups = new ArrayList<List<Step>>();

        while (!left.isEmpty()) {
            groups.add(takeGroup(left, order, byOrder));
        }

        return groups;
    }

    private static List<Step> takeGroup(Set<Step> left, Order order, boolean byOrder) {
        var group = new ArrayList<Step>();
        var open = new ArrayDeque<Step>();

        open.add(left.iterator().next());
        left.removeAll(open);
        while (!open.isEmpty()) {
            var step = open.pop();
            var near = left.stream().filter(other -> order.isOrdered(step, other) == byOrder).toList();

            group.add(step);
            near.forEach(left::remove);
            open.addAll(near);
        }

        group.sort(Comparator.comparingInt(order::position));

        return group;
    }

    /// Branches are a choice when each has one condition and every two of them exclude each other.
    private static boolean isChoice(List<List<Step>> branches) {
        return branches.stream()
                       .allMatch(Flow::hasOneCondition) && IntStream.range(0,
                                                                           branches.size())
                                                                    .allMatch(i -> excludesAll(branches.get(i),
                                                                                               branches.subList(0, i)));
    }

    private static boolean hasOneCondition(List<Step> branch) {
        return branch.getFirst()
                     .when()
                     .isPresent() && branch.stream()
                                           .map(Step::when)
                                           .distinct()
                                           .count() == 1;
    }

    private static boolean excludesAll(List<Step> branch, List<List<Step>> others) {
        return others.stream()
                     .allMatch(other -> branch.getFirst()
                                              .excludes(other.getFirst()));
    }

    private static List<Waiting> waiting(List<Step> steps, Order order) {
        return steps.stream()
                    .map(step -> Waiting.waiting(step,
                                                 waitsFor(step, steps, order),
                                                 steps.stream().noneMatch(other -> order.isBefore(step, other))))
                    .toList();
    }

    private static List<Step> waitsFor(Step step, List<Step> steps, Order order) {
        var earlier = steps.stream().filter(other -> order.isBefore(other, step)).toList();

        return earlier.stream()
                      .filter(other -> earlier.stream()
                                              .noneMatch(between -> order.isBefore(other, between)))
                      .toList();
    }

    private static List<String> used(List<Step> steps, Order order, Set<String> output) {
        return steps.stream()
                    .flatMap(step -> step.gives()
                                         .stream()
                                         .sorted())
                    .filter(fact -> output.contains(fact) || usedOutside(fact, steps, order))
                    .distinct()
                    .toList();
    }

    private static boolean usedOutside(String fact, List<Step> steps, Order order) {
        return order.steps()
                    .stream()
                    .anyMatch(step -> !steps.contains(step) && step.uses()
                                                                   .contains(fact));
    }
}
