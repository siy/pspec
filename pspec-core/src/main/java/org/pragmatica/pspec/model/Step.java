package org.pragmatica.pspec.model;

import java.util.List;
import java.util.Set;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.process.Process;


/// One step with every name in it resolved. `instead` names the step that runs when this one fails,
/// with one of `onlyFor` if that names any.
public record Step(String name,
                   Action action,
                   Set<String> uses,
                   Set<String> gives,
                   List<String> failures,
                   Option<Condition> when,
                   boolean fallback,
                   Option<String> instead,
                   List<String> onlyFor,
                   List<Invariant> checks) {
    public static Step step(String name,
                            Action action,
                            Set<String> uses,
                            Set<String> gives,
                            List<String> failures,
                            Option<Condition> when,
                            boolean fallback,
                            Option<String> instead,
                            List<String> onlyFor,
                            List<Invariant> checks) {
        return new Step(name, action, uses, gives, failures, when, fallback, instead, onlyFor, checks);
    }

    public Option<Call> call() {
        return switch (action) {
            case Action.Calls(Call call) -> Option.some(call);
            case Action.Runs(Call call, _) -> Option.some(call);
            case Action.Applies _, Action.ForEach _ -> Option.none();
        };
    }

    /// The process of the specification that this step runs.
    public Option<Process> opened() {
        return action instanceof Action.Runs(_, Process process)
               ? Option.some(process)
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

    /// Whether both belong to one transaction.
    public boolean isTogetherWith(Step other) {
        return transaction().filter(name -> other.transaction()
                                                 .filter(name::equals)
                                                 .isPresent())
                          .isPresent();
    }

    public boolean excludes(Step other) {
        return when.flatMap(mine -> other.when.filter(mine::excludes))
                   .isPresent();
    }

    /// The failures of this step that end the process, because nothing is tried instead.
    public List<String> ending() {
        return instead.isEmpty()
               ? failures
               : onlyFor.isEmpty()
                 ? List.of()
                 : failures.stream()
                           .filter(failure -> !onlyFor.contains(failure))
                           .toList();
    }

    /// Whether this step, or a check in front of it, can end the process.
    public boolean canFailProcess() {
        return ! ending().isEmpty() || checks.stream()
                                             .anyMatch(check -> check.failure()
                                                                     .isPresent());
    }

    /// The same, but a step that runs another specification only fails here when it is not started, or refuses what it
    /// is given. Every other failure is one of the steps inside.
    public boolean canFailBeforeItStarts() {
        return canFailProcess()
               && opened().filter(process -> process.request()
                                                    .failure()
                                                    .isEmpty() && checks.stream()
                                                                        .noneMatch(check -> check.failure()
                                                                                                 .isPresent()))
                        .isEmpty();
    }

    private static Option<String> transactionOf(Call call) {
        return call.inverse() instanceof Inverse.OfTransaction(String transaction, _)
               ? Option.some(transaction)
               : Option.none();
    }
}
