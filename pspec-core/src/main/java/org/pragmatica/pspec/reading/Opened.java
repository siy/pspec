package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.function.Predicate;
import java.util.regex.MatchResult;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;


/// Another specification that a step runs. `call` is what it looks like from outside: it takes the facts it is given,
/// gives its output, fails as its Failures say, and is undone as its Undo says. `types` has what it declares, and `output` the
/// record that its Output puts together, if it does. It can do without what is `optional`.
record Opened(Call call,
              Process process,
              boolean draft,
              Map<String, String> types,
              Option<Node.Pair> output,
              Set<String> optional) {
    private static final Pattern FACT = Pattern.compile("\\b[A-Z]\\w*");

    static Opened opened(String name, Draft draft, Process process, boolean isDraft, Map<String, String> types) {
        var steps = withItems(process.order()).toList();
        var changes = steps.stream().anyMatch(step -> step.change()
                                                          .isPresent());

        return new Opened(Call.call(name,
                                    draft.known().asked(),
                                    draft.result().fact(),
                                    draft.failures().names(),
                                    changes,
                                    changes
                                    ? draft.inverse()
                                    : Inverse.Absent.UNSTATED,
                                    usedUp(process.order()),
                                    Set.of()),
                          process,
                          isDraft,
                          types,
                          Agreement.output(types, draft.result()),
                          draft.known().optional());
    }

    /// What it gives, as somebody has to know it who declares nothing about it.
    Option<Node.Pair> given() {
        return output.orElse(() -> call.gives()
                                       .flatMap(fact -> Option.option(types.get(fact)).map(type -> new Node.Pair(fact,
                                                                                                                 type))));
    }

    static Stream<Step> withItems(Order order) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step.action() instanceof Action.ForEach(_, _, _, Order items)
                                     ? Stream.concat(Stream.of(step),
                                                     items.steps().stream())
                                     : Stream.of(step));
    }

    /// The facts it was given and takes out of place.
    private static Set<String> usedUp(Order order) {
        var own = withItems(order).flatMap(step -> step.gives()
                                                       .stream()).collect(Collectors.toSet());

        return used(order, _ -> true).filter(fact -> !own.contains(fact))
                   .collect(Collectors.toSet());
    }

    /// A step, or one of a `For each`, and a fact that nobody can use up after it.
    record UsedUp(Step step, String fact) {
        static UsedUp usedUp(Step step, String fact) {
            return new UsedUp(step, fact);
        }
    }

    /// What `step` takes out of place. A specification may give what it has used up itself: its number is still worth
    /// knowing. A `For each` uses up its list with the items, and what it collects with the parts.
    static Stream<UsedUp> usedUpBy(Step step) {
        return switch (step.action()) {
            case Action.ForEach each -> each.steps().steps().stream().flatMap(Opened::usedUpBy).flatMap(one -> inList(one.fact(),
                                                                                                                      each,
                                                                                                                      step).map(fact -> UsedUp.usedUp(one.step(),
                                                                                                                                                      fact)));
            case Action.Runs(Call call, Process inner) -> Stream.concat(call.replaces().stream(),
                                                                        inner.order().steps().stream().flatMap(Opened::usedUpBy).map(UsedUp::fact).filter(step.gives()::contains)).map(fact -> UsedUp.usedUp(step,
                                                                                                                                                                                                             fact));
            case Action.Calls _, Action.Applies _ -> replacedBy(step).map(fact -> UsedUp.usedUp(step, fact));
        };
    }

    private static Stream<String> inList(String fact, Action.ForEach each, Step loop) {
        return fact.equals(each.item())
               ? Stream.of(each.list())
               : fact.equals(each.element())
                 ? loop.gives()
                       .stream()
                 : Stream.of(fact);
    }

    /// The facts that it uses up on some ways through and leaves in place on others.
    Set<String> sometimesUsedUp() {
        return used(process.order(),
                    step -> step.when()
                                .isPresent() || step.fallback() || step.instead()
                                                                       .isPresent()).filter(call.replaces()::contains)
                   .collect(Collectors.toSet());
    }

    /// The facts that the steps in question use up. An item that is used up is one of its list.
    private static Stream<String> used(Order order, Predicate<Step> isInQuestion) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step.action() instanceof Action.ForEach(String item, String list, _, Order items)
                                     ? used(items, isInQuestion).map(fact -> fact.equals(item)
                                                                             ? list
                                                                             : fact)
                                     : isInQuestion.test(step)
                                       ? replacedBy(step)
                                       : Stream.<String> empty());
    }

    private static Stream<String> replacedBy(Step step) {
        return step.change()
                   .stream()
                   .flatMap(call -> call.replaces()
                                        .stream());
    }

    /// The facts that go in or out, and those in their types, that `others` declares as something else.
    List<String> declaredOtherwise(Map<String, String> others) {
        var open = new HashSet<>(call.takes());
        var seen = new HashMap<String, Boolean>();

        call.gives().onPresent(open::add);
        output.onPresent(record -> FACT.matcher(record.value())
                                       .results()
                                       .map(MatchResult::group)
                                       .forEach(open::add));
        while (!open.isEmpty()) {
            var name = open.iterator().next();
            var here = Option.option(types.get(name));
            var there = Option.option(others.get(name));

            open.remove(name);
            seen.put(name,
                     here.isPresent() && there.isPresent() && !here.equals(there));
            Stream.concat(here.stream(),
                          there.stream())
                  .flatMap(type -> FACT.matcher(type).results())
                  .map(MatchResult::group)
                  .filter(fact -> !seen.containsKey(fact))
                  .forEach(open::add);
        }

        return seen.entrySet()
                   .stream()
                   .filter(Map.Entry::getValue)
                   .map(Map.Entry::getKey)
                   .sorted()
                   .toList();
    }
}
