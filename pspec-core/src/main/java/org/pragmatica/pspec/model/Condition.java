package org.pragmatica.pspec.model;

import java.util.Collections;
import java.util.List;
import java.util.Set;

import org.pragmatica.lang.Option;


/// When a step runs. `cases` is present for a single `X is [not] a [or b ...]`, the form whose exclusion can be seen.
public record Condition(String text, Set<String> uses, Option<Cases> cases) {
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
        return new Condition(text, uses, readCases(text));
    }

    public boolean excludes(Condition other) {
        return cases.flatMap(mine -> other.cases.filter(mine::excludes))
                    .isPresent();
    }

    private static Option<Cases> readCases(String text) {
        var sides = text.split(" is ", 2);

        if (sides.length < 2 || text.contains(" and ") || text.contains("`")) {
            return Option.none();
        }

        var negated = sides[1].startsWith("not ");
        var names = negated
                    ? sides[1].substring(4)
                    : sides[1];

        return Option.some(Cases.cases(sides[0],
                                       negated,
                                       List.of(names.split(" or "))));
    }
}
