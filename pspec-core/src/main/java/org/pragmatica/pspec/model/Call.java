package org.pragmatica.pspec.model;

import java.util.List;
import java.util.Set;

import org.pragmatica.lang.Option;


/// One operation of an adapter or a company rule. `name` includes its container: `Payments.hold`.
public record Call(String name,
                   Set<String> takes,
                   Option<String> gives,
                   List<String> failures,
                   boolean changes,
                   Inverse inverse,
                   Option<String> replaces,
                   Option<String> restores) {
    public static Call call(String name,
                            Set<String> takes,
                            Option<String> gives,
                            List<String> failures,
                            boolean changes,
                            Inverse inverse,
                            Option<String> replaces,
                            Option<String> restores) {
        return new Call(name, takes, gives, failures, changes, inverse, replaces, restores);
    }

    public boolean isIrreversible() {
        return inverse == Inverse.Absent.IMPOSSIBLE;
    }
}
