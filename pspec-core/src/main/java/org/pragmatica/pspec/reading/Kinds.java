package org.pragmatica.pspec.reading;

import java.util.Arrays;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Pattern;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;


/// The types of the language, and which written value belongs to which. `named` has what stands after the name of each
/// named value.
record Kinds(Names names, Map<String, String> named) {
    static final String ALL = "`text`, `whole number`, `decimal number`, `rate`, `amount in <currency>`, `yes or no`, `date`, "
                            + "`date and time in <zone>`, `time of day`, `duration`, `zone`, `currency`, `exchange rate to <currency>`, "
                            + "or a declared fact";

    static final String REFERENCE = "reference";
    static final String CHOICE_OF = "choice of ";
    static final String LIST_OF = "list of ";
    static final String RECORD_OF = "record of ";
    private static final String AMOUNT_IN = "amount in ";
    private static final String CLOCK_IN = "date and time in ";
    private static final String EXCHANGE_TO = "exchange rate to ";

    private static final Set<String> PLAIN = Set.of("text",
                                                    "whole number",
                                                    "decimal number",
                                                    "rate",
                                                    "yes or no",
                                                    "date",
                                                    "time of day",
                                                    "duration",
                                                    "zone",
                                                    "currency");

    private static final Set<String> ORDERED = Set.of("whole number",
                                                      "decimal number",
                                                      "rate",
                                                      "date",
                                                      "time of day",
                                                      "duration");

    private static final Set<String> TIMES = Set.of("days", "weeks", "months", "years", "hours", "minutes", "seconds");

    private static final Pattern NAME = Pattern.compile("[A-Z]\\w*(?:\\.\\w+)*");
    private static final Pattern WHOLE = Pattern.compile("-?\\d+");
    private static final Pattern CODE = Pattern.compile("[A-Z]{3}");
    private static final Pattern ZONE = Pattern.compile("UTC|\"[^\"]+\"|[A-Z]\\w*(?:\\.\\w+)*");

    static Kinds kinds(Names names, Map<String, String> named) {
        return new Kinds(names, named);
    }

    static boolean isType(String type) {
        return PLAIN.contains(type) || NAME.matcher(type).matches() || follows(type, AMOUNT_IN, NAME) || follows(type,
                                                                                                                 EXCHANGE_TO,
                                                                                                                 NAME) || follows(type,
                                                                                                                                  CLOCK_IN,
                                                                                                                                  ZONE) || type.startsWith(LIST_OF) && isType(type.substring(LIST_OF.length()));
    }

    /// A type that is refused by itself says nothing about the values.
    private static boolean isKnown(String type) {
        return isType(type) || type.equals(REFERENCE) || type.equals("permission") || type.startsWith(CHOICE_OF) || type.startsWith(RECORD_OF);
    }

    private static boolean follows(String type, String start, Pattern rest) {
        return type.startsWith(start) && rest.matcher(type.substring(start.length()))
                                             .matches();
    }

    /// Whether values of this type have an order, so that one can be `over` another.
    static boolean isOrdered(String type) {
        return ORDERED.contains(type) || Stream.of(AMOUNT_IN, CLOCK_IN, EXCHANGE_TO).anyMatch(type::startsWith);
    }

    static boolean isAmount(String type) {
        return type.startsWith(AMOUNT_IN);
    }

    static boolean isInstant(String type) {
        return type.startsWith(CLOCK_IN);
    }

    /// The amount that an exchange rate leads to.
    static Option<String> exchanged(String type) {
        return type.startsWith(EXCHANGE_TO)
               ? Option.some(AMOUNT_IN + type.substring(EXCHANGE_TO.length()))
               : Option.none();
    }

    /// What a list holds; anything else stands for itself.
    static String item(String type) {
        return type.startsWith(LIST_OF)
               ? type.substring(LIST_OF.length())
               : type;
    }

    static Option<String> ofLiteral(Fields value) {
        return Stream.of(value.text("number").map(number -> ofNumber(number,
                                                                     value.text("unit").or(""))),
                         value.text("text").map(_ -> "text"),
                         value.text("date").map(_ -> "date"),
                         value.text("time").map(_ -> "time of day"),
                         value.text("instant").map(_ -> CLOCK_IN + "UTC"),
                         value.text("weekday").map(_ -> "weekday"))
                     .flatMap(Option::stream)
                     .findFirst()
                     .map(Option::some)
                     .orElseGet(Option::none);
    }

    private static String ofNumber(String number, String unit) {
        if (unit.isEmpty()) {
            return WHOLE.matcher(number).matches()
                   ? "whole number"
                   : "decimal number";
        }

        return unit.equals("%")
               ? "rate"
               : TIMES.contains(unit)
                 ? "duration"
                 : AMOUNT_IN + unit;
    }

    /// A named value has its type before the comma, or is written without one.
    Option<String> ofNamed(String name) {
        var text = Option.option(named.get(name)).or("");

        return names.literal(text)
                    .fold(() -> plain(text.split(",") [0]),
                          value -> value.text("fact")
                                        .isPresent() || value.text("named")
                                                             .isPresent()
                                   ? Option.none()
                                   : ofLiteral(value));
    }

    /// The type behind a fact or a field, without the names on the way to it. Nothing, when a name on the way is not
    /// declared here, as with the output of another specification.
    Option<String> of(String path) {
        var parts = path.split("\\.");
        var type = behind(parts[0]);

        for (int i = 1; i < parts.length; i++) {
            var field = parts[i];

            type = type.flatMap(record -> plain(item(record)))
                       .flatMap(record -> field(record, field))
                       .flatMap(this::plain);
        }

        return type;
    }

    /// The type of what a formula gives: the fact that its rule gives, or a field of it. A rule that does not say what it
    /// gives has formulas named after facts.
    Option<String> ofFormula(String name, String given) {
        return of(given.isEmpty() || name.equals(given)
                  ? name
                  : given + "." + name);
    }

    /// The record has no such field, for certain.
    boolean isMissing(String path) {
        int dot = path.lastIndexOf('.');

        return dot > 0 && of(path.substring(0, dot)).flatMap(record -> plain(item(record)))
                            .filter(record -> field(record,
                                                    path.substring(dot + 1)).isEmpty())
                            .isPresent();
    }

    /// An input field becomes a fact of the same type; `choice` and `list` leave the rest to the fact.
    boolean mayBecome(String input, String fact) {
        if (input.startsWith(LIST_OF) && fact.startsWith(LIST_OF)) {
            return plain(fact.substring(LIST_OF.length())).filter(item -> !mayBecome(input.substring(LIST_OF.length()),
                                                                                     item))
                        .isEmpty();
        }

        return plain(input).filter(type -> !fact.equals(REFERENCE)
                                           && !isSame(type, fact)
                                           && !fact.startsWith(type + " of "))
                    .isEmpty();
    }

    static List<String> fields(String record) {
        return record.startsWith(RECORD_OF)
               ? items(record.substring(RECORD_OF.length())).stream()
                      .map(field -> field.replaceFirst("^optional (?=\\w+ )",
                                                       ""))
                      .toList()
               : List.of();
    }

    static List<String> items(String list) {
        return Arrays.stream(list.split(","))
                     .map(String::strip)
                     .toList();
    }

    static Option<String> field(String record, String name) {
        return Option.from(fields(record).stream()
                                 .filter(field -> field.startsWith(name + " "))
                                 .map(field -> field.substring(name.length() + 1)
                                                    .strip())
                                 .findFirst());
    }

    private Option<String> behind(String name) {
        return Option.option(names.types().get(name)).flatMap(this::plain);
    }

    /// Follows names until something else stands there.
    Option<String> plain(String type) {
        var seen = new HashSet<String>();
        var current = type;

        while (NAME.matcher(current).matches()) {
            if (!seen.add(current)) {
                return Option.none();
            }

            var next = current.contains(".")
                       ? of(current)
                       : Option.option(names.types().get(current));

            if (next.isEmpty()) {
                return Option.none();
            }

            current = next.unwrap();
        }

        return Option.some(current).filter(Kinds::isKnown);
    }

    /// What is wrong with a value in a place for `type`; nothing when it fits, or when that cannot be known.
    Option<String> fault(String text, String type) {
        if (type.startsWith(CHOICE_OF)) {
            var cases = items(type.substring(CHOICE_OF.length()));

            return cases.contains(text) || isOf(text, type)
                   ? Option.none()
                   : Option.some("is none of the cases " + String.join(", ", cases));
        }

        return names.literal(text)
                    .fold(() -> Option.some(!type.equals("yes or no") || !Names.YES_NO.contains(text)),
                          value -> Option.some(!fits(value, type)))
                    .filter(wrong -> wrong)
                    .map(_ -> "is no " + type + "; write it like " + example(type));
    }

    private boolean isOf(String text, String type) {
        return names.literal(text)
                    .filter(value -> fits(value, type))
                    .isPresent();
    }

    private boolean fits(Fields value, String type) {
        return value.text("fact")
                    .map(path -> of(path).filter(other -> !isSame(other, type))
                                   .isEmpty())
                    .orElse(() -> value.text("named")
                                       .map(name -> namedFits(name, type)))
                    .or(() -> isWritten(value, type));
    }

    /// A named value has its type before the comma, or is written without one.
    private boolean namedFits(String name, String type) {
        var text = Option.option(named.get(name)).or("");

        return names.literal(text)
                    .fold(() -> isSame(text.split(",") [0],
                                       type),
                          value -> !value.text("named")
                                         .filter(name::equals)
                                         .isPresent() && fits(value, type));
    }

    /// A whole number is a decimal number too, and two clocks show the same points in time.
    private static boolean isSame(String one, String type) {
        return one.equals(type) || one.equals("whole number") && type.equals("decimal number") || one.startsWith(CLOCK_IN) && type.startsWith(CLOCK_IN) || type.equals(REFERENCE);
    }

    private boolean isWritten(Fields value, String type) {
        var number = value.text("number").or("");
        var unit = value.text("unit").or("");

        return switch (type) {
            case "text", "zone", "currency", REFERENCE -> value.text("text").isPresent();
            case "whole number" -> WHOLE.matcher(number).matches() && unit.isEmpty();
            case "decimal number" -> ! number.isEmpty() && unit.isEmpty();
            case "rate" -> unit.equals("%");
            case "date" -> value.text("date").isPresent();
            case "time of day" -> value.text("time").isPresent();
            case "duration" -> TIMES.contains(unit);
            default -> isWrittenWith(value, number, unit, type);
        };
    }

    private boolean isWrittenWith(Fields value, String number, String unit, String type) {
        if (type.startsWith(AMOUNT_IN)) {
            return isCurrency(unit,
                              type.substring(AMOUNT_IN.length()));
        }

        return type.startsWith(EXCHANGE_TO)
               ? !number.isEmpty() && unit.isEmpty()
               : type.startsWith(CLOCK_IN) && value.text("instant")
                                                   .isPresent();
    }

    /// An amount may be in the currency that a fact says. Then any will do.
    private boolean isCurrency(String unit, String currency) {
        return names.types()
                    .containsKey(Node.rootOf(currency))
               ? CODE.matcher(unit).matches()
               : unit.equals(currency);
    }

    private static String example(String type) {
        return switch (type) {
            case "text", REFERENCE -> "`\"...\"`, in quotes";
            case "zone" -> "`\"Europe/Madrid\"`";
            case "currency" -> "`\"EUR\"`";
            case "whole number" -> "`15`";
            case "decimal number" -> "`1.50`";
            case "rate" -> "`5%`";
            case "date" -> "`2026-03-01`";
            case "time of day" -> "`18:00`";
            case "duration" -> "`24 hours`";
            case "yes or no" -> "`yes`";
            default -> exampleWith(type);
        };
    }

    private static String exampleWith(String type) {
        if (type.startsWith(AMOUNT_IN)) {
            var currency = type.substring(AMOUNT_IN.length());

            return "`15.00 " + (CODE.matcher(currency).matches()
                                ? currency
                                : "EUR") + "`";
        }

        return type.startsWith(EXCHANGE_TO)
               ? "`4.3215`"
               : "`2026-03-01T14:30:00Z`";
    }
}
