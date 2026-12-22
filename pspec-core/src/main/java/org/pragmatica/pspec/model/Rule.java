package org.pragmatica.pspec.model;

import java.util.List;
import java.util.Set;

import org.pragmatica.lang.Option;


/// A rule of the specification. `cases` is its table when it is small enough to be read at a glance.
public record Rule(String name, Set<String> gives, Set<String> uses, List<String> failures, Option<String> cases) {
    public static Rule rule(String name,
                            Set<String> gives,
                            Set<String> uses,
                            List<String> failures,
                            Option<String> cases) {
        return new Rule(name, gives, uses, failures, cases);
    }
}
