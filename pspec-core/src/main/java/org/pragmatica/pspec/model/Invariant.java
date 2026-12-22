package org.pragmatica.pspec.model;

import java.util.Set;

import org.pragmatica.lang.Option;


/// Something that must hold. It has a `failure` or a `problem` when it can refuse a request, and never both.
public record Invariant(String name, Set<String> uses, Option<String> failure, Option<String> problem, int line) {
    public static Invariant invariant(String name,
                                      Set<String> uses,
                                      Option<String> failure,
                                      Option<String> problem,
                                      int line) {
        return new Invariant(name, uses, failure, problem, line);
    }

    public boolean isSilent() {
        return failure.isEmpty() && problem.isEmpty();
    }
}
