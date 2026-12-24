package org.pragmatica.pspec.process;

import java.util.ArrayList;
import java.util.Collections;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Step;


/// Which step comes after which. A step comes after every step that gives a fact it uses, and a fallback after the step
/// it stands in for. What a transaction gives is there only when all its calls are done. `steps` are in position: by facts first, then by the order of the headings.
public record Order(List<Step> steps, Map<String, Set<String>> before) {
    /// Empty when steps wait for each other. The names of the steps must differ.
    public static Option<Order> order(List<Step> steps) {
        var before = closure(direct(steps));

        return waiting(steps, before).isEmpty()
               ? Option.some(new Order(positioned(steps, before), before))
               : Option.none();
    }

    /// The steps that wait for each other, so that none of them can start.
    public static List<String> waitingForEachOther(List<Step> steps) {
        return waiting(steps, closure(direct(steps)));
    }

    private static List<String> waiting(List<Step> steps, Map<String, Set<String>> before) {
        return steps.stream()
                    .map(Step::name)
                    .filter(name -> before.get(name)
                                          .contains(name))
                    .toList();
    }

    public boolean isBefore(Step earlier, Step later) {
        return before.get(later.name())
                     .contains(earlier.name());
    }

    public boolean isOrdered(Step one, Step other) {
        return isBefore(one, other) || isBefore(other, one);
    }

    public int position(Step step) {
        return steps.indexOf(step);
    }

    public Option<Step> find(String name) {
        return Option.from(steps.stream().filter(step -> step.name()
                                                             .equals(name)).findFirst());
    }

    private static Map<String, Set<String>> direct(List<Step> steps) {
        return steps.stream()
                    .collect(Collectors.toMap(Step::name,
                                              step -> directOf(step, steps)));
    }

    private static Set<String> directOf(Step step, List<Step> steps) {
        return steps.stream()
                    .filter(other -> feeds(other, step) || isTogetherWithOneThatFeeds(other, step, steps) || other.instead()
                                                                                                                  .filter(step.name()::equals)
                                                                                                                  .isPresent())
                    .map(Step::name)
                    .collect(Collectors.toSet());
    }

    private static boolean isTogetherWithOneThatFeeds(Step other, Step step, List<Step> steps) {
        return ! step.isTogetherWith(other)
               && steps.stream()
                       .anyMatch(giver -> giver.isTogetherWith(other) && feeds(giver, step));
    }

    private static boolean feeds(Step giver, Step user) {
        return giver != user
               && !Collections.disjoint(giver.gives(), user.uses())
               && !giver.excludes(user);
    }

    private static Map<String, Set<String>> closure(Map<String, Set<String>> direct) {
        var result = new HashMap<String, Set<String>>();

        direct.forEach((name, _) -> result.put(name, reachable(name, direct)));

        return Map.copyOf(result);
    }

    private static Set<String> reachable(String from, Map<String, Set<String>> direct) {
        var seen = new HashSet<String>();
        var open = new ArrayList<>(direct.get(from));

        while (!open.isEmpty()) {
            var next = open.removeLast();

            if (seen.add(next)) {
                open.addAll(direct.get(next));
            }
        }

        return Set.copyOf(seen);
    }

    /// Takes the first step that waits for none of those left, once for each step.
    private static List<Step> positioned(List<Step> steps, Map<String, Set<String>> before) {
        var left = new ArrayList<>(steps);
        var result = new ArrayList<Step>();

        steps.forEach(_ -> result.addAll(takeReady(left, before)));

        return List.copyOf(result);
    }

    private static List<Step> takeReady(List<Step> left, Map<String, Set<String>> before) {
        var ready = left.stream().filter(step -> isReady(step, left, before)).limit(1).toList();

        left.removeAll(ready);

        return ready;
    }

    private static boolean isReady(Step step, List<Step> left, Map<String, Set<String>> before) {
        return left.stream()
                   .map(Step::name)
                   .noneMatch(before.get(step.name())::contains);
    }
}
