package org.pragmatica.pspec.tree;

import java.util.LinkedHashMap;
import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Text;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.tree.Canvas.Item;

import static org.pragmatica.pspec.tree.Words.words;


/// Draws the states of a thing: what can happen in each, and where that leads.
record StateTree(Canvas canvas, List<Fields> transitions) {
    static StateTree stateTree(Canvas canvas, List<Fields> transitions) {
        return new StateTree(canvas, transitions);
    }

    static String draw(Spec spec) {
        var canvas = Canvas.canvas(spec.title() + (spec.draft()
                                                   ? "  (draft)"
                                                   : ""));
        var tree = stateTree(canvas,
                             fields(spec.content().items("transitions")));

        canvas.items(texts(spec.content().items("states")).map(tree::state).toList(),
                     "");

        return canvas.text();
    }

    private static List<Fields> fields(List<Value> items) {
        return items.stream()
                    .filter(Fields.class::isInstance)
                    .map(Fields.class::cast)
                    .toList();
    }

    private static Stream<String> texts(List<Value> items) {
        return items.stream()
                    .filter(Text.class::isInstance)
                    .map(Text.class::cast)
                    .map(Text::text);
    }

    private Item state(String name) {
        var happens = transitions.stream()
                                 .filter(transition -> text(transition, "from").equals(name))
                                 .collect(Collectors.groupingBy(StateTree::what,
                                                                LinkedHashMap::new,
                                                                Collectors.toList()));

        return headed(words(name) + (happens.isEmpty()
                                     ? "  (the end)"
                                     : ""),
                      happens.entrySet().stream().map(entry -> happens(entry.getKey(), entry.getValue())).toList());
    }

    /// Several results have a line each.
    private Item happens(String what, List<Fields> results) {
        var first = results.getFirst();

        return results.size() == 1 && first.items("when")
                                           .isEmpty()
               ? headed(what + leads(first), List.of())
               : headed(what,
                        results.stream().map(result -> headed(result(result) + leads(result), List.of())).toList());
    }

    private Item headed(String text, List<Item> below) {
        return (prefix, last) -> {
            int row = canvas.line(prefix, last, text, List.of());

            canvas.items(below,
                         prefix + (last
                                   ? "   "
                                   : "│  "));

            return row;
        };
    }

    // ---- words
    private static String what(Fields transition) {
        var name = words(text(transition, "name").replace('-', ' '));

        return inside(transition, "after").map(after -> "after " + moment(after) + ": " + name)
                     .or(name);
    }

    private static String moment(Fields after) {
        return inside(after, "time").map(StateTree::plain)
                     .or("") + inside(after, "zone").map(zone -> " in " + plain(zone))
                                     .or("");
    }

    /// A name is read as words, and an expression as it is written.
    private static String plain(Fields value) {
        return Stream.of("fact", "named")
                     .flatMap(key -> value.text(key)
                                          .stream())
                     .map(Words::words)
                     .findFirst()
                     .orElseGet(() -> Option.from(Stream.of("source", "text")
                                                        .flatMap(key -> value.text(key)
                                                                             .stream())
                                                        .findFirst()).or(""));
    }

    private static String result(Fields transition) {
        return fields(transition.items("when")).stream()
                     .map(test -> words(text(test, "source")))
                     .collect(Collectors.joining(" and "));
    }

    private static String leads(Fields transition) {
        var to = text(transition, "to");

        return "  → " + (to.equals(text(transition, "from"))
                         ? "stays "
                         : "") + words(to);
    }

    private static Option<Fields> inside(Fields of, String key) {
        return of.get(key)
                 .filter(Fields.class::isInstance)
                 .map(Fields.class::cast);
    }

    private static String text(Fields of, String key) {
        return of.text(key)
                 .or("");
    }
}
