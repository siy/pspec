package org.pragmatica.pspec.content;

import java.util.List;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.process.Scope;
import org.pragmatica.pspec.process.Undo;


/// What follows from a specification and is written nowhere in it: the order of the steps, and what is undone.
record Derived(Scope scope, boolean undoKnown) {
    static Derived derived(Scope scope, boolean undoKnown) {
        return new Derived(scope, undoKnown);
    }

    static Fields derived(Process process) {
        var undoKnown = Scope.isKnown(process);

        return Fields.NONE.withFlag("undoNotWorkedOut", !undoKnown).withItems("steps",
                                                                              derived(Scope.scope(process), undoKnown).steps(process.order()));
    }

    /// In position: by facts first, then by the order of the headings.
    private List<Fields> steps(Order order) {
        return order.steps()
                    .stream()
                    .map(step -> step(step, order))
                    .toList();
    }

    private Fields step(Step step, Order order) {
        return Fields.one("name",
                          step.name())
                     .withTexts("after",
                                order.steps().stream().filter(other -> order.isBefore(other, step)).map(Step::name))
                     .withTexts("uses",
                                step.uses().stream().sorted())
                     .withTexts("gives",
                                step.gives().stream().sorted())
                     .withTexts("failures",
                                step.failures().stream())
                     .withTexts("checksFirst",
                                step.checks().stream().map(Invariant::name))
                     .with("whenTheProcessFailsHere",
                           Option.some(step)
                                 .filter(one -> undoKnown && one.canFailBeforeItStarts())
                                 .map(failed -> undo(scope.undo(failed))))
                     .withItems("steps",
                                inside(step));
    }

    private List<Fields> inside(Step step) {
        return switch (step.action()) {
            case Action.ForEach(_, Order items) -> derived(Scope.scope(items, scope.calls()),
                                                           undoKnown).steps(items);
            case Action.Runs(_, Process inner) -> derived(scope.inside(step, inner), undoKnown).steps(inner.order());
            case Action.Calls _, Action.Applies _ -> List.of();
        };
    }

    private static Fields undo(Undo undo) {
        return switch (undo) {
            case Undo.Fixed.NOTHING_TO_UNDO -> Fields.NONE.with("undo",
                                                                Value.Items.items(List.of()));
            case Undo.Fixed.RECORDED_FOR_A_PERSON -> Fields.NONE.withFlag("recordedForAPerson", true);
            case Undo.Reversed(List<Undo.Reversal> reversals, List<String> unlessDone) -> Fields.NONE.with("undo",
                                                                                                           Value.Items.items(reversals.stream().map(Derived::reversal).toList())).withTexts("recordedForAPersonIfDone",
                                                                                                                                                                                            unlessDone.stream());
        };
    }

    private static Fields reversal(Undo.Reversal reversal) {
        return Fields.one("name",
                          reversal.name())
                     .withFlag("onlyIfDone",
                               !reversal.certain())
                     .withTexts("unlessDone",
                                reversal.unlessDone().stream())
                     .withFlag("inverseNotStated",
                               !reversal.stated())
                     .withTexts("mayFail",
                                reversal.mayFail().stream());
    }
}
