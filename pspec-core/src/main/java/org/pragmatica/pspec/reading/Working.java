package org.pragmatica.pspec.reading;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.time.DayOfWeek;
import java.time.Instant;
import java.time.LocalDate;
import java.time.LocalTime;
import java.time.ZoneId;
import java.time.temporal.ChronoUnit;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Pattern;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.reading.Worth.Case;
import org.pragmatica.pspec.reading.Worth.Clock;
import org.pragmatica.pspec.reading.Worth.Day;
import org.pragmatica.pspec.reading.Worth.Listed;
import org.pragmatica.pspec.reading.Worth.Moment;
import org.pragmatica.pspec.reading.Worth.Quantity;
import org.pragmatica.pspec.reading.Worth.Quoted;
import org.pragmatica.pspec.reading.Worth.Weekday;


/// Works out expressions with the values that are given for facts. `given` has the text of each, by the fact or field, and
/// `formulas` the formulas of the same rule that are not being worked out yet. What cannot be known is nothing, and so is
/// everything that needs it.
record Working(Kinds kinds, Map<String, String> given, Map<String, Formula> formulas) {
    /// `wanted` is the type of what the formula gives, when it is known.
    record Formula(Fields expression, String rounding, Option<String> wanted) {
        static Formula formula(Fields expression, String rounding, Option<String> wanted) {
            return new Formula(expression, rounding, wanted);
        }
    }

    private static final Pattern ROUNDED = Pattern.compile("rounded (half up|half even|up|down) to (\\S+)");
    private static final Pattern CODE = Pattern.compile("[A-Z]{3}");

    private static final Map<String, RoundingMode> MODES = Map.of("half up",
                                                                  RoundingMode.HALF_UP,
                                                                  "half even",
                                                                  RoundingMode.HALF_EVEN,
                                                                  "up",
                                                                  RoundingMode.UP,
                                                                  "down",
                                                                  RoundingMode.DOWN);

    private static final Map<String, Integer> SECONDS_IN = Map.of("seconds",
                                                                  1,
                                                                  "minutes",
                                                                  60,
                                                                  "hours",
                                                                  3_600,
                                                                  "days",
                                                                  86_400,
                                                                  "weeks",
                                                                  604_800);

    private static final Map<String, Integer> MONTHS_IN = Map.of("months", 1, "years", 12);
    private static final int DAY = 86_400;

    static Working working(Kinds kinds, Map<String, String> given, Map<String, Formula> formulas) {
        return new Working(kinds, given, formulas);
    }

    // ---- formulas
    /// A formula that needs itself has no value.
    Option<Worth> formula(String name) {
        var others = new HashMap<>(formulas);

        return Option.option(others.remove(name)).flatMap(formula -> working(kinds, given, others).worth(formula.expression())
                                                                            .flatMap(worth -> rounded(worth,
                                                                                                      formula.rounding()))
                                                                            .map(worth -> as(worth,
                                                                                             formula.wanted().or(""))));
    }

    /// The language does not say what rounding a rate or a duration means.
    private static Option<Worth> rounded(Worth worth, String rounding) {
        var rounded = ROUNDED.matcher(rounding.replaceAll("\\s+", " ").strip());

        if (!rounded.matches()) {
            return Option.some(worth);
        }

        var step = new BigDecimal(rounded.group(2));

        return worth instanceof Quantity quantity && step.signum() > 0 && !Worth.NEVER_ROUNDED.contains(quantity.unit())
               ? Option.some(quantity.rounded(MODES.get(rounded.group(1)),
                                              step))
               : Option.none();
    }

    /// A plain number may stand for a rate or an exchange rate.
    private static Worth as(Worth worth, String type) {
        return worth instanceof Quantity quantity && quantity.isPlain()
               ? quantity.in(plainUnit(type).or(quantity.unit()))
               : worth;
    }

    private static Option<String> plainUnit(String type) {
        return switch (type) {
            case "rate" -> Option.some(Worth.RATE);
            case "decimal number", "whole number" -> Option.some("");
            default -> exchange(type);
        };
    }

    private static Option<String> exchange(String type) {
        return Kinds.exchanged(type)
                    .map(amount -> amount.substring("amount in ".length()))
                    .map(currency -> Worth.EXCHANGE + currency);
    }

    // ---- written values
    /// A value as it is written for something of this type.
    Option<Worth> written(String text, String type) {
        if (type.startsWith(Kinds.LIST_OF)) {
            return listed(text, type);
        }

        if (Names.YES_NO.contains(text) || type.startsWith(Kinds.CHOICE_OF) && Kinds.items(type.substring(Kinds.CHOICE_OF.length())).contains(text)) {
            return Option.some(Case.aCase(text));
        }

        return kinds.names()
                    .literal(text)
                    .flatMap(this::literal)
                    .map(worth -> as(worth, type));
    }

    /// An item is written as the values of its fields.
    private Option<Worth> listed(String text, String type) {
        var fields = kinds.plain(Kinds.item(type)).map(Kinds::fields).or(List.of());
        var names = fields.stream().map(field -> field.split(" ", 2) [0]).toList();

        if (names.isEmpty() || !Tables.isList(text)) {
            return Option.none();
        }

        return all(Tables.items(text).map(values -> item(values, fields, names)).toList()).map(items -> Listed.listed(items,
                                                                                                                      names));
    }

    private Option<Map<String, Worth>> item(List<String> values, List<String> fields, List<String> names) {
        if (values.size() != fields.size()) {
            return Option.none();
        }

        return all(IntStream.range(0,
                                   values.size())
                            .mapToObj(i -> Option.some(fields.get(i).split(" ", 2))
                                                 .filter(field -> field.length == 2)
                                                 .flatMap(field -> kinds.plain(field[1]))
                                                 .flatMap(type -> written(values.get(i),
                                                                          type)))
                            .toList()).map(worths -> byName(names, worths));
    }

    private static Map<String, Worth> byName(List<String> names, List<Worth> worths) {
        var item = new HashMap<String, Worth>();

        IntStream.range(0, names.size()).forEach(i -> item.put(names.get(i), worths.get(i)));

        return Map.copyOf(item);
    }

    private static <T> Option<List<T>> all(List<Option<T>> options) {
        return Option.some(options)
                     .filter(all -> all.stream()
                                       .allMatch(Option::isPresent))
                     .map(all -> all.stream()
                                    .flatMap(Option::stream)
                                    .toList());
    }

    private Option<Worth> literal(Fields value) {
        return Option.from(Stream.of(value.text("number")
                                          .flatMap(number -> number(new BigDecimal(number),
                                                                    value.text("unit").or(""))),
                                     value.text("text").<Worth> map(Quoted::quoted),
                                     value.text("date").flatMap(text -> read(() -> Day.day(LocalDate.parse(text)))),
                                     value.text("time").flatMap(text -> read(() -> Clock.clock(LocalTime.parse(text)))),
                                     value.text("instant")
                                          .flatMap(text -> read(() -> Moment.moment(Instant.parse(text)))),
                                     value.text("weekday")
                                          .flatMap(text -> read(() -> Weekday.weekday(DayOfWeek.valueOf(text.toUpperCase())))),
                                     value.text("named").flatMap(this::named))
                                 .flatMap(Option::stream)
                                 .findFirst());
    }

    private static Option<Worth> read(org.pragmatica.lang.Functions.ThrowingFn0<? extends Worth> worth) {
        return Result.lift(worth)
                     .option()
                     .map(value -> value);
    }

    private static Option<Worth> number(BigDecimal number, String unit) {
        if (unit.equals(Worth.RATE)) {
            return Option.some(Quantity.quantity(number, BigDecimal.valueOf(100), unit));
        }

        return Option.option(SECONDS_IN.get(unit))
                     .map(seconds -> Quantity.of(number.multiply(BigDecimal.valueOf(seconds)),
                                                 Worth.SECONDS))
                     .orElse(() -> Option.option(MONTHS_IN.get(unit)).map(months -> Quantity.of(number.multiply(BigDecimal.valueOf(months)),
                                                                                                Worth.MONTHS)))
                     .orElse(() -> Option.some(Quantity.of(number, unit)).filter(_ -> unit.isEmpty() || CODE.matcher(unit).matches()))
                     .map(quantity -> quantity);
    }

    /// `100.00 EUR`, or `exchange rate to EUR, 4.3215`. A configured value is known only to whoever runs the application, and
    /// one that stands for another name is left alone.
    private Option<Worth> named(String name) {
        var text = Option.option(kinds.named().get(name)).or("");
        int comma = text.lastIndexOf(", ");

        return Option.some(comma)
                     .filter(at -> at > 0 && Kinds.isType(text.substring(0, at)))
                     .fold(() -> own(text),
                           at -> own(text.substring(at + 2)).map(worth -> as(worth,
                                                                             text.substring(0, at))));
    }

    private Option<Worth> own(String text) {
        return kinds.names()
                    .literal(text)
                    .filter(value -> value.text("named")
                                          .isEmpty())
                    .flatMap(this::literal);
    }

    // ---- expressions
    Option<Worth> worth(Fields value) {
        return value.text("op")
                    .fold(() -> value.text("formula")
                                     .flatMap(this::formula)
                                     .orElse(() -> value.text("fact")
                                                        .flatMap(this::fact))
                                     .orElse(() -> literal(value)),
                          operator -> operation(operator, value));
    }

    private Option<Worth> fact(String path) {
        return Option.option(given.get(path)).flatMap(text -> kinds.of(path)
                                                                   .flatMap(type -> written(text, type)));
    }

    private static List<Fields> operands(Fields value) {
        return value.items("args")
                    .stream()
                    .filter(Fields.class::isInstance)
                    .map(Fields.class::cast)
                    .toList();
    }

    private Option<Worth> operation(String operator, Fields value) {
        var operands = operands(value);

        return switch (operator) {
            case "position of", "count of", "sum of", "min of", "max of", "any of", "all of" -> ofFact(operator,
                                                                                                       operands.getFirst());
            case "day of", "time of", "weekday of" -> worth(operands.getFirst()).flatMap(worth -> onClock(operator,
                                                                                                          worth,
                                                                                                          zone(value)));
            case "is" -> isCase(operands.getFirst(), value).map(Case::yes);
            case "is not" -> isCase(operands.getFirst(), value).map(is -> Case.yes(!is));
            case "is present", "is missing" -> Option.none();
            case "where" -> where(operands.getFirst(), value);
            default -> all(operands.stream().map(this::worth).toList()).flatMap(worths -> several(operator, worths));
        };
    }

    private Option<Boolean> isCase(Fields operand, Fields value) {
        var cases = value.items("cases")
                         .stream()
                         .filter(Value.Text.class::isInstance)
                         .map(Value.Text.class::cast)
                         .map(Value.Text::text)
                         .toList();

        return worth(operand).filter(Case.class::isInstance)
                    .map(worth -> cases.contains(worth.shown()));
    }

    private static Option<Worth> several(String operator, List<Worth> worths) {
        return worths.stream()
                     .skip(1)
                     .reduce(Option.some(worths.getFirst()),
                             (left, right) -> left.flatMap(one -> two(operator, one, right)),
                             (one, _) -> one);
    }

    private static Option<Worth> two(String operator, Worth left, Worth right) {
        return switch (operator) {
            case "+" -> plus(left, right).orElse(() -> plus(right, left));
            case "-" -> right instanceof Quantity quantity
                        ? plus(left, quantity.negated())
                        : Option.none();
            case "*" -> quantities(left, right, Quantity::times);
            case "/" -> quantities(left, right, Quantity::over);
            case "min" -> left.compared(right).map(order -> order <= 0
                                                            ? left
                                                            : right);
            case "max" -> left.compared(right).map(order -> order >= 0
                                                            ? left
                                                            : right);
            case "days between" -> left instanceof Day(LocalDate from) && right instanceof Day(LocalDate to)
                                   ? Option.some(Quantity.of(BigDecimal.valueOf(ChronoUnit.DAYS.between(from, to)),
                                                             ""))
                                   : Option.none();
            case "=" -> left.isSame(right).map(Case::yes);
            case "!=" -> left.isSame(right).map(is -> Case.yes(!is));
            case "<" -> left.compared(right).map(order -> Case.yes(order < 0));
            case ">" -> left.compared(right).map(order -> Case.yes(order > 0));
            case "<=" -> left.compared(right).map(order -> Case.yes(order <= 0));
            case ">=" -> left.compared(right).map(order -> Case.yes(order >= 0));
            default -> Option.none();
        };
    }

    private interface Operation {
        Option<Quantity> of(Quantity left, Quantity right);
    }

    private static Option<Worth> quantities(Worth left, Worth right, Operation operation) {
        return left instanceof Quantity one && right instanceof Quantity other
               ? operation.of(one, other)
                          .map(quantity -> quantity)
               : Option.none();
    }

    /// Days and months on a date are those of the calendar. Months on a point in time would need a zone.
    private static Option<Worth> plus(Worth left, Worth right) {
        if (! (right instanceof Quantity added)) {
            return Option.none();
        }

        return switch (left) {
            case Quantity quantity -> quantity.plus(added).map(sum -> sum);
            case Day(LocalDate date) -> added.unit().equals(Worth.MONTHS)
                                        ? added.whole().flatMap(months -> read(() -> Day.day(date.plusMonths(months))))
                                        : added.whole().filter(seconds -> added.isDuration() && seconds % DAY == 0).flatMap(seconds -> read(() -> Day.day(date.plusDays(seconds / DAY))));
            case Moment(Instant instant) -> added.whole().filter(_ -> added.unit()
                                                                           .equals(Worth.SECONDS)).flatMap(seconds -> read(() -> Moment.moment(instant.plusSeconds(seconds))));
            default -> Option.none();
        };
    }

    // ---- clocks
    private Option<ZoneId> zone(Fields value) {
        return value.get("zone")
                    .filter(Fields.class::isInstance)
                    .map(Fields.class::cast)
                    .flatMap(this::worth)
                    .filter(Quoted.class::isInstance)
                    .map(Quoted.class::cast)
                    .flatMap(zone -> Result.lift(() -> ZoneId.of(zone.text())).option());
    }

    private static Option<Worth> onClock(String operator, Worth worth, Option<ZoneId> zone) {
        if (worth instanceof Day(LocalDate date)) {
            return Option.<Worth> some(Weekday.weekday(date.getDayOfWeek())).filter(_ -> operator.equals("weekday of"));
        }

        return worth instanceof Moment(Instant instant)
               ? zone.map(instant::atZone)
                     .map(local -> switch (operator) {
                              case "day of" -> Day.day(local.toLocalDate());
                              case "time of" -> Clock.clock(local.toLocalTime());
                              default -> Weekday.weekday(local.getDayOfWeek());
                          })
               : Option.none();
    }

    // ---- lists
    /// The value may be given by itself, in a column named like `position of ExpenseLine`.
    private Option<Worth> ofFact(String operator, Fields operand) {
        var path = operand.text("fact").or("");

        return Option.option(given.get(operator + " " + path))
                     .flatMap(text -> kinds.names()
                                           .literal(text))
                     .flatMap(this::literal)
                     .orElse(() -> operator.equals("count of")
                                   ? list(path).map(list -> Quantity.of(BigDecimal.valueOf(list.items().size()),
                                                                        ""))
                                   : ofItems(operator, path));
    }

    private Option<Listed> list(String path) {
        return fact(path).filter(Listed.class::isInstance)
                   .map(Listed.class::cast);
    }

    private Option<Worth> ofItems(String operator, String path) {
        int dot = path.lastIndexOf('.');

        if (dot < 0) {
            return Option.none();
        }

        var field = path.substring(dot + 1);

        return list(path.substring(0, dot)).filter(list -> list.fields()
                                                               .contains(field))
                   .map(list -> list.items()
                                    .stream()
                                    .map(item -> item.get(field))
                                    .toList())
                   .flatMap(worths -> together(operator, path, worths));
    }

    private Option<Worth> together(String operator, String path, List<Worth> worths) {
        return switch (operator) {
            case "sum of" -> worths.isEmpty()
                             ? kinds.of(path).flatMap(Working::nothing)
                             : several("+", worths);
            case "min of", "max of" -> worths.isEmpty()
                                       ? Option.none()
                                       : several(operator.substring(0, 3), worths);
            case "any of" -> Option.some(Case.yes(worths.contains(Case.YES)));
            case "all of" -> Option.some(Case.yes(!worths.contains(Case.NO)));
            default -> Option.none();
        };
    }

    /// The sum of no items. In which currency it is may be unknown.
    private static Option<Worth> nothing(String type) {
        var unit = Kinds.isAmount(type)
                   ? Option.some(type.substring("amount in ".length())).filter(currency -> CODE.matcher(currency).matches())
                   : type.equals("duration")
                     ? Option.some(Worth.SECONDS)
                     : plainUnit(type);

        return unit.map(known -> Quantity.of(BigDecimal.ZERO, known));
    }

    private Option<Worth> where(Fields operand, Fields value) {
        var field = value.text("field").or("");
        var bound = value.get("over").filter(Fields.class::isInstance).map(Fields.class::cast).flatMap(this::worth);

        return operand.text("fact")
                      .flatMap(this::list)
                      .filter(list -> list.fields()
                                          .contains(field))
                      .flatMap(list -> bound.flatMap(limit -> all(list.items()
                                                                      .stream()
                                                                      .map(item -> item.get(field)
                                                                                       .compared(limit)
                                                                                       .map(order -> order > 0
                                                                                                     ? List.of(item)
                                                                                                     : List.<Map<String, Worth>> of()))
                                                                      .toList()))
                                            .map(kept -> Listed.listed(kept.stream().flatMap(List::stream).toList(),
                                                                       list.fields())));
    }
}
