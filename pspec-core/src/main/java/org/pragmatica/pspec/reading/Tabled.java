package org.pragmatica.pspec.reading;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.time.LocalTime;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.reading.Region.Constant;
import org.pragmatica.pspec.reading.Region.Question;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// A table answers every question once: some row fits whatever comes, in an exclusive table only one, and in a first-match
/// table every row decides something. Tables that compare with a fact, or with a configured value, are left alone: what
/// fits there is known only when the process runs.
record Tabled(String file, Node root, Kinds kinds, Set<Integer> wrong) {
    private static final String NUMBER = "#";
    private static final String EXCLUSIVE = "exclusive table";
    private static final Pattern VALIDITY = Pattern.compile("(.+) to (.+)");
    private static final Set<String> WHOLE = Set.of("whole number", "date");

    private static final Map<String, Integer> SECONDS = Map.of("seconds",
                                                               1,
                                                               "minutes",
                                                               60,
                                                               "hours",
                                                               3_600,
                                                               "days",
                                                               86_400,
                                                               "weeks",
                                                               604_800);

    /// A table with a line that is refused already is not looked at: what it lacks may be what was meant there.
    static Tabled tabled(String file, Node root, Kinds kinds, List<Refusal> known) {
        return new Tabled(file,
                          root,
                          kinds,
                          known.stream().map(Refusal::line).collect(Collectors.toSet()));
    }

    List<Refusal> refusals() {
        return root.all("Rule")
                   .flatMap(rule -> Stream.concat(versions(rule),
                                                  Stream.concat(Stream.of(rule),
                                                                rule.children("Version").stream())
                                                        .flatMap(holder -> holder.children("Table")
                                                                                 .stream())
                                                        .flatMap(table -> table(rule, table))))
                   .toList();
    }

    // ---- one table
    private Stream<Refusal> table(Node rule, Node table) {
        var rows = Rules.rows(table);
        var data = Rules.data(table);

        if (!isWhole(table)) {
            return Stream.empty();
        }

        var given = Typing.given(rule);
        var asked = IntStream.range(0,
                                    rows.getFirst().size())
                             .filter(i -> isAsked(rows.getFirst().get(i),
                                                  given))
                             .boxed()
                             .toList();
        var questions = data.stream()
                            .map(row -> asked.stream()
                                             .map(i -> question(row.get(i),
                                                                rows.getFirst().get(i)))
                                             .toList())
                            .toList();

        if (questions.stream().flatMap(List::stream).anyMatch(Option::isEmpty)) {
            return Stream.empty();
        }

        var known = questions.stream().map(row -> row.stream()
                                                     .flatMap(Option::stream)
                                                     .toList()).toList();
        var columns = asked.stream().map(rows.getFirst()::get).toList();
        var regions = IntStream.range(0,
                                      columns.size())
                               .mapToObj(i -> regions(columns.get(i),
                                                      known.stream().map(row -> row.get(i)).toList()))
                               .toList();
        var lines = lines(table);

        return refusals(Coverage.coverage(columns, regions, known), rule, table.line(), lines);
    }

    /// It has rows, every row has all its cells, and nothing in it is refused already.
    boolean isWhole(Node table) {
        int columns = Rules.rows(table).getFirst().size();

        return ! Rules.data(table).isEmpty()
               && Rules.data(table)
                       .stream()
                       .allMatch(row -> row.size() == columns)
               && table.children()
                       .stream()
                       .map(Node::line)
                       .noneMatch(wrong::contains);
    }

    /// Where the rows stand.
    static List<Integer> lines(Node table) {
        return table.children()
                    .stream()
                    .skip(1)
                    .filter(line -> !Rules.isRule(Rules.cells(line.text())))
                    .map(Node::line)
                    .toList();
    }

    static boolean isAsked(String column, String given) {
        return ! column.equals(NUMBER)
               && !column.equals(given)
               && (column.contains(" ") || Node.isFact(column));
    }

    private Stream<Refusal> refusals(Coverage coverage, Node rule, int first, List<Integer> lines) {
        var gap = coverage.gap()
                          .map(when -> Refusal.refusal(Fault.TABLE_GAP,
                                                       file,
                                                       first,
                                                       "no row of " + rule.name() + " fits " + when))
                          .stream();
        boolean isExclusive = rule.children("RuleKey")
                                  .stream()
                                  .map(Node::pair)
                                  .anyMatch(pair -> pair.key()
                                                        .equals("kind") && pair.value()
                                                                               .equals(EXCLUSIVE));

        return Stream.concat(gap,
                             IntStream.range(1,
                                             lines.size())
                                      .boxed()
                                      .flatMap(row -> isExclusive
                                                      ? overlap(coverage, row, lines)
                                                      : idle(coverage, row, lines)));
    }

    private Stream<Refusal> overlap(Coverage coverage, int row, List<Integer> lines) {
        return IntStream.range(0, row)
                        .boxed()
                        .flatMap(other -> coverage.both(other, row)
                                                  .map(when -> Refusal.refusal(Fault.ROWS_OVERLAP,
                                                                               file,
                                                                               lines.get(row),
                                                                               "rows " + (other + 1)
                                                                              + " and " + (row + 1)
                                                                              + " both fit " + when
                                                                              + "; in an exclusive table only one may"))
                                                  .stream());
    }

    private Stream<Refusal> idle(Coverage coverage, int row, List<Integer> lines) {
        return coverage.decided(row)
                       .isPresent()
               ? Stream.empty()
               : Stream.of(Refusal.refusal(Fault.ROW_NEVER_DECIDES,
                                           file,
                                           lines.get(row),
                                           "row " + (row + 1)
                                          + " never decides: the rows above it take everything it fits"));
    }

    // ---- cells
    private List<Region> regions(String column, List<Question> questions) {
        var type = kinds.of(column).or("");
        var cases = type.equals("yes or no")
                    ? List.of("yes", "no")
                    : type.startsWith(Kinds.CHOICE_OF)
                      ? Kinds.items(type.substring(Kinds.CHOICE_OF.length()))
                      : List.<String> of();

        return Region.regions(questions, cases, WHOLE.contains(type));
    }

    /// Nothing, when what the cell compares with is not known here.
    Option<Question> question(String cell, String column) {
        if (cell.equals("any")) {
            return Option.some(Question.any());
        }

        if (cell.startsWith("not ")) {
            return constant(cell.substring("not ".length()),
                            column).map(Question.Not::not);
        }

        if (cell.startsWith("over ")) {
            return bound(cell.substring("over ".length()),
                         column).map(Question.Over::over);
        }

        return cell.startsWith("at least ")
               ? bound(cell.substring("at least ".length()),
                       column).map(Question.AtLeast::atLeast)
               : constant(cell, column).map(Question.Is::is);
    }

    private Option<Constant> bound(String text, String column) {
        return constant(text, column).filter(value -> value.rank()
                                                           .isPresent());
    }

    Option<Constant> constant(String text, String column) {
        if (Names.YES_NO.contains(text) || Tables.isList(text) || kinds.names().cases(column).contains(text)) {
            return Option.some(Constant.constant(text, Option.none()));
        }

        return kinds.names()
                    .literal(text)
                    .flatMap(value -> value.text("named")
                                           .fold(() -> Option.some(value),
                                                 name -> kinds.names()
                                                              .literal(Option.option(kinds.named().get(name)).or(""))))
                    .filter(value -> value.text("fact")
                                          .isEmpty() && value.text("named")
                                                             .isEmpty())
                    .flatMap(value -> ranked(text, value));
    }

    /// Months and years have no fixed length, so they cannot be compared with days.
    private static Option<Constant> ranked(String text, Fields value) {
        if (value.text("text").isPresent()) {
            return Option.some(Constant.constant(value.text("text").map(said -> "\"" + said + "\"").or(text),
                                                 Option.none()));
        }

        return rank(value).map(rank -> Constant.constant(text, Option.some(rank)));
    }

    private static Option<BigDecimal> rank(Fields value) {
        return Option.from(Stream.of(value.text("number").flatMap(number -> number(number,
                                                                                   value.text("unit").or(""))),
                                     value.text("date").flatMap(Tabled::day),
                                     value.text("time")
                                          .flatMap(time -> read(() -> LocalTime.parse(time).toSecondOfDay())),
                                     value.text("instant")
                                          .flatMap(instant -> read(() -> Instant.parse(instant).getEpochSecond())))
                                 .flatMap(Option::stream)
                                 .findFirst());
    }

    private static Option<BigDecimal> number(String number, String unit) {
        return unit.equals("months") || unit.equals("years")
               ? Option.none()
               : Option.some(new BigDecimal(number).multiply(BigDecimal.valueOf(SECONDS.getOrDefault(unit, 1))));
    }

    static Option<BigDecimal> day(String date) {
        return read(() -> LocalDate.parse(date).toEpochDay());
    }

    /// `2026-02-30` looks like a date and is none.
    private static Option<BigDecimal> read(org.pragmatica.lang.Functions.ThrowingFn0<? extends Number> number) {
        return Result.lift(number)
                     .option()
                     .map(value -> BigDecimal.valueOf(value.longValue()));
    }

    // ---- versions
    record Span(int line, String text, Option<BigDecimal> from, Option<BigDecimal> to) {
        static Span span(int line, String text, Option<BigDecimal> from, Option<BigDecimal> to) {
            return new Span(line, text, from, to);
        }

        boolean has(BigDecimal day) {
            return from.filter(first -> first.compareTo(day) > 0)
                       .isEmpty() && to.filter(last -> last.compareTo(day) < 0)
                                       .isEmpty();
        }

        boolean startsBefore(Span other) {
            return from.isEmpty() || other.from.filter(its -> from.filter(mine -> mine.compareTo(its) < 0)
                                                                  .isPresent())
                                               .isPresent();
        }

        /// How many days lie between this one and the next; fewer than none when they overlap.
        Option<Integer> until(Span next) {
            return to.flatMap(end -> next.from.map(start -> start.subtract(end)
                                                                 .intValue() - 1));
        }
    }

    /// Before the first version and after the last there may be none: the rule did not exist, or does no more.
    private Stream<Refusal> versions(Node rule) {
        var spans = new ArrayList<>(rule.children("Version")
                                        .stream()
                                        .flatMap(version -> span(version).stream())
                                        .toList());

        spans.sort((one, other) -> one.startsBefore(other)
                                   ? -1
                                   : 1);

        return Stream.concat(spans.stream()
                                  .filter(span -> span.from()
                                                      .flatMap(from -> span.to()
                                                                           .map(to -> from.compareTo(to) > 0))
                                                      .or(false))
                                  .map(span -> Refusal.refusal(Fault.TABLE_GAP,
                                                               file,
                                                               span.line(),
                                                               "`" + span.text() + "` ends before it begins")),
                             IntStream.range(1,
                                             spans.size())
                                      .boxed()
                                      .flatMap(i -> between(rule,
                                                            spans.get(i - 1),
                                                            spans.get(i))));
    }

    private Stream<Refusal> between(Node rule, Span one, Span next) {
        int days = one.until(next).or(-1);

        if (days == 0) {
            return Stream.empty();
        }

        return Stream.of(days > 0
                         ? Refusal.refusal(Fault.TABLE_GAP,
                                           file,
                                           next.line(),
                                           "no version of " + rule.name()
                                          + " is valid between `" + one.text()
                                          + "` and `" + next.text()
                                          + "`")
                         : Refusal.refusal(Fault.ROWS_OVERLAP,
                                           file,
                                           next.line(),
                                           "`" + one.text() + "` and `" + next.text() + "` are valid on the same day"));
    }

    static Option<Span> span(Node version) {
        return version.first("Text")
                      .flatMap(text -> span(version.line(),
                                            text.text()));
    }

    private static Option<Span> span(int line, String text) {
        var validity = VALIDITY.matcher(text);

        return validity.matches()
               ? Option.some(Span.span(line, "valid " + text, day(validity.group(1)), day(validity.group(2))))
               : Option.none();
    }
}
