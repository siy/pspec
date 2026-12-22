package org.pragmatica.pspec.model;

import java.util.List;
import java.util.Set;

import org.pragmatica.lang.Option;


/// One step with every name in it resolved. `instead` names the step that runs when this one fails.
public record Step(String name,
                   Action action,
                   Set<String> uses,
                   Set<String> gives,
                   List<String> failures,
                   Option<Condition> when,
                   boolean fallback,
                   Option<String> instead,
                   List<Invariant> checks) {
    public static Step step(String name,
                            Action action,
                            Set<String> uses,
                            Set<String> gives,
                            List<String> failures,
                            Option<Condition> when,
                            boolean fallback,
                            Option<String> instead,
                            List<Invariant> checks) {
        return new Step(name, action, uses, gives, failures, when, fallback, instead, checks);
    }

    public Option<Call> call() {
        return action instanceof Action.Calls(Call call)
               ? Option.some(call)
               : Option.none();
    }

    public Option<Call> change() {
        return call().filter(Call::changes);
    }

    public boolean isIrreversible() {
        return call().filter(Call::isIrreversible)
                   .isPresent();
    }

    public Option<String> transaction() {
        return call().flatMap(Step::transactionOf);
    }

    public boolean excludes(Step other) {
        return when.flatMap(mine -> other.when.filter(mine::excludes))
                   .isPresent();
    }

    /// Whether this step, or a check in front of it, can end the process.
    public boolean canFailProcess() {
        return instead.isEmpty() && !failures.isEmpty() || checks.stream()
                                                                 .anyMatch(check -> check.failure()
                                                                                         .isPresent());
    }

    private static Option<String> transactionOf(Call call) {
        return call.inverse() instanceof Inverse.OfTransaction(String transaction, _)
               ? Option.some(transaction)
               : Option.none();
    }
}
