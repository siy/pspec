package org.pragmatica.pspec.model;

import java.util.Collections;
import java.util.List;
import java.util.Set;
import java.util.function.UnaryOperator;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.Stream;


/// When a step runs. `parts` are the conditions that must all hold: those joined by `and`, and for a step of another
/// specification also those under which that one runs. `cases` has those of the form `X is [not] a [or b ...]`, whose
/// exclusion can be seen.
public record Condition(String text, Set<String> uses, Set<String> parts, List<Cases> cases) {
    private static final Pattern WORD = Pattern.compile("\\w+");
    /// Not one inside an expression, which stands in backticks.
    private static final Pattern AND = Pattern.compile(" and (?=[^`]*(?:`[^`]*`[^`]*)*$)");

    public record Cases(String fact, boolean negated, List<String> names) {
        public static Cases cases(String fact, boolean negated, List<String> names) {
            return new Cases(fact, negated, names);
        }

        boolean excludes(Cases other) {
            return fact.equals(other.fact) && (negated || other.negated
                                               ? negated != other.negated && names.equals(other.names)
                                               : Collections.disjoint(names, other.names));
        }
    }

    public static Condition condition(String text, Set<String> uses) {
        var parts = AND.splitAsStream(text).toList();

        return new Condition(text,
                             uses,
                             Set.copyOf(parts),
                             parts.stream().flatMap(Condition::readCases).toList());
    }

    public boolean excludes(Condition other) {
        return cases.stream()
                    .anyMatch(mine -> other.cases.stream()
                                                 .anyMatch(mine::excludes));
    }

    /// Whether this holds whenever `other` does.
    public boolean holdsWith(Condition other) {
        return other.parts.containsAll(parts);
    }

    public Condition and(Condition other) {
        return new Condition(text + " and " + other.text,
                             both(uses, other.uses),
                             both(parts, other.parts),
                             Stream.concat(cases.stream(), other.cases.stream()).toList());
    }

    /// The same about facts of other names. Only the names in `uses` are facts.
    public Condition renamed(UnaryOperator<String> name) {
        return condition(WORD.matcher(text).replaceAll(word -> uses.contains(word.group())
                                                               ? name.apply(word.group())
                                                               : word.group()),
                         uses.stream().map(name).collect(Collectors.toSet()));
    }

    private static Set<String> both(Set<String> some, Set<String> others) {
        return Stream.concat(some.stream(),
                             others.stream())
                     .collect(Collectors.toUnmodifiableSet());
    }

    private static Stream<Cases> readCases(String text) {
        var sides = text.split(" is ", 2);

        if (sides.length < 2 || text.contains("`")) {
            return Stream.empty();
        }

        var negated = sides[1].startsWith("not ");
        var names = negated
                    ? sides[1].substring(4)
                    : sides[1];

        return Stream.of(Cases.cases(sides[0],
                                     negated,
                                     List.of(names.split(" or "))));
    }
}
