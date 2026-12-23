package org.pragmatica.pspec.content;

import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Flag;
import org.pragmatica.pspec.content.Value.Items;
import org.pragmatica.pspec.content.Value.Text;


/// A value in words, close to the way a specification writes it.
final class Shown {
    private static final Set<String> BARE = Set.of("fact",
                                                   "named",
                                                   "case",
                                                   "date",
                                                   "instant",
                                                   "time",
                                                   "weekday",
                                                   "formula",
                                                   "unread",
                                                   "type",
                                                   "mode",
                                                   "list",
                                                   "check",
                                                   "name",
                                                   "value");

    private Shown() {}

    static String shown(Value value) {
        return switch (value) {
            case Text(String text) -> text;
            case Flag(boolean on) -> on
                                     ? "yes"
                                     : "no";
            case Items(List<Value> items) -> items.isEmpty()
                                             ? "none"
                                             : items.stream().map(Shown::shown).collect(Collectors.joining(", "));
            case Fields fields -> shown(fields);
        };
    }

    private static String shown(Fields fields) {
        return fields.text("source")
                     .orElse(() -> number(fields))
                     .orElse(() -> row(fields))
                     .or(() -> joined(fields));
    }

    private static Option<String> number(Fields fields) {
        return fields.text("number")
                     .map(number -> number + fields.text("unit")
                                                   .map(unit -> unit.equals("%")
                                                                ? unit
                                                                : " " + unit)
                                                   .or(""));
    }

    /// `BuyerKind business, VatNumberStatus valid -> rate 0%`.
    private static Option<String> row(Fields fields) {
        return Option.all(fields.get("when"),
                          fields.get("then"))
                     .map((when, then) -> cells(when) + " -> " + cells(then));
    }

    private static String cells(Value cells) {
        return cells instanceof Fields fields
               ? fields.fields()
                       .stream()
                       .map(Shown::shown)
                       .collect(Collectors.joining(", "))
               : shown(cells);
    }

    private static String joined(Fields fields) {
        return fields.fields()
                     .stream()
                     .filter(field -> !Meaning.informs(field))
                     .map(Shown::shown)
                     .collect(Collectors.joining(" "));
    }

    private static String shown(Field field) {
        return switch (field.value()) {
            case Flag(boolean on) when on -> field.key();
            case Text(String text) when field.key().equals("text") -> "\"" + text + "\"";
            case Text(String text) when field.key().equals("failsWith") -> "fails with " + text;
            case Items items when field.key().equals("record") -> "(" + shown(items) + ")";
            default -> (BARE.contains(field.key())
                        ? ""
                        : field.key() + " ") + shown(field.value());
        };
    }
}
