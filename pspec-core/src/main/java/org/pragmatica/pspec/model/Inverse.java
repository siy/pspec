package org.pragmatica.pspec.model;

/// How a change is undone. `Unstated` is an omission; `Impossible` is a decision.
public sealed interface Inverse {
    record By(String call) implements Inverse {
        public static By by(String call) {
            return new By(call);
        }
    }

    record OfTransaction(String transaction, String call) implements Inverse {
        public static OfTransaction ofTransaction(String transaction, String call) {
            return new OfTransaction(transaction, call);
        }
    }

    enum Absent implements Inverse {
        IMPOSSIBLE,
        UNSTATED
    }
}
