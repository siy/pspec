package org.pragmatica.pspec.content;

import java.util.List;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.process.Undo;


/// What follows from a specification and is written nowhere in it: the order of the steps, and what is undone.
record Derived(Process process, boolean undoKnown) {
    static Derived derived(Process process, boolean undoKnown) {
        return new Derived(process, undoKnown);
    }

    static Fields derived(Process process) {
        var undoKnown = Undo.isKnown(process.order());

        return Fields.NONE.withFlag("undoNotWorkedOut", !undoKnown).withItems("steps",
                                                                              derived(process, undoKnown).steps(process.order()));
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
                                 .filter(one -> undoKnown && one.canFailProcess())
                                 .map(failed -> undo(Undo.undo(failed,
                                                               order,
                                                               process.calls()))))
                     .withItems("steps",
                                step.action() instanceof Action.ForEach(_, Order items)
                                ? steps(items)
                                : List.of());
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
