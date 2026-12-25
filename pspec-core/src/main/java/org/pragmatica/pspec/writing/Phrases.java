package org.pragmatica.pspec.writing;

import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Text;


/// Writes values, types, expressions and conditions. What it does not know gives an empty text; the text is read again
/// afterwards, and that shows what is missing.
final class Phrases {
    private static final String BACKTICK = "`";

    /// A unit is in the plural in a model.
    private static final Map<String, String> ONE = Map.of("days",
                                                          "day",
                                                          "weeks",
                                                          "week",
                                                          "months",
                                                          "month",
                                                          "years",
                                                          "year",
                                                          "hours",
                                                          "hour",
                                                          "minutes",
                                                          "minute",
                                                          "seconds",
                                                          "second",
                                                          "characters",
                                                          "character");

    private static final List<String> AS_IT_IS = List.of("fact",
                                                         "named",
                                                         "formula",
                                                         "weekday",
                                                         "case",
                                                         "date",
                                                         "instant",
                                                         "time",
                                                         "unread");

    /// How tightly an operation holds together what it stands between.
    private enum Bond {
        COMPARED,
        ADDED,
        MULTIPLIED,
        SINGLE
    }

    private Phrases() {}

    static Fields fields(Value value) {
        return value instanceof Fields fields
               ? fields
               : Fields.NONE;
    }

    static Fields fields(Fields of, String key) {
        return of.get(key)
                 .map(Phrases::fields)
                 .or(Fields.NONE);
    }

    static Stream<Fields> items(Fields of, String key) {
        return of.items(key)
                 .stream()
                 .map(Phrases::fields);
    }

    static Stream<String> texts(Fields of, String key) {
        return of.items(key)
                 .stream()
                 .filter(Text.class::isInstance)
                 .map(Text.class::cast)
                 .map(Text::text);
    }

    static String text(Fields of, String key) {
        return of.text(key)
                 .or("");
    }

    static boolean isSaid(Fields of, String key) {
        return of.get(key)
                 .isPresent();
    }

    // ---- values and types
    static String value(Fields value) {
        if (isSaid(value, "number")) {
            return number(text(value, "number"), text(value, "unit"));
        }

        if (isSaid(value, "text")) {
            return "\"" + text(value, "text") + "\"";
        }

        return AS_IT_IS.stream()
                       .flatMap(key -> value.text(key)
                                            .stream())
                       .findFirst()
                       .orElse("");
    }

    private static String number(String number, String unit) {
        return unit.isEmpty() || unit.equals("%")
               ? number + unit
               : number + " " + (number.equals("1")
                                 ? ONE.getOrDefault(unit, unit)
                                 : unit);
    }

    /// `UTC` is the one zone that is written without quotes.
    private static String zone(Fields value) {
        return text(value, "text").equals("UTC")
               ? "UTC"
               : value(value);
    }

    static String type(Fields type) {
        if (isSaid(type, "fact")) {
            return text(type, "fact");
        }

        var name = text(type, "type");

        return isSaid(type, "zone")
               ? name + " in " + zone(fields(type, "zone"))
               : isSaid(type, "currency")
                 ? name + " in " + value(fields(type, "currency"))
                 : isSaid(type, "to")
                   ? name + " to " + value(fields(type, "to"))
                   : isSaid(type, "of")
                     ? name + " of " + type(fields(type, "of"))
                     : name;
    }

    // ---- conditions
    static String condition(Fields of, String key) {
        return items(of, key).map(Phrases::test)
                    .collect(Collectors.joining(" and "));
    }

    private static String test(Fields test) {
        var first = items(test, "args").map(Phrases::value).findFirst().orElse("");

        return switch (text(test, "op")) {
            case "is present", "is missing" -> first + " " + text(test, "op");
            case "is", "is not" -> first + " " + text(test, "op") + " " + texts(test, "cases").collect(Collectors.joining(" or "));
            default -> code(test);
        };
    }

    /// A time that something waits for.
    static String moment(Fields after) {
        var time = fields(after, "time");
        var isName = isSaid(time, "fact") || isSaid(time, "named");

        return (isName
                ? value(time)
                : code(time)) + (isSaid(after, "zone")
                                 ? " in " + zone(fields(after, "zone"))
                                 : "");
    }

    static String scope(Fields scope) {
        if (isSaid(scope, "each")) {
            return "each " + text(scope, "each") + " of " + text(scope, "of");
        }

        return isSaid(scope, "groupsOf")
               ? text(scope, "groupsOf") + (isSaid(scope, "inPlace")
                                            ? " in place"
                                            : "")
                + " grouped by " + texts(scope, "by").collect(Collectors.joining(", "))
               : "the " + text(scope, "the");
    }

    // ---- expressions
    static String code(Fields expression) {
        return BACKTICK + expression(expression) + BACKTICK;
    }

    private static String expression(Fields expression) {
        var operation = text(expression, "op");
        var operands = items(expression, "args").toList();

        return switch (operation) {
            case "" -> value(expression);
            case "min", "max" -> operation + operands.stream().map(Phrases::expression).collect(Collectors.joining(", ",
                                                                                                                   "(",
                                                                                                                   ")"));
            case "days between" -> operation + " " + operands.stream().map(Phrases::expression).collect(Collectors.joining(" and "));
            case "where" -> among(operands, Bond.SINGLE) + " where " + text(expression, "field") + " is over " + within(fields(expression,
                                                                                                                               "over"),
                                                                                                                        Bond.SINGLE);
            default -> operation.endsWith(" of")
                       ? operation + " " + among(operands, Bond.SINGLE) + (isSaid(expression, "zone")
                                                                           ? " in " + zone(fields(expression, "zone"))
                                                                           : "")
                       : between(operation, operands);
        };
    }

    private static String among(List<Fields> operands, Bond bond) {
        return operands.stream()
                       .map(operand -> within(operand, bond))
                       .collect(Collectors.joining(" "));
    }

    /// Operators work from left to right, so only what stands on the right needs parentheses at the same level. Two
    /// comparisons never stand side by side.
    private static String between(String operator, List<Fields> operands) {
        if (operands.size() != 2) {
            return "";
        }

        var bond = bond(operator);

        return within(operands.getFirst(),
                      bond == Bond.COMPARED
                      ? Bond.ADDED
                      : bond)
             + " " + operator
             + " " + within(operands.getLast(),
                            Bond.values() [bond.ordinal() + 1]);
    }

    private static String within(Fields operand, Bond least) {
        var text = expression(operand);

        return isSaid(operand, "op") && bondOf(operand).compareTo(least) < 0
               ? "(" + text + ")"
               : text;
    }

    /// `where` is written without parentheses only where nothing is around it.
    private static Bond bondOf(Fields expression) {
        return text(expression, "op").equals("where")
               ? Bond.MULTIPLIED
               : bond(text(expression, "op"));
    }

    private static Bond bond(String operator) {
        return switch (operator) {
            case "=", "!=", "<", ">", "<=", ">=" -> Bond.COMPARED;
            case "+", "-" -> Bond.ADDED;
            case "*", "/" -> Bond.MULTIPLIED;
            default -> Bond.SINGLE;
        };
    }
}
