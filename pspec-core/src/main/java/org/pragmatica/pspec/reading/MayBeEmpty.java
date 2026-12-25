package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.regex.Pattern;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// An empty list has no smallest and no largest item. So `min of` and `max of` are used only where the list has an item for
/// certain: by the input, by an invariant, by the condition of the step, or because it is collected from such a list.
record MayBeEmpty(String file, Node root, Draft draft, Process process) {
    private static final Pattern EXTREME = Pattern.compile("^(min|max) of ");
    private static final Pattern AT_LEAST_ONE = Pattern.compile("\\bat least (?:one|[1-9]\\d*)\\b");
    private static final String BECOMES = "becomes ";

    /// A step, and the `For each` that it stands in.
    private record Placed(Step step, Option<Step> loop, Order order) {
        static Placed placed(Step step, Option<Step> loop, Order order) {
            return new Placed(step, loop, order);
        }

        boolean applies(String rule) {
            return step.action() instanceof Action.Applies(var applied) && applied.name()
                                                                                  .equals(rule);
        }
    }

    static MayBeEmpty mayBeEmpty(String file, Node root, Draft draft, Process process) {
        return new MayBeEmpty(file, root, draft, process);
    }

    List<Refusal> refusals() {
        return root.all("Agg")
                   .filter(node -> EXTREME.matcher(node.text()).find())
                   .filter(node -> prefixes(path(node)).noneMatch(list -> isFilled(list) || isFilledAt(node, list)))
                   .map(this::refusal)
                   .toList();
    }

    private static String path(Node extreme) {
        return extreme.children("Path")
                      .getFirst()
                      .text();
    }

    /// `Order.lines.price` is about `Order.lines`.
    private static Stream<String> prefixes(String path) {
        var parts = List.of(path.split("\\."));

        return IntStream.rangeClosed(1,
                                     parts.size())
                        .mapToObj(end -> String.join(".",
                                                     parts.subList(0, end)));
    }

    // ---- everywhere
    private boolean isFilled(String list) {
        return comesInFilled(list) || invariants().anyMatch(invariant -> isKept(invariant, list)) || isCollectedFromFilled(list);
    }

    private boolean comesInFilled(String list) {
        return fields(list).flatMap(field -> field.children("Constraint")
                                                  .stream())
                     .anyMatch(limit -> AT_LEAST_ONE.matcher(limit.text()).find());
    }

    private Stream<Node> fields(String fact) {
        return root.all("FieldDecl")
                   .filter(field -> field.text()
                                         .substring(field.text().lastIndexOf(BECOMES) + BECOMES.length())
                                         .strip()
                                         .equals(fact));
    }

    /// One that fails with a failure is asked only before some steps, so it does not count here.
    private static boolean isKept(List<Node> invariant, String list) {
        return value(invariant, "when").isEmpty()
               && value(invariant, "for").isEmpty()
               && value(invariant, "else").filter(text -> text.startsWith("fails with"))
                       .isEmpty()
               && says(value(invariant, "must hold"), list);
    }

    private Stream<List<Node>> invariants() {
        return root.all("Invariants")
                   .flatMap(section -> Invariants.grouped(section.children()).stream());
    }

    private static Option<String> value(List<Node> keys, String key) {
        return Option.from(keys.stream()
                               .filter(node -> node.kind()
                                                   .equals("InvKey"))
                               .map(Node::pair)
                               .filter(pair -> pair.key()
                                                   .equals(key))
                               .map(Node.Pair::value)
                               .findFirst());
    }

    /// When several steps give what is collected, one of them is meant to run for each item.
    private boolean isCollectedFromFilled(String list) {
        return process.order()
                      .steps()
                      .stream()
                      .filter(loop -> loop.gives()
                                          .contains(list))
                      .anyMatch(loop -> loop.action() instanceof Action.ForEach each
                                        && isGivenForEachItem(each)
                                        && isFilled(each.list()));
    }

    private static boolean isGivenForEachItem(Action.ForEach each) {
        var givers = each.steps().steps().stream().filter(step -> step.gives()
                                                                      .contains(each.element())).toList();

        return givers.size() > 1 || givers.stream()
                                          .allMatch(step -> step.when()
                                                                .isEmpty() && step.instead()
                                                                                  .isEmpty());
    }

    // ---- where it is used
    private boolean isFilledAt(Node extreme, String list) {
        return above(extreme, "Rule").map(rule -> isFilledFor(rule.name(),
                                                              list))
                    .orElse(() -> above(extreme, "InvKey").map(key -> says(value(invariantOf(key),
                                                                                 "when"),
                                                                           list) || says(value(invariantOf(key),
                                                                                               "must hold"),
                                                                                         list)))
                    .orElse(() -> above(extreme, "StepKey").map(key -> says(Option.some(key.pair().value()),
                                                                            list)))
                    .or(false);
    }

    private static Option<Node> above(Node node, String kind) {
        var at = node;

        while (!at.kind().equals("Document")) {
            if (at.kind().equals(kind)) {
                return Option.some(at);
            }

            at = at.parent();
        }

        return Option.none();
    }

    private List<Node> invariantOf(Node key) {
        return invariants().filter(group -> group.contains(key))
                         .findFirst()
                         .orElse(List.of());
    }

    /// Every step that applies the rule runs only when there is an item.
    private boolean isFilledFor(String rule, String list) {
        var applying = placed(process.order(), Option.none()).filter(one -> one.applies(rule)).toList();

        return ! applying.isEmpty() && applying.stream()
                                               .allMatch(one -> isFilledBefore(one, list));
    }

    private boolean isFilledBefore(Placed one, String list) {
        return Stream.concat(Stream.of(one.step()),
                             one.loop().stream())
                     .anyMatch(step -> says(step.when().map(Condition::text),
                                            list)) || Stream.concat(Stream.of(one.step()),
                                                                    one.order()
                                                                       .steps()
                                                                       .stream()
                                                                       .filter(step -> step.when()
                                                                                           .isEmpty() && one.order()
                                                                                                            .isBefore(step,
                                                                                                                      one.step())))
                                                            .flatMap(step -> step.checks()
                                                                                 .stream())
                                                            .anyMatch(check -> invariants().filter(group -> group.getFirst()
                                                                                                                 .text()
                                                                                                                 .equals(check.name()))
                                                                                         .anyMatch(group -> value(group,
                                                                                                                  "when").isEmpty() && says(value(group,
                                                                                                                                                  "must hold"),
                                                                                                                                            list)));
    }

    private static Stream<Placed> placed(Order order, Option<Step> loop) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step.action() instanceof Action.ForEach each
                                     ? placed(each.steps(),
                                              Option.some(step))
                                     : Stream.of(Placed.placed(step, loop, order)));
    }

    /// `count of Bids > 0`, or any other way to say that there is one.
    private static boolean says(Option<String> condition, String list) {
        var count = "count of " + Pattern.quote(list) + "(?:\\.\\w+)*";

        return condition.map(text -> text.replaceAll("\\s+", " "))
                        .filter(text -> Pattern.compile("` ?(?:" + count
                                                       + " ?(?:> ?\\d+|(?:>=|=) ?[1-9]\\d*|!= ?0)|(?:\\d+ ?<|[1-9]\\d* ?(?:<=|=)|0 ?!=) ?" + count
                                                       + ") ?`")
                                               .matcher(text)
                                               .find())
                        .isPresent();
    }

    // ---- what is said
    private Refusal refusal(Node extreme) {
        var parts = path(extreme).split("\\.");
        var list = prefixes(path(extreme)).filter(prefix -> fields(prefix).findAny()
                                                                  .isPresent()).findFirst();
        var name = list.orElse(parts[0]);

        return Refusal.refusal(Fault.MAY_BE_EMPTY,
                               file,
                               extreme.line(),
                               "`" + extreme.text()
                              + "` has no value when " + name
                              + " is empty; " + (list.isPresent()
                                                 ? "say `at least one` where it comes in, or "
                                                 : "")
                              + "let an invariant say that `count of " + name
                              + " > 0`, or use it only in a step that `runs when` that is so");
    }
}
