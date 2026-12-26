package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What a step uses must be there whenever the step runs, and what the output uses, unless it says `optional`. Only what
/// is certain is refused: that one answer to one question leaves the fact out, whatever the answers to the others are. Different facts
/// may depend on each other in ways that nothing here says. `unsure` has the invariants that ask whether something is
/// there, or are asked only under a condition.
record Supplied(String file,
                Draft draft,
                Names names,
                Others others,
                Map<String, Set<String>> spared,
                Set<String> unsure,
                Set<String> absent) {
    private static final Pattern THERE = Pattern.compile("([A-Z]\\w*) is (present|missing|not present|not missing)");

    /// `roots` are this specification and what it shares.
    static Supplied supplied(String file, List<Node> roots, Draft draft, Names names, Others others) {
        return new Supplied(file,
                            draft,
                            names,
                            others,
                            roots.stream()
                                 .flatMap(root -> root.all("Leaf"))
                                 .collect(Collectors.toMap(Declared::callName,
                                                           Supplied::spared,
                                                           (_, own) -> own)),
                            invariants(roots).filter(group -> pairs(group).anyMatch(Supplied::isUnsure))
                                      .map(group -> group.getFirst()
                                                         .text())
                                      .collect(Collectors.toSet()),
                            absent(draft, roots));
    }

    private static Set<String> spared(Node leaf) {
        return Declared.canDoWithout(leaf)
                       .stream()
                       .filter(name -> !name.contains("."))
                       .collect(Collectors.toSet());
    }

    static Stream<List<Node>> invariants(List<Node> roots) {
        return roots.stream()
                    .flatMap(root -> root.all("Invariants"))
                    .flatMap(section -> Invariants.grouped(section.children()).stream());
    }

    static Stream<Node.Pair> pairs(List<Node> group) {
        return group.stream()
                    .filter(node -> node.kind()
                                        .equals("InvKey"))
                    .map(Node::pair);
    }

    private static boolean isUnsure(Node.Pair pair) {
        return pair.key()
                   .equals("when") || THERE.matcher(pair.value()).find();
    }

    /// The input that may be missing: what is optional, and not demanded by an invariant that always holds.
    static Set<String> absent(Draft draft, List<Node> roots) {
        var absent = new HashSet<>(draft.known().optional());

        invariants(roots).filter(group -> pairs(group).noneMatch(pair -> pair.key()
                                                                             .equals("when")))
                  .flatMap(Supplied::pairs)
                  .filter(pair -> pair.key()
                                      .equals("must hold"))
                  .flatMap(pair -> Stream.of(pair.value().split(" and ")))
                  .map(String::strip)
                  .map(THERE::matcher)
                  .filter(Matcher::matches)
                  .filter(there -> Set.of("present", "not missing").contains(there.group(2)))
                  .forEach(there -> absent.remove(there.group(1)));

        return Set.copyOf(absent);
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
        return used(step).filter(fact -> absent.contains(fact) || isFromSteps(fact, around))
                   .flatMap(fact -> Ways.ways(around, names, absent)
                                        .missing(fact,
                                                 Option.some(step))
                                        .stream()
                                        .map(when -> Map.entry(fact,
                                                               refusal(draft.line(step.name()),
                                                                       "step " + step.name()
                                                                      + " uses " + fact
                                                                      + ", " + why(step, fact, when)))));
    }

    private String why(Step step, String fact, String when) {
        return absent.contains(fact)
               ? "which the input may leave out; let this step run only when it is there" + (step.action() instanceof Action.Calls(var call) && call.takes()
                                                                                                                                                    .contains(fact)
                                                                                             ? ", or say of " + call.name()
                                                                                              + " that it can do without"
                                                                                             : "")
               : "which no step gives " + when
                + "; let a step give it then too, or run this one only when it is there" + (step.action() instanceof Action.Calls(var call)
                                                                                            ? call.takes()
                                                                                                  .contains(fact)
                                                                                              ? ", or say of " + call.name()
                                                                                               + " that it can do without"
                                                                                              : ", or let " + call.name()
                                                                                               + " take it and say that it can do without"
                                                                                            : "");
    }

    private Stream<Map.Entry<String, Refusal>> missingInOutput(List<Step> steps) {
        var result = draft.result();

        return Stream.concat(result.uses().stream().flatMap(use -> missingInField(use, steps)),
                             result.fact()
                                   .stream()
                                   .flatMap(fact -> missing(fact, steps).map(why -> entry(fact,
                                                                                          result.line(),
                                                                                          "the output is " + fact
                                                                                         + ", " + why
                                                                                         + "; the caller must always get it"))));
    }

    private Stream<Map.Entry<String, Refusal>> missingInField(Draft.Named use, List<Step> steps) {
        return use.optional()
               ? isAlwaysThere(use.name(), steps) && names.mayMiss(use.path())
                                                          .isEmpty()
                 ? Stream.of(entry(use.name(),
                                   use.line(),
                                   "the output says that " + use.name()
                                  + " may be missing, and it is always there; leave `optional` out"))
                 : Stream.empty()
               : missing(use.name(), steps).map(why -> entry(use.name(),
                                                             use.line(),
                                                             "the output uses " + use.name()
                                                            + ", " + why
                                                            + "; let it be there every time, or say `, optional` after it"));
    }

    private Map.Entry<String, Refusal> entry(String fact, int line, String text) {
        return Map.entry(fact, refusal(line, text));
    }

    /// Why it may be missing at the end, if that is certain.
    private Stream<String> missing(String fact, List<Step> steps) {
        return absent.contains(fact)
               ? Stream.of("which the input may leave out")
               : isFromSteps(fact, steps)
                 ? Ways.ways(steps, names, absent)
                       .missing(fact,
                                Option.none())
                       .stream()
                       .map(when -> "which no step gives " + when)
                 : Stream.empty();
    }

    private boolean isAlwaysThere(String fact, List<Step> steps) {
        boolean isKnown = draft.known().given().contains(fact) || draft.known().named().contains(fact);

        return isKnown
               ? !absent.contains(fact)
               : steps.stream()
                      .filter(step -> step.gives()
                                          .contains(fact))
                      .anyMatch(step -> step.when()
                                            .isEmpty()
                                        && !step.fallback()
                                        && step.instead()
                                               .isEmpty());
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
        step.call().map(Call::takes).onPresent(free::addAll);

        return step.uses()
                   .stream()
                   .filter(fact -> !free.contains(fact));
    }

    /// Another specification may do without what is optional in its input.
    private Stream<String> byAction(Action action) {
        return switch (action) {
            case Action.Calls(var call) -> call.takes().stream().filter(fact -> !spared.getOrDefault(call.name(),
                                                                                                     Set.of())
                                                                                       .contains(fact));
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
