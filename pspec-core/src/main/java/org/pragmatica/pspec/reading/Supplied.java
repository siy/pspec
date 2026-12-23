package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What a step uses must be there whenever the step runs, and what the output uses, always. Only what is certain is
/// refused: that one answer to one question leaves the fact out, whatever the answers to the others are. Different facts
/// may depend on each other in ways that nothing here says. `unsure` has the invariants that ask whether something is
/// there, or are asked only under a condition.
record Supplied(String file, Draft draft, Names names, Others others, Set<String> unsure) {
    static Supplied supplied(String file, Node root, Draft draft, Names names, Others others) {
        return new Supplied(file, draft, names, others, unsure(root));
    }

    private static Set<String> unsure(Node root) {
        return root.all("Invariants")
                   .flatMap(section -> Invariants.grouped(section.children()).stream())
                   .filter(group -> group.stream()
                                         .filter(node -> node.kind()
                                                             .equals("InvKey"))
                                         .map(Node::pair)
                                         .anyMatch(Supplied::isUnsure))
                   .map(group -> group.getFirst()
                                      .text())
                   .collect(Collectors.toSet());
    }

    private static boolean isUnsure(Node.Pair pair) {
        return pair.key()
                   .equals("when") || pair.value()
                                          .contains(" is present") || pair.value()
                                                                          .contains(" is missing");
    }

    /// One for each fact, where it is used first: later steps miss it for the same reason.
    List<Refusal> refusals(Option<Process> process) {
        return List.copyOf(process.stream()
                                  .map(one -> one.order()
                                                 .steps())
                                  .flatMap(steps -> Stream.concat(missing(steps, steps),
                                                                  missingInOutput(steps)))
                                  .collect(Collectors.toMap(Map.Entry::getKey,
                                                            Map.Entry::getValue,
                                                            (first, _) -> first,
                                                            LinkedHashMap::new))
                                  .values());
    }

    /// `around` has every step whose facts can be used here.
    private Stream<Map.Entry<String, Refusal>> missing(List<Step> steps, List<Step> around) {
        return steps.stream()
                    .flatMap(step -> Stream.concat(missing(step, around),
                                                   step.action() instanceof Action.ForEach each
                                                   ? missing(each.steps().steps(),
                                                             Stream.concat(around.stream(),
                                                                           each.steps().steps().stream())
                                                                   .toList())
                                                   : Stream.empty()));
    }

    private Stream<Map.Entry<String, Refusal>> missing(Step step, List<Step> around) {
        return used(step).filter(fact -> isFromSteps(fact, around))
                   .flatMap(fact -> Ways.ways(around, names)
                                        .missing(fact,
                                                 Option.some(step))
                                        .stream()
                                        .map(when -> Map.entry(fact,
                                                               refusal(draft.line(step.name()),
                                                                       "step " + step.name()
                                                                      + " uses " + fact
                                                                      + ", which no step gives " + when
                                                                      + "; let a step give it then too, or run this one only when it is there"))));
    }

    private Stream<Map.Entry<String, Refusal>> missingInOutput(List<Step> steps) {
        return draft.result()
                    .uses()
                    .stream()
                    .filter(use -> isFromSteps(use.name(),
                                               steps))
                    .flatMap(use -> Ways.ways(steps, names)
                                        .missing(use.name(),
                                                 Option.none())
                                        .stream()
                                        .map(when -> Map.entry(use.name(),
                                                               refusal(use.line(),
                                                                       "the output uses " + use.name()
                                                                      + ", which no step gives " + when
                                                                      + "; let a step give it then too"))));
    }

    private boolean isFromSteps(String fact, List<Step> steps) {
        return ! draft.known()
                      .given()
                      .contains(fact) && steps.stream()
                                              .anyMatch(step -> step.gives()
                                                                    .contains(fact));
    }

    /// What must be there. A step that asks whether a fact is there needs it only for what it does.
    private Stream<String> used(Step step) {
        return step.action() instanceof Action.ForEach each
               ? Stream.of(each.list())
               : Stream.concat(byAction(step.action()),
                               asked(step))
                       .distinct();
    }

    private Stream<String> asked(Step step) {
        var free = new HashSet<>(Ways.askedFor(step));

        step.checks().stream().filter(check -> unsure.contains(check.name())).map(Invariant::uses).forEach(free::addAll);
        free.addAll(byAction(step.action()).collect(Collectors.toSet()));
        if (step.action() instanceof Action.Runs(var call, _)) {
            free.addAll(call.takes());
        }

        return step.uses()
                   .stream()
                   .filter(fact -> !free.contains(fact));
    }

    /// Another specification may do without what is optional in its input.
    private Stream<String> byAction(Action action) {
        return switch (action) {
            case Action.Calls(var call) -> call.takes().stream();
            case Action.Runs(var call, _) -> call.takes().stream().filter(fact -> !isOptional(call.name(), fact));
            case Action.Applies(var rule) -> rule.uses().stream();
            case Action.ForEach _ -> Stream.empty();
        };
    }

    private boolean isOptional(String specification, String fact) {
        return Option.option(others.opened().get(specification))
                     .flatMap(Result::option)
                     .filter(other -> other.optional()
                                           .contains(fact))
                     .isPresent();
    }

    private Refusal refusal(int line, String text) {
        return Refusal.refusal(Fault.NOT_ALWAYS_THERE, file, line, text);
    }
}
