package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;


/// The type that an expression has, from the types of what it uses. `formulas` has the types of the other formulas of the
/// same rule.
record Calculation(Kinds kinds, Map<String, Option<String>> formulas) {
    private static final String WHOLE = "whole number";
    private static final String DECIMAL = "decimal number";
    private static final String RATE = "rate";
    private static final String DATE = "date";
    private static final String DURATION = "duration";
    private static final String YES_NO = "yes or no";
    private static final String WEEKDAY = "weekday";
    private static final Set<String> NUMBERS = Set.of(WHOLE, DECIMAL, RATE);
    private static final Set<String> WORDS = Set.of("text", "currency", "zone");
    private static final Set<String> SAME = Set.of("=", "!=");
    private static final Set<String> ORDER = Set.of("<", ">", "<=", ">=");
    private static final Set<String> ADVISED = Set.of("min of", "max of", "sum of", "any of", "all of");
    private static final Set<String> CLOCK_UNITS = Set.of("hours", "minutes", "seconds");

    /// `type` is empty when it cannot be known, or when something is wrong already.
    record Typed(Option<String> type, List<String> faults) {
        private static final Typed UNKNOWN = new Typed(Option.none(), List.of());

        static Typed typed(Option<String> type, List<String> faults) {
            return new Typed(type, faults);
        }

        static Typed of(String type) {
            return typed(Option.some(type), List.of());
        }

        static Typed wrong(String fault) {
            return typed(Option.none(), List.of(fault));
        }
    }

    private interface Operation {
        Typed of(String left, String right);
    }

    static Calculation calculation(Kinds kinds, Map<String, Option<String>> formulas) {
        return new Calculation(kinds, formulas);
    }

    Typed typed(Fields value) {
        return value.text("op")
                    .fold(() -> written(value),
                          operator -> operation(operator, value));
    }

    // ---- what stands by itself
    private Typed written(Fields value) {
        return Stream.of(value.text("fact").map(kinds::of),
                         value.text("named").map(kinds::ofNamed),
                         value.text("formula").map(name -> Option.option(formulas.get(name)).flatMap(type -> type)))
                     .flatMap(Option::stream)
                     .findFirst()
                     .map(type -> Typed.typed(type,
                                              List.of()))
                     .orElseGet(() -> literal(value));
    }

    private static Typed literal(Fields value) {
        return value.text("unread")
                    .map(text -> Typed.wrong("`" + text
                                            + "` is no value; a case is asked for with `<Fact> is <case>`, and text is written in quotes"))
                    .or(() -> Typed.typed(Kinds.ofLiteral(value),
                                          List.of()));
    }

    // ---- operations
    private Typed operation(String operator, Fields value) {
        var operands = value.items("args").stream().filter(Fields.class::isInstance).map(Fields.class::cast).toList();
        var typed = operands.stream().map(this::typed).toList();
        var faults = typed.stream().flatMap(operand -> operand.faults()
                                                              .stream()).toList();

        if (!faults.isEmpty()) {
            return Typed.typed(Option.none(), faults);
        }

        if (operator.equals("+") && isTimeOnDate(typed, operands)) {
            return Typed.wrong("a date has no time of day, so hours, minutes and seconds cannot be added to it");
        }

        return switch (operator) {
            case "+", "-" -> two(typed, operator, (left, right) -> sum(operator, left, right));
            case "*" -> two(typed, operator, Calculation::product);
            case "/" -> two(typed, operator, Calculation::quotient);
            case "min", "max" -> typed.stream().reduce((left, right) -> two(List.of(left, right),
                                                                            operator,
                                                                            Calculation::ordered)).orElse(Typed.UNKNOWN);
            case "days between" -> two(typed, operator, Calculation::days);
            case "count of", "position of" -> Typed.of(WHOLE);
            case "where" -> where(value, typed);
            default -> SAME.contains(operator) || ORDER.contains(operator)
                       ? two(typed, operator, (left, right) -> compared(operator, left, right))
                       : advised(one(typed, operator), operator, operands, typed);
        };
    }

    /// `max of Bids` says too little when each of them has a price and a name.
    private Typed advised(Typed result, String operator, List<Fields> operands, List<Typed> typed) {
        if (result.faults().isEmpty() || !ADVISED.contains(operator)) {
            return result;
        }

        var list = operands.getFirst().text("fact").or("");
        var fault = String.join("; ", result.faults());

        return field(operator, typed).filter(_ -> !list.isEmpty())
                    .map(field -> Typed.wrong(fault
                                             + "; name the field, such as `" + operator
                                             + " " + list
                                             + "." + field
                                             + "`"))
                    .or(result);
    }

    private Option<String> field(String operator, List<Typed> typed) {
        return typed.getFirst()
                    .type()
                    .filter(type -> type.startsWith(Kinds.LIST_OF))
                    .flatMap(type -> kinds.plain(Kinds.item(type)))
                    .flatMap(item -> Option.from(Kinds.fields(item)
                                                      .stream()
                                                      .map(field -> field.split(" ") [0])
                                                      .filter(name -> Kinds.field(item, name)
                                                                           .flatMap(kinds::plain)
                                                                           .filter(type -> one(operator, type, type).faults()
                                                                                              .isEmpty())
                                                                           .isPresent())
                                                      .findFirst()));
    }

    private static boolean isTimeOnDate(List<Typed> typed, List<Fields> operands) {
        return typed.stream()
                    .anyMatch(operand -> operand.type()
                                                .equals(Option.some(DATE))) && operands.stream()
                                                                                       .anyMatch(operand -> operand.text("unit")
                                                                                                                   .filter(CLOCK_UNITS::contains)
                                                                                                                   .isPresent());
    }

    private static Typed two(List<Typed> typed, String operator, Operation operation) {
        var types = typed.stream().flatMap(operand -> operand.type()
                                                             .stream()).toList();

        return types.size() == 2
               ? explained(operation.of(types.getFirst(), types.getLast()),
                           operator,
                           types.getFirst(),
                           types.getLast())
               : Typed.UNKNOWN;
    }

    private static Typed explained(Typed result, String operator, String left, String right) {
        return result.equals(Typed.UNKNOWN)
               ? Typed.wrong("`" + operator + "` does not go with " + left + " and " + right)
               : result;
    }

    // ---- two values
    private static Typed sum(String operator, String left, String right) {
        if (NUMBERS.contains(left) && NUMBERS.contains(right)) {
            return Typed.of(left.equals(right)
                            ? left
                            : DECIMAL);
        }

        if (right.equals(DURATION) && (left.equals(DATE) || Kinds.isInstant(left))) {
            return Typed.of(left);
        }

        if (left.equals(DURATION) && operator.equals("+") && (right.equals(DATE) || Kinds.isInstant(right))) {
            return Typed.of(right);
        }

        return left.equals(right) && (left.equals(DURATION) || Kinds.isAmount(left))
               ? Typed.of(left)
               : Typed.UNKNOWN;
    }

    /// An exchange rate turns a number, whose currency is known elsewhere, into an amount.
    private static Typed product(String left, String right) {
        if (left.equals(right) && NUMBERS.contains(left)) {
            return Typed.of(left);
        }

        if (NUMBERS.contains(left)) {
            return NUMBERS.contains(right)
                   ? Typed.of(DECIMAL)
                   : scaled(left, right);
        }

        return NUMBERS.contains(right)
               ? scaled(right, left)
               : Kinds.isAmount(left)
                 ? Kinds.exchanged(right).fold(() -> Typed.UNKNOWN, Typed::of)
                 : Kinds.isAmount(right)
                   ? Kinds.exchanged(left).fold(() -> Typed.UNKNOWN, Typed::of)
                   : Typed.UNKNOWN;
    }

    private static Typed scaled(String number, String other) {
        if (Kinds.isAmount(other) || other.equals(DURATION) && number.equals(WHOLE)) {
            return Typed.of(other);
        }

        return Kinds.exchanged(other).fold(() -> Typed.UNKNOWN,
                                           amount -> Typed.of(number.equals(RATE)
                                                              ? other
                                                              : amount));
    }

    private static Typed quotient(String left, String right) {
        if (NUMBERS.contains(right)) {
            return NUMBERS.contains(left)
                   ? Typed.of(DECIMAL)
                   : Kinds.isAmount(left)
                     ? Typed.of(left)
                     : Typed.UNKNOWN;
        }

        return left.equals(right) && (Kinds.isAmount(left) || left.equals(DURATION)) || Kinds.exchanged(right).equals(Option.some(left))
               ? Typed.of(DECIMAL)
               : Typed.UNKNOWN;
    }

    /// A point in time among them has a refusal of its own.
    private static Typed days(String left, String right) {
        return Stream.of(left, right).allMatch(type -> type.equals(DATE) || Kinds.isInstant(type))
               ? Typed.of(WHOLE)
               : Typed.UNKNOWN;
    }

    private static Typed ordered(String left, String right) {
        return Kinds.isOrdered(left) && isComparable(left, right)
               ? Typed.of(left.equals(right) || Kinds.isInstant(left)
                          ? left
                          : DECIMAL)
               : Typed.UNKNOWN;
    }

    private static Typed compared(String operator, String left, String right) {
        boolean hasOrder = SAME.contains(operator) || Kinds.isOrdered(left) || left.equals(WEEKDAY);

        return hasOrder && isComparable(left, right)
               ? Typed.of(YES_NO)
               : Typed.UNKNOWN;
    }

    private static boolean isComparable(String left, String right) {
        return left.equals(right) || isNumber(left) && isNumber(right) || WORDS.contains(left) && WORDS.contains(right) || Kinds.isInstant(left) && Kinds.isInstant(right);
    }

    private static boolean isNumber(String type) {
        return NUMBERS.contains(type) || Kinds.exchanged(type).isPresent();
    }

    // ---- one value
    private Typed one(List<Typed> typed, String operator) {
        return typed.stream()
                    .findFirst()
                    .flatMap(operand -> operand.type()
                                               .toOptional())
                    .flatMap(type -> kinds.plain(Kinds.item(type))
                                          .map(item -> one(operator, type, item))
                                          .toOptional())
                    .orElse(Typed.UNKNOWN);
    }

    private static Typed one(String operator, String type, String item) {
        return switch (operator) {
            case "sum of" -> only(isSummed(item), item, operator, "numbers, amounts or durations", type);
            case "min of", "max of" -> only(Kinds.isOrdered(item), item, operator, "something with an order", type);
            case "any of", "all of" -> only(item.equals(YES_NO), YES_NO, operator, "yes or no", type);
            case "day of" -> only(Kinds.isInstant(type), DATE, operator, "date and time", type);
            case "time of" -> only(Kinds.isInstant(type), "time of day", operator, "date and time", type);
            case "weekday of" -> only(Kinds.isInstant(type) || type.equals(DATE),
                                      WEEKDAY,
                                      operator,
                                      "a date, or date and time",
                                      type);
            case "is", "is not" -> only(type.startsWith(Kinds.CHOICE_OF) || type.equals(YES_NO),
                                        YES_NO,
                                        operator,
                                        "a choice",
                                        type);
            default -> Typed.of(YES_NO);
        };
    }

    private static boolean isSummed(String type) {
        return NUMBERS.contains(type) || type.equals(DURATION) || Kinds.isAmount(type);
    }

    private static Typed only(boolean fits, String result, String operator, String takes, String type) {
        return fits
               ? Typed.of(result)
               : Typed.wrong("`" + operator + "` takes " + takes + ", and this is " + type);
    }

    /// `X where field is over v` gives a list like X.
    private Typed where(Fields value, List<Typed> typed) {
        var field = value.text("field").or("");
        var bound = value.get("over")
                         .filter(Fields.class::isInstance)
                         .map(Fields.class::cast)
                         .map(this::typed)
                         .or(Typed.UNKNOWN);
        var list = typed.stream().findFirst().orElse(Typed.UNKNOWN);

        if (!bound.faults().isEmpty()) {
            return bound;
        }

        return list.type()
                   .flatMap(type -> kinds.plain(Kinds.item(type)))
                   .map(item -> kinds.field(item, field)
                                     .fold(() -> Typed.wrong("the items have no field " + field),
                                           type -> kinds.plain(type)
                                                        .map(left -> two(List.of(Typed.of(left),
                                                                                 bound),
                                                                         "over",
                                                                         (one, other) -> compared(">", one, other)))
                                                        .filter(result -> !result.faults()
                                                                                 .isEmpty())
                                                        .or(list)))
                   .or(list);
    }

    // ---- what is expected
    /// Whether a formula of this type can give a fact or field of that one.
    static boolean gives(String type, String wanted, boolean isRoundedToOne) {
        return type.equals(wanted) || wanted.equals(DECIMAL) && isNumber(type) || wanted.equals(RATE) && NUMBERS.contains(type) || wanted.equals(WHOLE)
                                                                                                                                   && NUMBERS.contains(type)
                                                                                                                                   && isRoundedToOne || Kinds.exchanged(wanted).isPresent() && isNumber(type) || WORDS.contains(type) && WORDS.contains(wanted) || Kinds.isInstant(type) && Kinds.isInstant(wanted);
    }

    /// The cases that `X is a or b` asks for and X does not have.
    static List<String> unknownCases(Value value, String type) {
        return value instanceof Fields fields && type.startsWith(Kinds.CHOICE_OF)
               ? fields.items("cases")
                       .stream()
                       .filter(Value.Text.class::isInstance)
                       .map(Value.Text.class::cast)
                       .map(Value.Text::text)
                       .filter(name -> !Kinds.items(type.substring(Kinds.CHOICE_OF.length())).contains(name))
                       .toList()
               : List.of();
    }
}
