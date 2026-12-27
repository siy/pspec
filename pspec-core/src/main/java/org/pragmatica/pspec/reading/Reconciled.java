package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.Map;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.process.Scope;
import org.pragmatica.pspec.process.Undo;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// When a failure can leave a change in place, a person must hear of it. The `reconciliation` names the call that sees to that.
record Reconciled(String file, List<Refusal> refusals, boolean isNamed) {
    /// What failed, and every change that is still in place.
    static final String UNFINISHED = "Unfinished";

    static Reconciled reconciled(String file, Node root, Option<Node> shared, Map<String, Call> calls) {
        var own = named(root).toList();

        return new Reconciled(file,
                              own.stream()
                                 .flatMap(node -> wrong(node.pair().value().strip(),
                                                        calls).map(text -> Refusal.refusal(Fault.NOBODY_TOLD,
                                                                                           file,
                                                                                           node.line(),
                                                                                           text)))
                                 .toList(),
                              !own.isEmpty() || shared.stream().flatMap(Reconciled::named).findFirst().isPresent());
    }

    private static Stream<Node> named(Node root) {
        return root.all("ContractKey")
                   .filter(node -> node.pair()
                                       .key()
                                       .equals("reconciliation"));
    }

    private static Stream<String> wrong(String name, Map<String, Call> calls) {
        return Option.option(calls.get(name)).fold(() -> Stream.of("the reconciliation is " + name
                                                                  + ", which is no call of this specification"),
                                                   call -> Stream.concat(call.takes()
                                                                             .contains(UNFINISHED)
                                                                         ? Stream.empty()
                                                                         : Stream.of("the reconciliation is " + name
                                                                                    + ", which does not take `" + UNFINISHED
                                                                                    + "`: what failed, and what is still in place"),
                                                                         call.failures()
                                                                             .isEmpty()
                                                                         ? Stream.empty()
                                                                         : Stream.of("the reconciliation is " + name
                                                                                    + ", which can fail, and then nobody hears of it; "
                                                                                    + "let it keep what it is told, and say `can fail with: none`")));
    }

    List<Refusal> refusals(Draft draft, Process process) {
        if (isNamed) {
            return List.of();
        }

        return Scope.endings(process)
                    .flatMap(ending -> left(ending).map(what -> "when step " + ending.step()
                                                                                     .name() + " fails, " + what)
                                           .map(what -> Refusal.refusal(Fault.NOBODY_TOLD,
                                                                        file,
                                                                        draft.line(ending.step().name()),
                                                                        what
                                                                       + ", and nobody is told; begin `## Contract` with `- reconciliation: <Adapter.call>`, "
                                                                       + "a call that takes `" + UNFINISHED
                                                                       + "` and records it for a person")))
                    .limit(1)
                    .toList();
    }

    private static Stream<String> left(Scope.Ending ending) {
        return switch (ending.undo()) {
            case Undo.Fixed.NOTHING_TO_UNDO -> Stream.empty();
            case Undo.Fixed.RECORDED_FOR_A_PERSON -> Stream.of("a change stays that cannot be undone");
            case Undo.Reversed(List<Undo.Part> parts, List<String> unlessDone) -> Stream.concat(unlessDone.isEmpty()
                                                                                                ? Stream.empty()
                                                                                                : Stream.of(done(unlessDone,
                                                                                                                 ending.step().name())),
                                                                                                parts.stream().flatMap(Reconciled::notUndone).map(name -> undoing(name,
                                                                                                                                                                  ending.step()
                                                                                                                                                                        .name())));
        };
    }

    private static String undoing(String step, String failed) {
        return "undoing " + step + (step.equals(failed)
                                    ? " for another item"
                                    : "") + " may fail";
    }

    /// For another item it may be the same step.
    private static String done(List<String> steps, String failed) {
        return steps.contains(failed)
               ? "it may be done for another item, and that cannot be undone"
               : String.join(" or ", steps) + " may be done and cannot be undone";
    }

    private static Stream<String> notUndone(Undo.Part part) {
        return switch (part) {
            case Undo.ForEach(_, List<Undo.Part> parts) -> parts.stream().flatMap(Reconciled::notUndone);
            case Undo.Reversal reversal -> Stream.of(reversal).filter(one -> !one.mayFail()
                                                                                 .isEmpty()).map(Undo.Reversal::name);
        };
    }
}
