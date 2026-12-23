package org.pragmatica.pspec.content;

import java.util.ArrayList;
import java.util.List;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.lang.utils.Causes;
import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Flag;
import org.pragmatica.pspec.content.Value.Items;
import org.pragmatica.pspec.content.Value.Text;


/// Reads JSON as far as a model uses it: objects, lists, strings, `true` and `false`. A number stands in a string there,
/// and what is not said is left out, so a bare number and `null` are mistakes. Each part reads from `at` on.
public final class JsonText {
    private static final int DEEPEST = 200;
    private static final String SPACE = " \t\r\n";

    /// What was read, and where the rest begins.
    private record Part(Value value, int at) {
        static Part part(Value value, int at) {
            return new Part(value, at);
        }

        String said() {
            return value instanceof Text(String text)
                   ? text
                   : "";
        }

        List<Field> fields() {
            return value instanceof Fields(List<Field> fields)
                   ? fields
                   : List.of();
        }
    }

    private final String text;

    private JsonText(String text) {
        this.text = text;
    }

    public static Result<Value> read(String text) {
        var json = new JsonText(text);

        return json.value(0, 0)
                   .flatMap(read -> json.skip(read.at()) == text.length()
                                    ? Result.success(read.value())
                                    : json.wrong(read.at(),
                                                 "there is something after the end"));
    }

    private Result<Part> value(int from, int depth) {
        int at = skip(from);

        if (depth > DEEPEST) {
            return wrong(at, "this is nested too deeply");
        }

        return switch (charAt(at)) {
            case '"' -> string(at);
            case '{' -> object(at, depth);
            case '[' -> list(at, depth);
            case 't' -> word(at, "true", true);
            case 'f' -> word(at, "false", false);
            case 'n' -> wrong(at, "what is not said is left out; there is no null");
            case '-', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9' -> wrong(at, "a number is written as a string");
            default -> wrong(at, "a value is missing");
        };
    }

    private Result<Part> word(int at, String word, boolean on) {
        return text.startsWith(word, at)
               ? Result.success(Part.part(Flag.flag(on), at + word.length()))
               : wrong(at, "a value is missing");
    }

    private Result<Part> list(int start, int depth) {
        var items = new ArrayList<Value>();
        int at = skip(start + 1);

        if (charAt(at) == ']') {
            return Result.success(Part.part(Items.items(items), at + 1));
        }

        while (true) {
            var item = value(at, depth + 1);

            if (item.isFailure()) {
                return item;
            }

            var read = item.unwrap();

            items.add(read.value());
            at = skip(read.at());
            if (charAt(at) == ']') {
                return Result.success(Part.part(Items.items(items), at + 1));
            }

            if (charAt(at) != ',') {
                return wrong(at, "`,` or `]` is missing");
            }

            at++;
        }
    }

    private Result<Part> object(int start, int depth) {
        var fields = new ArrayList<Field>();
        int at = skip(start + 1);

        if (charAt(at) == '}') {
            return Result.success(Part.part(Fields.NONE, at + 1));
        }

        while (true) {
            var field = field(skip(at), fields, depth);

            if (field.isFailure()) {
                return field;
            }

            var read = field.unwrap();

            fields.addAll(read.fields());
            at = skip(read.at());
            if (charAt(at) == '}') {
                return Result.success(Part.part(Fields.fields(fields), at + 1));
            }

            if (charAt(at) != ',') {
                return wrong(at, "`,` or `}` is missing");
            }

            at++;
        }
    }

    private Result<Part> field(int at, List<Field> before, int depth) {
        return string(at).flatMap(key -> before.stream()
                                               .anyMatch(field -> field.key()
                                                                       .equals(key.said()))
                                         ? wrong(at, "\"" + key.said() + "\" is already said above")
                                         : charAt(skip(key.at())) == ':'
                                           ? value(skip(key.at()) + 1, depth + 1).map(value -> Part.part(Fields.NONE.with(key.said(),
                                                                                                                          value.value()),
                                                                                                         value.at()))
                                           : wrong(skip(key.at()), "`:` is missing"));
    }

    private Result<Part> string(int start) {
        if (charAt(start) != '"') {
            return wrong(start, "a key in quotes is missing");
        }

        var result = new StringBuilder();
        int at = start + 1;

        while (charAt(at) != '"') {
            if (at >= text.length() || charAt(at) < ' ') {
                return wrong(at, "the string that began before has no closing quote");
            }

            if (charAt(at) != '\\') {
                result.append(charAt(at++));
                continue;
            }

            var escaped = escaped(at + 1);

            if (escaped.isEmpty()) {
                return wrong(at, "this escape does not exist");
            }

            result.append(escaped.unwrap());
            at += charAt(at + 1) == 'u'
                  ? 6
                  : 2;
        }

        return Result.success(Part.part(Text.text(result.toString()),
                                        at + 1));
    }

    private Option<Character> escaped(int at) {
        return switch (charAt(at)) {
            case '"', '\\', '/' -> Option.some(charAt(at));
            case 'b' -> Option.some('\b');
            case 'f' -> Option.some('\f');
            case 'n' -> Option.some('\n');
            case 'r' -> Option.some('\r');
            case 't' -> Option.some('\t');
            case 'u' -> text.substring(at + 1,
                                       Math.min(at + 5, text.length())).matches("[0-9a-fA-F]{4}")
                        ? Option.some((char) Integer.parseInt(text.substring(at + 1, at + 5), 16))
                        : Option.none();
            default -> Option.none();
        };
    }

    /// Zero behind the end; no JSON has that character outside a string.
    private char charAt(int at) {
        return at < text.length()
               ? text.charAt(at)
               : 0;
    }

    private int skip(int from) {
        int at = from;

        while (at < text.length() && SPACE.indexOf(text.charAt(at)) >= 0) {
            at++;
        }

        return at;
    }

    private <T> Result<T> wrong(int at, String what) {
        var before = text.substring(0,
                                    Math.min(at, text.length()));

        return Causes.cause("line " + (before.chars()
                                             .filter(c -> c == '\n')
                                             .count() + 1)
                           + ", column " + (before.length() - before.lastIndexOf('\n'))
                           + ": " + what).result();
    }
}
