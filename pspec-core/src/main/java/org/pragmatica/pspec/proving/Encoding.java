package org.pragmatica.pspec.proving;

import java.math.BigDecimal;
import java.time.DayOfWeek;
import java.time.Instant;
import java.time.LocalDate;
import java.time.LocalTime;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Contract;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.proving.Term.Sort;


/// Writes facts, rules and conditions as formulas for a solver. A fact is declared when it is first met, and the rule that
/// works it out is stated with it, so only what matters is there. What has no translation is nothing, and `gaps` says so:
/// then something that was found to fail may be no real case, but what was proved is still proved.
final class Encoding {
    /// How a value of the solver is read back.
    record Shown(String path, Fields type) {
        static Shown shown(String path, Fields type) {
            return new Shown(path, type);
        }
    }

    private record Item(int index, String isThere, String fact) {
        static Item item(int index, String isThere, String fact) {
            return new Item(index, isThere, fact);
        }
    }

    private static final Map<String, Integer> LENGTHS = Map.of("seconds",
                                                               1,
                                                               "minutes",
                                                               60,
                                                               "hours",
                                                               3_600,
                                                               "days",
                                                               86_400,
                                                               "weeks",
                                                               604_800);

    private static final String DAY = "86400";

    private final Known known;
    private final int bound;
    private final Map<String, Shown> facts = new LinkedHashMap<>();
    private final Set<String> declarations = new LinkedHashSet<>();
    private final List<String> statements = new ArrayList<>();
    private final Set<String> stated = new HashSet<>();
    private final Set<String> gaps = new LinkedHashSet<>();
    private final List<String> words = new ArrayList<>();
    private final boolean isFilled;
    private boolean usesLists = false;

    private Encoding(Known known, int bound, boolean isFilled) {
        this.known = known;
        this.bound = bound;
        this.isFilled = isFilled;
    }

    /// With `isFilled`, every list that `min of` or `max of` is asked about has an item.
    static Encoding encoding(Known known, int bound, boolean isFilled) {
        return new Encoding(known, bound, isFilled);
    }

    Map<String, Shown> facts() {
        return facts;
    }

    int bound() {
        return bound;
    }

    Set<String> gaps() {
        return gaps;
    }

    /// Something was added up or counted over a list, which is done only for so many items. What is said of one item is
    /// said of all.
    boolean usesLists() {
        return usesLists;
    }

    /// The input says that a list has so many items. Nothing, when its items are not asked about.
    @Contract
    void hasAtLeast(String list, int items) {
        var root = Option.option(known.listOf().get(list)).or("");

        if (!declarations.contains(sizeOf(root))) {
            return;
        }

        if (items > Proofs.BOUND) {
            gaps.add("at least " + items + " " + list);
        } else {
            statements.add(Term.apply(">=", size(root), String.valueOf(items)));
        }
    }

    String word(int code) {
        return code >= 0 && code < words.size()
               ? words.get(code)
               : "\"(another text)\"";
    }

    /// Everything that was declared and stated so far.
    String text() {
        return String.join("\n", declarations)
             + "\n" + String.join("\n",
                                  statements.stream().map(test -> Term.apply("assert", test)).toList())
             + "\n";
    }

    @Contract
    void state(String test) {
        statements.add(test);
    }

    private <T> Option<T> gap(String what) {
        gaps.add(what);

        return Option.none();
    }

    // ---- conditions
    Option<String> all(List<Fields> tests, Option<Integer> item) {
        return together(tests.stream()
                             .map(test -> term(test, item).filter(term -> term.sort() == Sort.TRUTH)
                                              .map(Term::text))
                             .toList()).map(Term::all);
    }

    private static <T> Option<List<T>> together(List<Option<T>> options) {
        return Option.some(options)
                     .filter(all -> all.stream()
                                       .allMatch(Option::isPresent))
                     .map(all -> all.stream()
                                    .flatMap(Option::stream)
                                    .toList());
    }

    /// The items of a list are alike, so the first stands for any of them.
    Option<String> isThere(String list, int item) {
        return Option.option(known.listOf().get(list))
                     .filter(root -> !root.equals(Known.DEEPER))
                     .map(root -> Term.apply(">",
                                             size(root),
                                             String.valueOf(item)));
    }

    private String size(String root) {
        var size = "|number of " + root + "|";

        if (declarations.add(sizeOf(root))) {
            statements.add("(and (>= " + size + " 0) (<= " + size + " " + bound + "))");
        }

        return size;
    }

    private static String sizeOf(String root) {
        return "(declare-const |number of " + root + "| Int)";
    }

    // ---- facts
    private Option<Term> fact(String path, Option<Integer> item) {
        var list = known.itemOf(path);

        if (list.equals(Option.some(Known.DEEPER)) || list.isPresent() && item.isEmpty()) {
            return gap(path);
        }

        return known.type(path)
                    .flatMap(type -> declared(path,
                                              type,
                                              list.flatMap(_ -> item)))
                    .orElse(() -> gap(path));
    }

    private Option<Term> declared(String path, Fields type, Option<Integer> item) {
        return sort(type).map(sort -> {
            var name = name(path, item);

            if (!facts.containsKey(name)) {
                declare(name, path, type, sort, item);
            }

            return read(name, path, type, sort);
        });
    }

    private static String name(String path, Option<Integer> item) {
        return "|" + path + item.map(index -> " of item " + (index + 1))
                                .or("") + "|";
    }

    /// An amount counts in the smallest one that its currency has, unless a rule works it out.
    private Term read(String name, String path, Fields type, Sort sort) {
        if (sort != Sort.NUMBER) {
            return Term.term(name, sort);
        }

        return isWhole(type)
               ? Term.term(Term.apply("to_real", name), sort)
               : smallest(path, type).fold(() -> Term.term(name, sort),
                                           step -> Term.term(Term.apply("*",
                                                                        Term.apply("to_real", name),
                                                                        Term.number(step).text()),
                                                             sort));
    }

    static boolean isWhole(Fields type) {
        return type.text("type")
                   .equals(Option.some("whole number"));
    }

    Option<BigDecimal> smallest(String path, Fields type) {
        return Option.some(type)
                     .filter(_ -> !known.isWorkedOut(path))
                     .flatMap(amount -> Known.part(amount, "currency"))
                     .flatMap(currency -> currency.text("named"))
                     .flatMap(name -> Option.option(known.named().get(name)))
                     .flatMap(currency -> Known.part(currency, "smallestAmount"))
                     .flatMap(amount -> amount.text("number"))
                     .map(BigDecimal::new);
    }

    private void declare(String name, String path, Fields type, Sort sort, Option<Integer> item) {
        facts.put(name, Shown.shown(path, type));
        declarations.add("(declare-const " + name + " " + solverSort(path, type, sort) + ")");
        var cases = Known.each(type, "cases")
                         .flatMap(one -> one.text("name")
                                            .stream())
                         .map(this::code)
                         .map(code -> Term.apply("=",
                                                 name,
                                                 String.valueOf(code)))
                         .toList();

        if (!cases.isEmpty()) {
            statements.add(Term.any(cases));
        }

        if (sort == Sort.WORD && cases.isEmpty()) {
            statements.add(Term.apply(">=", name, "0"));
        }

        if (sort == Sort.CLOCK) {
            statements.add("(and (>= " + name + " 0) (< " + name + " " + DAY + "))");
        }

        if (known.isGivenByOneOfSeveralRules(path)) {
            gaps.add(path + ", which several rules give");
        }

        Option.option(known.rules().get(Known.rootOf(path))).onPresent(rule -> rule(rule, item));
    }

    private String solverSort(String path, Fields type, Sort sort) {
        return switch (sort) {
            case TRUTH -> "Bool";
            case NUMBER -> isWhole(type) || smallest(path, type).isPresent()
                           ? "Int"
                           : "Real";
            default -> "Int";
        };
    }

    private static Option<Sort> sort(Fields type) {
        if (type.text("is").equals(Option.some("choice"))) {
            return Option.some(Sort.WORD);
        }

        return type.text("type")
                   .flatMap(name -> switch (name) {
                                case "whole number", "decimal number", "rate", "amount", "exchange rate" -> Option.some(Sort.NUMBER);
                                case "yes or no" -> Option.some(Sort.TRUTH);
                                case "text", "zone", "currency" -> Option.some(Sort.WORD);
                                case "date" -> Option.some(Sort.DAYS);
                                case "date and time" -> Option.some(Sort.SECONDS);
                                case "time of day" -> Option.some(Sort.CLOCK);
                                case "duration" -> Option.some(Sort.LENGTH);
                                default -> Option.none();
                            });
    }

    private int code(String word) {
        if (!words.contains(word)) {
            words.add(word);
        }

        return words.indexOf(word);
    }

    // ---- rules
    private void rule(Fields rule, Option<Integer> item) {
        if (!stated.add(rule.text("name").or("") + item.map(String::valueOf).or(""))) {
            return;
        }

        var gives = rule.text("gives").or("");

        Known.each(rule, "formulas").forEach(formula -> formula(formula, gives, item));
        Known.each(rule, "versions").forEach(version -> version(rule, version, gives, item));
    }

    private static String given(String gives, String name) {
        return gives.isEmpty() || gives.equals(name)
               ? name
               : gives + "." + name;
    }

    private void formula(Fields formula, String gives, Option<Integer> item) {
        var name = given(gives,
                         formula.text("name").or(""));

        if (known.isList(name)) {
            return;
        }

        fact(name, item).flatMap(left -> Known.part(formula, "value")
                                              .flatMap(value -> term(within(value, gives),
                                                                     item))
                                              .flatMap(right -> rounded(right,
                                                                        Known.part(formula, "rounding").or(Fields.NONE)))
                                              .flatMap(right -> same(left, right)))
            .onPresent(statements::add)
            .onEmpty(() -> gaps.add(name));
    }

    /// Another formula of the rule is the fact or field that it gives.
    private static Fields within(Fields value, String gives) {
        return Fields.fields(value.fields()
                                  .stream()
                                  .map(field -> switch (field.value()) {
                                           case Value.Text(String text) when field.key().equals("formula") -> Value.Field.field("fact",
                                                                                                                                Value.Text.text(given(gives,
                                                                                                                                                      text)));
                                           case Value.Items(List<Value> items) -> Value.Field.field(field.key(),
                                                                                                    Value.Items.items(items.stream().map(item -> item instanceof Fields inner
                                                                                                                                                 ? within(inner,
                                                                                                                                                          gives)
                                                                                                                                                 : item).toList()));
                                           case Fields inner -> Value.Field.field(field.key(),
                                                                                  within(inner, gives));
                                           default -> field;
                                       })
                                  .toList());
    }

    private void version(Fields rule, Fields version, String gives, Option<Integer> item) {
        var above = new ArrayList<String>();
        var valid = valid(rule, version, item);

        for (var row : Known.each(version, "rows").toList()) {
            var fits = valid.flatMap(_ -> row(row, item));

            if (fits.isEmpty()) {
                gaps.add(gives);

                return;
            }

            var decides = Stream.of(valid.stream(),
                                    fits.stream(),
                                    above.stream().map(test -> Term.apply("not", test)))
                                .flatMap(tests -> tests)
                                .toList();

            Known.part(row, "then")
                 .stream()
                 .flatMap(then -> then.fields()
                                      .stream())
                 .forEach(answer -> answer(answer, gives, item).onPresent(is -> statements.add(Term.apply("=>",
                                                                                                          Term.all(decides),
                                                                                                          is))));
            fits.onPresent(above::add);
        }
    }

    private Option<String> valid(Fields rule, Fields version, Option<Integer> item) {
        var from = version.text("validFrom").map(day -> bound(rule, day, ">=", item));
        var to = version.text("validTo").map(day -> bound(rule, day, "<=", item));

        return together(Stream.of(from, to).flatMap(Option::stream).toList()).map(Term::all);
    }

    private Option<String> bound(Fields rule, String day, String operator, Option<Integer> item) {
        return rule.text("chosenBy")
                   .flatMap(path -> fact(path, item))
                   .flatMap(chosen -> literal(Fields.one("date", day)).map(limit -> Term.apply(operator,
                                                                                               chosen.text(),
                                                                                               limit.text())));
    }

    private Option<String> row(Fields row, Option<Integer> item) {
        return together(Known.part(row, "when")
                             .stream()
                             .flatMap(when -> when.fields()
                                                  .stream())
                             .filter(cell -> !(cell.value() instanceof Fields asked && asked.get("any")
                                                                                            .isPresent()))
                             .map(cell -> cell.value() instanceof Fields asked
                                          ? cell(cell.key(),
                                                 asked,
                                                 item)
                                          : this.<String> gap(cell.key()))
                             .toList()).map(Term::all);
    }

    private Option<String> cell(String column, Fields asked, Option<Integer> item) {
        return fact(column, item).flatMap(left -> Known.part(asked, "not")
                                                       .map(value -> term(value, item).flatMap(right -> same(left, right))
                                                                         .map(test -> Term.apply("not", test)))
                                                       .orElse(() -> Known.part(asked, "over").map(value -> bound(">",
                                                                                                                  left,
                                                                                                                  value,
                                                                                                                  item)))
                                                       .orElse(() -> Known.part(asked, "atLeast").map(value -> bound(">=",
                                                                                                                     left,
                                                                                                                     value,
                                                                                                                     item)))
                                                       .or(() -> term(asked, item).flatMap(right -> same(left, right))));
    }

    private Option<String> bound(String operator, Term left, Fields value, Option<Integer> item) {
        return term(value, item).flatMap(right -> compared(operator, left, right));
    }

    /// A row that fails, or grants a permission, says nothing about a value.
    private Option<String> answer(Value.Field answer, String gives, Option<Integer> item) {
        return answer.value() instanceof Fields value && value.get("failsWith")
                                                              .isEmpty() && value.get("granted")
                                                                                 .isEmpty()
               ? fact(given(gives,
                            answer.key()),
                      item).flatMap(left -> term(value, item).flatMap(right -> same(left, right)))
                     .orElse(() -> gap(given(gives,
                                             answer.key())))
               : Option.none();
    }

    // ---- rounding
    /// `to_int` goes down to the next whole number. Half up, and up, go away from zero.
    private Option<Term> rounded(Term term, Fields rounding) {
        var mode = rounding.text("mode").or("exact");

        if (mode.equals("exact")) {
            return Option.some(term);
        }

        return Known.part(rounding, "to")
                    .flatMap(step -> step.text("number"))
                    .map(BigDecimal::new)
                    .filter(step -> step.signum() > 0 && term.sort() == Sort.NUMBER)
                    .flatMap(step -> rounded(mode,
                                             Term.apply("/",
                                                        term.text(),
                                                        Term.number(step).text())).map(whole -> Term.term(Term.apply("*",
                                                                                                                     Term.apply("to_real",
                                                                                                                                whole),
                                                                                                                     Term.number(step).text()),
                                                                                                          Sort.NUMBER)));
    }

    private static Option<String> rounded(String mode, String value) {
        var down = "(to_int " + value + ")";
        var up = "(- (to_int (- " + value + ")))";

        return switch (mode) {
            case "down" -> Option.some("(ite (>= " + value + " 0.0) " + down + " " + up + ")");
            case "up" -> Option.some("(ite (>= " + value + " 0.0) " + up + " " + down + ")");
            case "half up" -> Option.some("(ite (>= " + value + " 0.0) (to_int (+ " + value + " 0.5)) (- (to_int (+ (- " + value + ") 0.5))))");
            case "half even" -> Option.some("(let ((rest (- " + value + " (to_real " + down + ")))) (ite (or (< rest 0.5) (and (= rest 0.5) (= (mod " + down + " 2) 0))) " + down + " (+ " + down + " 1)))");
            default -> Option.none();
        };
    }

    // ---- values
    Option<Term> term(Fields value, Option<Integer> item) {
        return value.text("op")
                    .fold(() -> value.text("fact")
                                     .map(path -> fact(path, item))
                                     .orElse(() -> value.text("named")
                                                        .map(this::named))
                                     .or(() -> literal(value).orElse(() -> gap(value.text("source").or("a value")))),
                          operator -> operation(operator, value, item).orElse(() -> gap(value.text("source")
                                                                                             .or(operator))));
    }

    /// A configured value may be anything of its type.
    private Option<Term> named(String name) {
        return Option.option(known.named().get(name)).flatMap(named -> Known.part(named, "value").fold(() -> Known.part(named,
                                                                                                                        "type").flatMap(type -> declared(name,
                                                                                                                                                         type,
                                                                                                                                                         Option.none())),
                                                                                                       this::literal));
    }

    private Option<Term> literal(Fields value) {
        return Option.from(Stream.of(value.text("number")
                                          .flatMap(number -> number(new BigDecimal(number),
                                                                    value.text("unit").or(""))),
                                     value.text("case").map(this::aCase),
                                     value.text("text").map(text -> Term.whole(code("\"" + text + "\""),
                                                                               Sort.WORD)),
                                     value.text("named").flatMap(this::named),
                                     value.text("date")
                                          .flatMap(day -> read(() -> LocalDate.parse(day).toEpochDay(),
                                                               Sort.DAYS)),
                                     value.text("instant")
                                          .flatMap(instant -> read(() -> Instant.parse(instant).getEpochSecond(),
                                                                   Sort.SECONDS)),
                                     value.text("time")
                                          .flatMap(time -> read(() -> (long) LocalTime.parse(time).toSecondOfDay(),
                                                                Sort.CLOCK)),
                                     value.text("weekday")
                                          .flatMap(day -> read(() -> (long) DayOfWeek.valueOf(day.toUpperCase()).ordinal(),
                                                               Sort.WEEKDAY)))
                                 .flatMap(Option::stream)
                                 .findFirst());
    }

    private static Option<Term> read(org.pragmatica.lang.Functions.ThrowingFn0<Long> value, Sort sort) {
        return Result.lift(value)
                     .option()
                     .map(number -> Term.whole(number, sort));
    }

    private Term aCase(String name) {
        return switch (name) {
            case "yes" -> Term.YES;
            case "no" -> Term.NO;
            default -> Term.whole(code(name), Sort.WORD);
        };
    }

    /// Months and years have no fixed length.
    private static Option<Term> number(BigDecimal number, String unit) {
        if (unit.equals("months") || unit.equals("years")) {
            return Option.none();
        }

        return Option.some(Option.option(LENGTHS.get(unit)).fold(() -> Term.number(unit.equals("%")
                                                                                   ? number.movePointLeft(2)
                                                                                   : number),
                                                                 length -> Term.whole(number.multiply(BigDecimal.valueOf(length))
                                                                                            .longValue(),
                                                                                      Sort.LENGTH)));
    }

    // ---- operations
    private Option<Term> operation(String operator, Fields value, Option<Integer> item) {
        var operands = Known.each(value, "args").toList();

        return switch (operator) {
            case "count of", "sum of", "min of", "max of", "any of", "all of" -> ofItems(operator,
                                                                                         operands.getFirst().text("fact").or(""));
            case "position of" -> item.map(index -> Term.number(BigDecimal.valueOf(index + 1L)));
            case "is present", "is missing" -> operands.getFirst().text("fact").map(path -> presence(path, item)).map(is -> operator.equals("is present")
                                                                                                                            ? is
                                                                                                                            : Term.apply("not",
                                                                                                                                         is)).map(Term::truth);
            case "is", "is not" -> term(operands.getFirst(), item).map(fact -> isCase(fact, value)).map(is -> operator.equals("is")
                                                                                                              ? is
                                                                                                              : Term.apply("not",
                                                                                                                           is)).map(Term::truth);
            case "day of", "time of", "weekday of" -> term(operands.getFirst(), item).flatMap(time -> onClock(operator,
                                                                                                              time,
                                                                                                              value));
            default -> together(operands.stream().map(operand -> term(operand, item)).toList()).flatMap(terms -> several(operator,
                                                                                                                         terms));
        };
    }

    private String presence(String path, Option<Integer> item) {
        var name = name(path + " is present",
                        known.itemOf(path).flatMap(_ -> item));

        declarations.add("(declare-const " + name + " Bool)");
        facts.putIfAbsent(name,
                          Shown.shown(path + " is present", Fields.one("type", "yes or no")));

        return name;
    }

    private String isCase(Term fact, Fields value) {
        return Term.any(value.items("cases")
                             .stream()
                             .filter(Value.Text.class::isInstance)
                             .map(Value.Text.class::cast)
                             .map(text -> aCase(text.text()))
                             .map(one -> Term.apply("=",
                                                    fact.text(),
                                                    one.text()))
                             .toList());
    }

    private Option<Term> several(String operator, List<Term> terms) {
        return terms.stream()
                    .skip(1)
                    .reduce(Option.some(terms.getFirst()),
                            (left, right) -> left.flatMap(one -> two(operator, one, right)),
                            (one, _) -> one);
    }

    private Option<Term> two(String operator, Term left, Term right) {
        return switch (operator) {
            case "=" -> same(left, right).map(Term::truth);
            case "!=" -> same(left, right).map(test -> Term.truth(Term.apply("not", test)));
            case "<", ">", "<=", ">=" -> compared(operator, left, right).map(Term::truth);
            case "min" -> chosen("<=", left, right);
            case "max" -> chosen(">=", left, right);
            case "days between" -> Option.some(Term.term("(to_real (- " + right.text() + " " + left.text() + "))",
                                                         Sort.NUMBER)).filter(_ -> left.sort() == Sort.DAYS && right.sort() == Sort.DAYS);
            case "+", "-" -> sum(operator, left, right);
            case "*" -> product(left, right);
            case "/" -> quotient(left, right);
            default -> Option.none();
        };
    }

    private static Option<String> same(Term left, Term right) {
        return Option.some(Term.apply("=", left.text(), right.text())).filter(_ -> left.sort() == right.sort());
    }

    private static Option<String> compared(String operator, Term left, Term right) {
        return Option.some(Term.apply(operator, left.text(), right.text())).filter(_ -> left.sort() == right.sort()
                                                                                        && left.sort() != Sort.WORD
                                                                                        && left.sort() != Sort.TRUTH);
    }

    private static Option<Term> chosen(String operator, Term left, Term right) {
        return compared(operator, left, right).map(test -> Term.term(Term.apply("ite", test, left.text(), right.text()),
                                                                     left.sort()));
    }

    private Option<Term> sum(String operator, Term left, Term right) {
        if (left.sort() == right.sort() && (left.sort() == Sort.NUMBER || left.sort() == Sort.LENGTH)) {
            return Option.some(Term.term(Term.apply(operator, left.text(), right.text()),
                                         left.sort()));
        }

        if (right.sort() != Sort.LENGTH) {
            return left.sort() == Sort.LENGTH && operator.equals("+")
                   ? sum(operator, right, left)
                   : Option.none();
        }

        return switch (left.sort()) {
            case SECONDS -> Option.some(Term.term(Term.apply(operator, left.text(), right.text()),
                                                  Sort.SECONDS));
            case DAYS -> Option.some(Term.term(Term.apply(operator,
                                                          left.text(),
                                                          Term.apply("div", right.text(), DAY)),
                                               Sort.DAYS));
            default -> Option.none();
        };
    }

    private static Option<Term> product(Term left, Term right) {
        return Option.some(Term.term(Term.apply("*", left.text(), right.text()),
                                     Sort.NUMBER)).filter(_ -> left.sort() == Sort.NUMBER && right.sort() == Sort.NUMBER);
    }

    /// What dividing by zero gives is not said, so a case that needs it is no real one.
    private Option<Term> quotient(Term left, Term right) {
        if (left.sort() != Sort.NUMBER || right.sort() != Sort.NUMBER) {
            return Option.none();
        }

        if (!right.text().matches("[0-9.]*[1-9][0-9.]*")) {
            gaps.add("dividing by something that may be zero");
        }

        return Option.some(Term.term(Term.apply("/", left.text(), right.text()),
                                     Sort.NUMBER));
    }

    // ---- clocks
    /// Only UTC is known here. Any other clock is some function of the point in time.
    private Option<Term> onClock(String operator, Term time, Fields value) {
        if (time.sort() == Sort.DAYS) {
            return Option.some(weekday(time.text())).filter(_ -> operator.equals("weekday of"));
        }

        if (time.sort() != Sort.SECONDS) {
            return Option.none();
        }

        var zone = Known.part(value, "zone")
                        .flatMap(where -> where.text("text")
                                               .orElse(() -> where.text("fact"))
                                               .orElse(() -> where.text("named")))
                        .or("");
        var local = zone.equals("UTC")
                    ? time.text()
                    : Term.apply(clock(zone), time.text());
        var day = Term.apply("div", local, DAY);

        return Option.some(switch (operator) {
            case "day of" -> Term.term(day, Sort.DAYS);
            case "time of" -> Term.term(Term.apply("mod", local, DAY), Sort.CLOCK);
            default -> weekday(day);
        });
    }

    /// 1 January 1970 was a Thursday.
    private static Term weekday(String day) {
        return Term.term("(mod (+ " + day + " 3) 7)", Sort.WEEKDAY);
    }

    private String clock(String zone) {
        var name = "|clock in " + zone + "|";

        gaps.add("the clock in " + zone);
        declarations.add("(declare-fun " + name + " (Int) Int)");

        return name;
    }

    // ---- lists
    private Option<Term> ofItems(String operator, String path) {
        usesLists = true;
        int dot = path.indexOf('.');
        var list = dot < 0
                   ? path
                   : path.substring(0, dot);

        return items(list, 0).flatMap(items -> operator.equals("count of")
                                               ? Option.some(sum(items.stream()
                                                                      .map(item -> "(ite " + item.isThere()
                                                                                  + " 1.0 0.0)")
                                                                      .toList(),
                                                                 Sort.NUMBER))
                                               : values(operator,
                                                        path,
                                                        items,
                                                        dot < 0
                                                        ? ""
                                                        : path.substring(dot)));
    }

    private Option<Term> values(String operator, String path, List<Item> items, String field) {
        return together(items.stream().map(item -> fact(item.fact() + field,
                                                        Option.some(item.index()))).toList()).flatMap(values -> switch (operator) {
            case "min of" -> extreme("<=", operator + " " + path, items, values);
            case "max of" -> extreme(">=", operator + " " + path, items, values);
            default -> values(operator, items, values);
        });
    }

    /// One of the items has it, and none is beyond it. Of an empty list nothing is said, so what is proved holds with any
    /// value there.
    private Option<Term> extreme(String operator, String what, List<Item> items, List<Term> values) {
        var extreme = Term.term("|" + what + "|",
                                values.getFirst().sort());

        if (compared(operator, extreme, values.getFirst()).isEmpty()) {
            return Option.none();
        }

        if (declarations.add("(declare-const " + extreme.text()
                            + " " + (extreme.sort() == Sort.NUMBER
                                     ? "Real"
                                     : "Int")
                            + ")")) {
            var isOne = Term.any(each(items, values, "(and %s (= " + extreme.text() + " %s))"));
            var isSome = Term.any(items.stream().map(Item::isThere).toList());

            statements.add(Term.all(each(items, values, "(=> %s (" + operator + " " + extreme.text() + " %s))")));
            statements.add(isFilled
                           ? isOne
                           : Term.apply("=>", isSome, isOne));
            if (!isFilled) {
                gaps.add("an empty list has no `" + what + "`");
            }
        }

        return Option.some(extreme);
    }

    private static Option<Term> values(String operator, List<Item> items, List<Term> values) {
        var sort = values.getFirst().sort();

        return switch (operator) {
            case "sum of" -> Option.some(sum(each(items,
                                                  values,
                                                  "(ite %s %s " + (sort == Sort.NUMBER
                                                                   ? "0.0)"
                                                                   : "0)")),
                                             sort)).filter(_ -> sort == Sort.NUMBER || sort == Sort.LENGTH);
            case "any of" -> Option.some(Term.truth(Term.any(each(items, values, "(and %s %s)")))).filter(_ -> sort == Sort.TRUTH);
            case "all of" -> Option.some(Term.truth(Term.all(each(items, values, "(=> %s %s)")))).filter(_ -> sort == Sort.TRUTH);
            default -> Option.none();
        };
    }

    private static List<String> each(List<Item> items, List<Term> values, String text) {
        return IntStream.range(0,
                               items.size())
                        .mapToObj(i -> text.formatted(items.get(i).isThere(),
                                                      values.get(i).text()))
                        .toList();
    }

    private static Term sum(List<String> values, Sort sort) {
        return Term.term(values.size() == 1
                         ? values.getFirst()
                         : Term.apply("+", values.toArray(String[]::new)),
                         sort);
    }

    /// A list that a formula picks from another has the items of that one for which its test holds.
    private Option<List<Item>> items(String list, int depth) {
        var picks = Option.option(known.rules().get(list))
                          .flatMap(rule -> Option.from(Known.each(rule, "formulas")
                                                            .filter(formula -> given(rule.text("gives").or(""),
                                                                                     formula.text("name").or("")).equals(list))
                                                            .findFirst()))
                          .flatMap(formula -> Known.part(formula, "value"));

        return picks.fold(() -> own(list),
                          value -> value.text("op")
                                        .equals(Option.some("where")) && depth < known.facts()
                                                                                      .size()
                                   ? picked(value, depth)
                                   : Option.none());
    }

    private Option<List<Item>> own(String list) {
        var of = Option.option(known.facts().get(list)).flatMap(fact -> fact.text("of")).or("");

        if (!Option.option(known.listOf().get(of)).equals(Option.option(known.listOf().get(list)))) {
            return Option.none();
        }

        return together(IntStream.range(0, bound)
                                 .mapToObj(i -> isThere(list, i).map(there -> Item.item(i, there, of)))
                                 .toList());
    }

    private Option<List<Item>> picked(Fields value, int depth) {
        var from = Option.from(Known.each(value, "args").findFirst()).flatMap(list -> list.text("fact"));
        var over = Known.part(value, "over");
        var field = "." + value.text("field").or("");

        return from.flatMap(list -> items(list, depth + 1))
                   .flatMap(items -> together(items.stream()
                                                   .map(item -> fact(item.fact() + field,
                                                                     Option.some(item.index())).flatMap(left -> over.flatMap(limit -> term(limit,
                                                                                                                                           Option.none()))
                                                                                                                    .flatMap(right -> compared(">",
                                                                                                                                               left,
                                                                                                                                               right)))
                                                                    .map(test -> Item.item(item.index(),
                                                                                           Term.apply("and",
                                                                                                      item.isThere(),
                                                                                                      test),
                                                                                           item.fact())))
                                                   .toList()));
    }
}
