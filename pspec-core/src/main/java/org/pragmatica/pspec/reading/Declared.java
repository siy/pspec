package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;

import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.reading.Node.Pair;
import org.pragmatica.lang.Option;


/// What one file declares for others to use: its facts and its calls.
record Declared(List<String> facts, Map<String, Call> calls) {
    static final String CHANGES = "changes ";
    static final Declared NOTHING = new Declared(List.of(), Map.of());

    static Declared declared(Node root) {
        var transactions = transactions(root);

        return new Declared(root.all("FactDecl").map(Declared::declaredName).toList(),
                            root.all("Leaf")
                                .map(leaf -> call(leaf, transactions))
                                .collect(Collectors.toMap(Call::name,
                                                          call -> call,
                                                          (first, _) -> first)));
    }

    /// Everything both declare; what this file declares wins, and declaring it twice is refused elsewhere.
    Map<String, Call> callsWith(Declared shared) {
        var all = new HashMap<>(shared.calls);

        all.putAll(calls);

        return Map.copyOf(all);
    }

    /// What stands after the name of a fact, on one line. What a reference stands for is said to people, and is no part of the
    /// type.
    static String declaredType(Node.Pair fact) {
        return fact.value()
                   .replaceAll("\\s+", " ")
                   .replaceFirst("^" + Kinds.REFERENCE + ",.*", Kinds.REFERENCE);
    }

    /// `optional note text` is a field `note` of type `text`.
    static String fieldType(Node field) {
        return field.text()
                    .replaceFirst("^(?:optional\\s+)?\\w+\\s+",
                                  "");
    }

    static boolean isOptionalField(Node field) {
        return field.text()
                    .matches("(?s)optional\\s.*");
    }

    static String declaredName(Node item) {
        return item.pair()
                   .key();
    }

    static String callName(Node leaf) {
        return leaf.parent()
                   .name() + "." + leaf.name();
    }

    static List<String> canDoWithout(Node leaf) {
        return leaf.children("LeafKey")
                   .stream()
                   .map(Node::pair)
                   .filter(pair -> pair.key()
                                       .equals("can do without"))
                   .flatMap(pair -> pair.list()
                                        .stream())
                   .toList();
    }

    private static Map<String, Inverse> transactions(Node root) {
        var result = new HashMap<String, Inverse>();

        root.all("Container")
            .forEach(container -> container.children("TransactionOf")
                                           .forEach(of -> of.pair()
                                                            .list()
                                                            .forEach(call -> result.put(call,
                                                                                        Inverse.OfTransaction.ofTransaction(container.name(),
                                                                                                                            transactionInverse(container))))));

        return result;
    }

    private static String transactionInverse(Node container) {
        return container.children("TransactionInverse")
                        .getFirst()
                        .pair()
                        .value();
    }

    private static Call call(Node leaf, Map<String, Inverse> transactions) {
        var name = callName(leaf);
        var keys = leaf.children("LeafKey")
                       .stream()
                       .map(Node::pair)
                       .collect(Collectors.toMap(Pair::key,
                                                 pair -> pair,
                                                 (first, _) -> first));

        return Call.call(name,
                         roots(list(keys, "takes")),
                         value(keys, "gives"),
                         list(keys, "can fail with"),
                         value(keys, "effect").filter(text -> text.startsWith(CHANGES)).isPresent(),
                         Option.option(transactions.get(name)).or(inverse(leaf.parent().name(),
                                                                          value(keys, "inverse"))),
                         Set.copyOf(list(keys, "replaces")),
                         Set.copyOf(list(keys, "restores")));
    }

    private static Inverse inverse(String container, Option<String> stated) {
        return stated.map(text -> statedInverse(container, text))
                     .or(Inverse.Absent.UNSTATED);
    }

    static Inverse statedInverse(String container, String text) {
        if (text.equals("cannot be undone")) {
            return Inverse.Absent.IMPOSSIBLE;
        }

        return Inverse.By.by(text.contains(".") || text.contains("-")
                             ? text
                             : container + "." + text);
    }

    private static Option<String> value(Map<String, Pair> keys, String key) {
        return Option.option(keys.get(key)).map(Pair::value);
    }

    private static List<String> list(Map<String, Pair> keys, String key) {
        return Option.option(keys.get(key))
                     .map(Pair::list)
                     .or(List.of());
    }

    private static Set<String> roots(List<String> paths) {
        return paths.stream()
                    .map(Node::rootOf)
                    .collect(Collectors.toSet());
    }
}
