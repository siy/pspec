package org.pragmatica.pspec.model;

import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;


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

    /// Runs another specification: `call` is what it looks like from outside, `process` what happens inside.
    record Runs(Call call, Process process) implements Action {
        public static Runs runs(Call call, Process process) {
            return new Runs(call, process);
        }
    }

    /// Goes through `list`. Every `element` that the steps give is collected into the fact that the whole gives.
    record ForEach(String item, String list, String element, Order steps) implements Action {
        public static ForEach forEach(String item, String list, String element, Order steps) {
            return new ForEach(item, list, element, steps);
        }
    }
}
