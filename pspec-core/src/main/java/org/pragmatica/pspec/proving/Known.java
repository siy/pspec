package org.pragmatica.pspec.proving;

import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;


/// What a model says about its facts: their types, which rule works each out, and which are there once for each item of a
/// list. `listOf` has the list whose items a fact belongs to; lists that are collected from one repetition have the same.
record Known(Fields model,
             Map<String, Fields> facts,
             Map<String, Fields> named,
             Map<String, Fields> rules,
             Map<String, String> listOf) {
    /// Stands for the list of what a repetition inside a repetition gives, which is not looked at.
    static final String DEEPER = "?";

    static Known known(Fields model) {
        var facts = byName(model, "facts");

        return new Known(model, facts, byName(model, "namedValues"), rules(model), listOf(model, facts));
    }

    static Stream<Fields> each(Fields value, String key) {
        return value.items(key)
                    .stream()
                    .filter(Fields.class::isInstance)
                    .map(Fields.class::cast);
    }

    static Option<Fields> part(Fields value, String key) {
        return value.get(key)
                    .filter(Fields.class::isInstance)
                    .map(Fields.class::cast);
    }

    static String rootOf(String path) {
        return path.split("\\.", 2) [0];
    }

    private static Map<String, Fields> byName(Fields model, String key) {
        var found = new HashMap<String, Fields>();

        each(model, key).forEach(item -> found.put(item.text("name").or(""),
                                                   item));

        return Map.copyOf(found);
    }

    // ---- who gives what
    /// The rule behind each fact that nothing else gives. What a rule and a call both give is not said by the rule alone.
    private static Map<String, Fields> rules(Fields model) {
        var rules = byName(model, "rules");
        var calls = byName(model, "calls");
        var given = new HashMap<String, Set<String>>();

        steps(model).forEach(step -> {
            var does = step.text("does")
                           .or("");

            givenBy(does, rules, calls).forEach(fact -> given.computeIfAbsent(fact,
                                                                              _ -> new HashSet<>())
                                                             .add(does));
        });
        var alone = new HashMap<String, Fields>();

        given.forEach((fact, by) -> by.stream()
                                      .filter(_ -> by.size() == 1)
                                      .filter(rules::containsKey)
                                      .forEach(rule -> alone.put(fact,
                                                                 rules.get(rule))));

        return Map.copyOf(alone);
    }

    private static Stream<String> givenBy(String does, Map<String, Fields> rules, Map<String, Fields> calls) {
        return Stream.concat(Option.option(rules.get(does)).stream().flatMap(Known::gives),
                             Option.option(calls.get(does)).stream().flatMap(call -> call.text("gives")
                                                                                         .stream()));
    }

    /// The facts that a rule gives; one that does not say so has formulas named after them.
    private static Stream<String> gives(Fields rule) {
        return rule.text("gives")
                   .fold(() -> each(rule, "formulas").flatMap(formula -> formula.text("name")
                                                                                .stream()),
                         Stream::of);
    }

    /// With the steps inside repetitions.
    private static Stream<Fields> steps(Fields holder) {
        return each(holder, "steps").flatMap(step -> Stream.concat(Stream.of(step), steps(step)));
    }

    // ---- items
    private static Map<String, String> listOf(Fields model, Map<String, Fields> facts) {
        var lists = new HashMap<String, String>();
        var given = byName(model, "calls");
        var rules = byName(model, "rules");

        each(model, "steps").filter(step -> step.text("of")
                                                .isPresent())
            .forEach(loop -> {
                         var list = loop.text("of")
                                        .or("");
                         var root = lists.getOrDefault(list, list);

                         lists.put(list, root);
                         lists.put(loop.text("each").or(""),
                                   root);
                         loop.text("collectedAs")
                             .onPresent(collected -> lists.put(collected, root));
                         each(loop, "steps").flatMap(step -> step.text("does")
                                                                 .stream())
                             .flatMap(does -> givenBy(does, rules, given))
                             .forEach(fact -> lists.put(fact, root));
                     });
        each(model, "steps").flatMap(loop -> each(loop, "steps"))
            .filter(inner -> inner.text("of")
                                  .isPresent())
            .flatMap(inner -> Stream.concat(Stream.concat(inner.text("each").stream(),
                                                          inner.text("collectedAs").stream()),
                                            steps(inner).flatMap(step -> step.text("does")
                                                                             .stream())
                                                 .flatMap(does -> givenBy(does, rules, given))))
            .forEach(fact -> lists.put(fact, DEEPER));
        facts.values()
             .stream()
             .filter(fact -> fact.text("is")
                                 .equals(Option.some("list")))
             .forEach(fact -> fact.text("of")
                                  .filter(item -> !lists.containsKey(item))
                                  .onPresent(item -> {
                                                 var name = fact.text("name")
                                                                .or("");

                                                 lists.put(item,
                                                           lists.computeIfAbsent(name, _ -> name));
                                             }));

        return Map.copyOf(lists);
    }

    boolean isList(String fact) {
        return Option.option(facts.get(fact))
                     .flatMap(known -> known.text("is"))
                     .equals(Option.some("list"));
    }

    /// The list whose items this fact is there for.
    Option<String> itemOf(String path) {
        var root = rootOf(path);

        return Option.option(listOf.get(root)).filter(_ -> !isList(root));
    }

    /// A rule works it out, or works out the items of it.
    boolean isWorkedOut(String path) {
        var root = rootOf(path);

        return rules.containsKey(root) || isGivenByOneOfSeveralRules(root) || isList(root) && Option.option(facts.get(root))
                                                                                                    .flatMap(list -> list.text("of"))
                                                                                                    .filter(rules::containsKey)
                                                                                                    .isPresent();
    }

    /// Several rules give it, and no call. Then it has a value that one of them says, but which one is not looked at.
    boolean isGivenByOneOfSeveralRules(String path) {
        var root = rootOf(path);

        return ! rules.containsKey(root)
               && !isCalled(root)
               && each(model, "rules").flatMap(Known::gives)
                      .anyMatch(root::equals);
    }

    /// A call gives it, perhaps not alone.
    boolean isCalled(String path) {
        var root = rootOf(path);

        return each(model, "calls").anyMatch(call -> call.text("gives")
                                                         .equals(Option.some(root)));
    }

    // ---- types
    /// `{"type": ...}`, or the fact itself for a choice, a record or a list.
    Option<Fields> type(String path) {
        var parts = path.split("\\.");
        var type = plain(Fields.one("fact", parts[0]), 0);

        for (int i = 1; i < parts.length; i++) {
            var name = parts[i];

            type = type.flatMap(record -> Option.from(each(record, "fields").filter(field -> field.text("name")
                                                                                                  .equals(Option.some(name)))
                                                          .findFirst()))
                       .flatMap(field -> part(field, "type"))
                       .flatMap(field -> plain(field, 0));
        }

        return type;
    }

    /// Follows names; a circle of names has no end.
    private Option<Fields> plain(Fields type, int depth) {
        return type.text("fact")
                   .fold(() -> Option.some(type),
                         name -> Option.option(facts.get(name))
                                       .filter(_ -> depth < facts.size())
                                       .flatMap(fact -> part(fact, "type").fold(() -> Option.some(fact),
                                                                                next -> plain(next, depth + 1))));
    }

    // ---- what is said about facts
    /// The facts and fields that something is about.
    static Stream<String> mentioned(Value value) {
        return switch (value) {
            case Value.Items(List<Value> items) -> items.stream().flatMap(Known::mentioned);
            case Fields fields -> Stream.concat(fields.text("fact").stream(),
                                                fields.fields().stream().flatMap(field -> mentioned(field.value())));
            default -> Stream.empty();
        };
    }
}
