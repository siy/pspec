package org.pragmatica.pspec.content;

import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;


/// Adds to a specification what it uses of a guarantees file, so that nobody needs the second file to understand it.
public final class Sharing {
    private static final List<String> SHARED = List.of("facts", "calls", "transactions", "guarantees");
    /// Names the guarantees file that an item comes from.
    static final String DECLARED_IN = "declaredIn";

    private Sharing() {}

    public static boolean isShared(Fields item) {
        return item.text(DECLARED_IN)
                   .isPresent();
    }

    /// Everything mentioned, and everything that mentions in turn.
    public static Fields withShared(Fields own, Fields guarantees) {
        var name = own.get("about")
                      .filter(Fields.class::isInstance)
                      .map(Fields.class::cast)
                      .flatMap(about -> about.text("guarantees"))
                      .or("");
        var shared = marked(name, guarantees);
        var all = own;
        var more = mentioned(all, shared);

        while (!more.isEmpty()) {
            all = added(all, more);
            more = mentioned(all, shared);
        }

        return all;
    }

    private static Fields marked(String name, Fields shared) {
        return SHARED.stream().reduce(Fields.NONE,
                                      (all, key) -> all.withItems(key,
                                                                  items(shared).filter(item -> item.key()
                                                                                                   .equals(key))
                                                                       .map(item -> item.value()
                                                                                        .with(DECLARED_IN, name))
                                                                       .toList()),
                                      (one, _) -> one);
    }

    private record Item(String key, Fields value) {
        static Item item(String key, Fields value) {
            return new Item(key, value);
        }

        String name() {
            return value.text("name")
                        .or("");
        }
    }

    private static Stream<Item> items(Fields content) {
        return SHARED.stream().flatMap(key -> content.items(key)
                                                     .stream()
                                                     .filter(Fields.class::isInstance)
                                                     .map(item -> Item.item(key,
                                                                            (Fields) item)));
    }

    private static List<Item> mentioned(Fields content, Fields shared) {
        var there = items(content).map(item -> item.key() + " " + item.name()).collect(Collectors.toSet());
        var words = content.texts().flatMap(Sharing::names).collect(Collectors.toCollection(HashSet::new));

        return items(shared).filter(item -> !there.contains(item.key() + " " + item.name()) && isMentioned(item, words))
                    .toList();
    }

    /// A transaction is used when one of its calls is, and nothing names it.
    private static boolean isMentioned(Item item, Set<String> words) {
        return words.contains(item.name()) || item.key()
                                                  .equals("transactions") && item.value()
                                                                                 .items("of")
                                                                                 .stream()
                                                                                 .flatMap(Value::texts)
                                                                                 .anyMatch(words::contains);
    }

    /// `Seat.number` mentions both `Seat.number`, which may be a call, and `Seat`.
    private static Stream<String> names(String text) {
        return Stream.of(text, text.split("\\.", 2) [0]);
    }

    private static Fields added(Fields content, List<Item> more) {
        return SHARED.stream().reduce(content,
                                      (all, key) -> added(all,
                                                          key,
                                                          more.stream()
                                                              .filter(item -> item.key()
                                                                                  .equals(key))
                                                              .map(Item::value)
                                                              .toList()),
                                      (one, _) -> one);
    }

    private static Fields added(Fields content, String key, List<Fields> more) {
        if (more.isEmpty()) {
            return content;
        }

        var items = Value.Items.items(Stream.concat(content.items(key).stream(),
                                                    more.stream()).toList());

        return content.get(key)
                      .isEmpty()
               ? content.with(key, items)
               : Fields.fields(content.fields()
                                      .stream()
                                      .map(field -> field.key()
                                                         .equals(key)
                                                    ? Field.field(key, items)
                                                    : field)
                                      .toList());
    }
}
