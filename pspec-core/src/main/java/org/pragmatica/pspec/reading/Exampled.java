package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.reading.Region.Point;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// An example of a rule says what the table of the rule says. An example that leaves out something the table asks, or that
/// no version is valid for, is not looked at. Neither is one whose table is refused already.
record Exampled(String file, Node root, Tabled tabled) {
    static Exampled exampled(String file, Node root, Tabled tabled) {
        return new Exampled(file, root, tabled);
    }

    /// A table as the names of its columns and its rows; `lines` has where each row stands.
    private record Sheet(List<String> columns, List<List<String>> rows, List<Integer> lines) {
        static Sheet sheet(Node table) {
            return new Sheet(Rules.rows(table).getFirst(),
                             Rules.data(table),
                             Tabled.lines(table));
        }

        Option<String> cell(int row, String column) {
            return Option.from(IntStream.range(0,
                                               Math.min(columns.size(),
                                                        rows.get(row).size()))
                                        .filter(i -> columns.get(i)
                                                            .equals(column))
                                        .mapToObj(rows.get(row)::get)
                                        .findFirst());
        }
    }

    List<Refusal> refusals() {
        return root.all("Rule")
                   .flatMap(this::rule)
                   .toList();
    }

    private Stream<Refusal> rule(Node rule) {
        return rule.children("Examples")
                   .stream()
                   .flatMap(examples -> examples.children("Table")
                                                .stream())
                   .filter(tabled::isWhole)
                   .map(Sheet::sheet)
                   .flatMap(examples -> IntStream.range(0,
                                                        examples.rows().size())
                                                 .boxed()
                                                 .flatMap(row -> table(rule, examples, row).filter(tabled::isWhole)
                                                                      .map(Sheet::sheet)
                                                                      .stream()
                                                                      .flatMap(table -> example(rule,
                                                                                                table,
                                                                                                examples,
                                                                                                row))));
    }

    /// The table of the rule, or that of the version which is valid on the day the example names.
    private Option<Node> table(Node rule, Sheet examples, int row) {
        var own = Option.from(rule.children("Table").stream().findFirst());

        return own.orElse(() -> Typing.key(rule, "chosen by")
                                      .flatMap(column -> examples.cell(row, column))
                                      .flatMap(Tabled::day)
                                      .flatMap(day -> Option.from(rule.children("Version")
                                                                      .stream()
                                                                      .filter(version -> Tabled.span(version)
                                                                                               .filter(span -> span.has(day))
                                                                                               .isPresent())
                                                                      .flatMap(version -> version.children("Table")
                                                                                                 .stream())
                                                                      .findFirst())));
    }

    private Stream<Refusal> example(Node rule, Sheet table, Sheet examples, int row) {
        var given = Typing.given(rule);
        var asked = table.columns().stream().filter(column -> Tabled.isAsked(column, given)).toList();

        for (int i = 0; i < table.rows().size(); i++) {
            var decides = fits(asked, table, i, examples, row);

            if (decides.isEmpty()) {
                return Stream.empty();
            }

            if (decides.or(false)) {
                return answers(rule, given, table, i, examples, row);
            }
        }

        return Stream.empty();
    }

    /// Nothing, when that cannot be known.
    private Option<Boolean> fits(List<String> asked, Sheet table, int i, Sheet examples, int row) {
        var fits = asked.stream()
                        .filter(column -> !table.cell(i, column)
                                                .filter("any"::equals)
                                                .isPresent())
                        .map(column -> table.cell(i, column)
                                            .flatMap(cell -> tabled.question(cell, column))
                                            .flatMap(question -> examples.cell(row, column)
                                                                         .flatMap(cell -> tabled.constant(cell, column))
                                                                         .map(value -> Point.point(value).fits(question))))
                        .toList();

        if (fits.stream().anyMatch(Option.some(false)::equals)) {
            return Option.some(false);
        }

        return fits.stream()
                   .allMatch(Option::isPresent)
               ? Option.some(true)
               : Option.none();
    }

    private Stream<Refusal> answers(Node rule, String given, Sheet table, int i, Sheet examples, int row) {
        return table.columns()
                    .stream()
                    .filter(column -> !column.equals("#") && !Tabled.isAsked(column, given))
                    .flatMap(column -> table.cell(i, column)
                                            .flatMap(right -> examples.cell(row, column)
                                                                      .filter(said -> !isSame(right, said, column))
                                                                      .map(said -> Refusal.refusal(Fault.EXAMPLE_CONTRADICTS,
                                                                                                   file,
                                                                                                   examples.lines()
                                                                                                           .get(row),
                                                                                                   "the example says that " + column
                                                                                                  + " is " + said
                                                                                                  + ", and row " + (i + 1)
                                                                                                  + " of " + rule.name()
                                                                                                  + " says " + right)))
                                            .stream());
    }

    private boolean isSame(String right, String said, String column) {
        return right.equals(said) || tabled.constant(right, column)
                                           .flatMap(one -> tabled.constant(said, column)
                                                                 .map(one::isSame))
                                           .or(false);
    }
}
