package org.pragmatica.pspec.content;

import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Flag;
import org.pragmatica.pspec.content.Value.Items;
import org.pragmatica.pspec.content.Value.Text;


/// Writes a value as JSON. What fits on a line stands on one line.
public final class Json {
    private static final int WIDTH = 110;
    private static final String STEP = "  ";

    private Json() {}

    public static String json(Value value) {
        return written(value, "") + "\n";
    }

    static String line(Value value) {
        return switch (value) {
            case Text(String text) -> quoted(text);
            case Flag(boolean on) -> String.valueOf(on);
            case Items(List<Value> items) -> items.stream().map(Json::line).collect(Collectors.joining(", ", "[", "]"));
            case Fields(List<Field> fields) -> fields.stream().map(field -> quoted(field.key())
                                                                           + ": " + line(field.value())).collect(Collectors.joining(", ",
                                                                                                                                    "{",
                                                                                                                                    "}"));
        };
    }

    private static String written(Value value, String indent) {
        var line = line(value);

        if (indent.length() + line.length() <= WIDTH) {
            return line;
        }

        var inner = indent + STEP;

        return switch (value) {
            case Text _, Flag _ -> line;
            case Items(List<Value> items) -> block("[",
                                                   items.stream().map(item -> written(item, inner)),
                                                   "]",
                                                   indent);
            case Fields(List<Field> fields) -> block("{",
                                                     fields.stream().map(field -> quoted(field.key())
                                                                                 + ": " + written(field.value(), inner)),
                                                     "}",
                                                     indent);
        };
    }

    private static String block(String open, Stream<String> parts, String close, String indent) {
        return parts.map(part -> indent + STEP + part)
                    .collect(Collectors.joining(",\n", open + "\n", "\n" + indent + close));
    }

    private static String quoted(String text) {
        return text.chars()
                   .mapToObj(Json::escaped)
                   .collect(Collectors.joining("", "\"", "\""));
    }

    private static String escaped(int c) {
        return switch (c) {
            case '"' -> "\\\"";
            case '\\' -> "\\\\";
            default -> c < ' '
                       ? String.format("\\u%04x", c)
                       : String.valueOf((char) c);
        };
    }
}
