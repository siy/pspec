package org.pragmatica.pspec.content;

import java.math.BigDecimal;
import java.util.Comparator;
import java.util.List;
import java.util.Set;

import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Flag;
import org.pragmatica.pspec.content.Value.Items;
import org.pragmatica.pspec.content.Value.Text;


/// A value reduced to what it means, so that equal values mean the same: without what only informs a person, with one
/// spelling of a number, and with one order wherever the order says nothing.
final class Meaning {
    private static final Set<String> INFORMS = Set.of("driver",
                                                      "basis",
                                                      "meaning",
                                                      "changes",
                                                      "remark",
                                                      "toldBy",
                                                      "source",
                                                      Sharing.DECLARED_IN);

    private static final Set<String> ORDERED = Set.of("args", "undo", "list", "record", Comparison.ROWS_IN_ORDER);

    private Meaning() {}

    static Value meaning(Value value) {
        return meaning("", value);
    }

    static boolean informs(Field field) {
        return field.value() instanceof Text && INFORMS.contains(field.key());
    }

    static boolean isOrdered(String key) {
        return ORDERED.contains(key);
    }

    static Value meaning(String key, Value value) {
        return switch (value) {
            case Text(String text) -> Text.text(key.equals("number")
                                                ? number(text)
                                                : text);
            case Flag _ -> value;
            case Items(List<Value> items) -> Items.items(items(key, items));
            case Fields(List<Field> fields) -> Fields.fields(fields.stream().filter(field -> !informs(field)).map(field -> Field.field(field.key(),
                                                                                                                                       meaning(field.key(),
                                                                                                                                               field.value()))).sorted(Comparator.comparing(Field::key)).toList());
        };
    }

    private static List<Value> items(String key, List<Value> items) {
        var meant = items.stream().map(Meaning::meaning);

        return isOrdered(key)
               ? meant.toList()
               : meant.sorted(Comparator.comparing(Json::line))
                      .toList();
    }

    private static String number(String text) {
        return Result.lift(() -> new BigDecimal(text).stripTrailingZeros()
                                                     .toPlainString()).or(text);
    }
}
