package org.pragmatica.pspec.model;

import org.pragmatica.pspec.process.Order;


/// What a step does.
public sealed interface Action {
    record Calls(Call call) implements Action {
        public static Calls calls(Call call) {
            return new Calls(call);
        }
    }

    record Applies(Rule rule) implements Action {
        public static Applies applies(Rule rule) {
            return new Applies(rule);
        }
    }

    record ForEach(String item, Order steps) implements Action {
        public static ForEach forEach(String item, Order steps) {
            return new ForEach(item, steps);
        }
    }
}
