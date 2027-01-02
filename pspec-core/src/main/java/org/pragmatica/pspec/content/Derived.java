package org.pragmatica.pspec.content;

import java.util.List;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Division;
import org.pragmatica.pspec.model.Division.Crossing;
import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.process.Scope;
import org.pragmatica.pspec.process.Undo;


/// What follows from a specification and is written nowhere in it: the order of the steps, and what is undone; for a
/// system, which processes belong together and what crosses between its subsystems.
record Derived(Scope scope) {
    static Derived derived(Scope scope) {
        return new Derived(scope);
    }

    static Fields derived(Process process) {
        return Fields.NONE.withItems("steps",
                                     derived(Scope.scope(process)).steps(process.order()));
    }

    /// `name` makes two boundaries comparable.
    static Fields derived(Division division) {
        return Fields.NONE.withItems("groups",
                                     division.groups()
                                             .stream()
                                             .map(group -> Fields.NONE.withTexts("processes",
                                                                                 group.processes().stream()))
                                             .toList())
                          .withItems("boundaries",
                                     division.boundaries().stream().map(Derived::boundary).toList())
                          .withTexts("questions",
                                     division.questions().stream());
    }

    private static Fields boundary(Division.Boundary boundary) {
        return Fields.one("name",
                          boundary.one() + " and " + boundary.other())
                     .withTexts("between",
                                Stream.of(boundary.one(),
                                          boundary.other()))
                     .withItems("crossings",
                                boundary.crossings().stream().map(Derived::crossing).toList());
    }

    private static Fields crossing(Crossing crossing) {
        return switch (crossing) {
            case Crossing.Uses uses -> Fields.one("fact", uses.fact()).with("usedBy", uses.user()).withTexts("givenBy",
                                                                                                             uses.from().stream()).withText("ends",
                                                                                                                                            uses.ends()).withText("instead",
                                                                                                                                                                  uses.instead());
            case Crossing.Runs(String process, String other) -> Fields.one("process", process).with("runs", other);
            case Crossing.Asks(String driver, String is, List<String> processes) -> Fields.one("changeDriver", driver).with("is",
                                                                                                                            is).withTexts("asksFor",
                                                                                                                                          processes.stream());
            case Crossing.Calls(String user, String adapter, List<String> calls, List<String> processes) -> Fields.one("adapter", adapter)
                                                                                                                  .with("calledBy", user)
                                                                                                                  .withTexts("calls", calls.stream())
                                                                                                                  .withTexts("answeredBy", processes.stream());
            case Crossing.Changes(String adapter) -> Fields.one("bothChange", adapter);
        };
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
                           Option.some(step).filter(Step::canFailBeforeItStarts).map(failed -> undo(scope.undo(failed))))
                     .withItems("steps",
                                inside(step));
    }

    private List<Fields> inside(Step step) {
        return switch (step.action()) {
            case Action.ForEach each -> derived(scope.inside(step, each)).steps(each.steps());
            case Action.Runs(_, Process inner) -> derived(scope.inside(step, inner)).steps(inner.order());
            case Action.Calls _, Action.Applies _ -> List.of();
        };
    }

    private static Fields undo(Undo undo) {
        return switch (undo) {
            case Undo.Fixed.NOTHING_TO_UNDO -> Fields.NONE.with("undo",
                                                                Value.Items.items(List.of()));
            case Undo.Fixed.RECORDED_FOR_A_PERSON -> Fields.NONE.withFlag("recordedForAPerson", true);
            case Undo.Reversed(List<Undo.Part> parts, List<String> unlessDone) -> undo(parts).withTexts("recordedForAPersonIfDone",
                                                                                                        unlessDone.stream());
        };
    }

    private static Fields undo(List<Undo.Part> parts) {
        return Fields.NONE.with("undo",
                                Value.Items.items(parts.stream().map(Derived::part).toList()));
    }

    private static Fields part(Undo.Part part) {
        return switch (part) {
            case Undo.ForEach(String item, List<Undo.Part> parts) -> Fields.NONE.with("forEach", item).with("undo",
                                                                                                            Value.Items.items(parts.stream().map(Derived::part).toList()));
            case Undo.Reversal reversal -> reversal(reversal);
        };
    }

    private static Value together(List<String> steps) {
        return steps.size() == 1
               ? Value.Text.text(steps.getFirst())
               : Fields.NONE.withTexts("all", steps.stream());
    }

    private static Fields reversal(Undo.Reversal reversal) {
        return Fields.one("name",
                          reversal.name())
                     .withFlag("onlyIfDone",
                               !reversal.certain())
                     .withItems("unlessDone",
                                reversal.unlessDone().stream().map(Derived::together).toList())
                     .withItems("unlessNotUndone",
                                reversal.unlessNotUndone().stream().map(Derived::together).toList())
                     .withFlag("inverseNotStated",
                               !reversal.stated())
                     .withTexts("mayFail",
                                reversal.mayFail().stream());
    }
}
