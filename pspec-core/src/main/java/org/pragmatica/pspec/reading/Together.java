package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.pspec.model.Division.Group;


/// Which processes belong together: those with at least two thirds in common of who asks for their changes. `asked` has for
/// each process its change drivers and how many changes each asks for in three years. Three years make them whole numbers, so
/// that a pair that stands exactly on the line is not decided by rounding.
record Together(Map<String, Map<String, Long>> asked) {
    /// The words for how often, from the most to the least.
    static final List<String> WORDS = List.of("weekly", "monthly", "quarterly", "yearly", "every few years");

    private static final Map<String, Long> IN_THREE_YEARS = Map.of("weekly",
                                                                   156L,
                                                                   "monthly",
                                                                   36L,
                                                                   "quarterly",
                                                                   12L,
                                                                   "yearly",
                                                                   3L,
                                                                   "every few years",
                                                                   1L);

    static Together together(Map<String, Map<String, Long>> asked) {
        return new Together(asked);
    }

    static long inThreeYears(String word) {
        return IN_THREE_YEARS.getOrDefault(word, 0L);
    }

    /// In the order of `processes`; what is connected through others is one group too.
    List<Group> groups(List<String> processes) {
        var groups = new ArrayList<Set<String>>();

        for (var process : processes) {
            var joined = groups.stream()
                               .filter(group -> group.stream()
                                                     .anyMatch(other -> belong(process, other)))
                               .toList();
            var all = Stream.concat(joined.stream().flatMap(Set::stream),
                                    Stream.of(process))
                            .collect(Collectors.toSet());

            groups.removeAll(joined);
            groups.add(all);
        }

        return groups.stream()
                     .map(group -> Group.group(processes.stream().filter(group::contains).toList()))
                     .sorted((one, other) -> Integer.compare(processes.indexOf(one.processes().getFirst()),
                                                             processes.indexOf(other.processes().getFirst())))
                     .toList();
    }

    /// The smaller share of each change driver, added up: `a/A` and `b/B` become `a*B` and `b*A`, both of `A*B`.
    private boolean belong(String one, String other) {
        var here = asked.getOrDefault(one, Map.of());
        var there = asked.getOrDefault(other, Map.of());
        long all = sum(here);
        long others = sum(there);
        long common = here.keySet()
                          .stream()
                          .mapToLong(driver -> Math.min(here.get(driver) * others,
                                                        there.getOrDefault(driver, 0L) * all))
                          .sum();

        return all > 0
               && others > 0
               && 3 * common >= 2 * all * others;
    }

    private static long sum(Map<String, Long> asked) {
        return asked.values()
                    .stream()
                    .mapToLong(Long::longValue)
                    .sum();
    }
}
