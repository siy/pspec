package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.reading.Region.Point;
import org.pragmatica.pspec.reading.Working.Formula;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// An example of a rule says what the table and the formulas of the rule say. An example that leaves out something the table asks, or that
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
                                                 .flatMap(row -> holders(rule, examples, row).flatMap(holder -> example(rule,
                                                                                                                        holder,
                                                                                                                        examples,
                                                                                                                        row))));
    }

    private Stream<Refusal> example(Node rule, Node holder, Sheet examples, int row) {
        return Stream.concat(holder.children("Table")
                                   .stream()
                                   .filter(tabled::isWhole)
                                   .map(Sheet::sheet)
                                   .flatMap(table -> example(rule, table, examples, row)),
                             formulas(rule, holder, examples, row));
    }

    /// The rule itself, and the version of it which is valid on the day the example names.
    private Stream<Node> holders(Node rule, Sheet examples, int row) {
        var valid = Typing.key(rule, "chosen by")
                          .flatMap(column -> examples.cell(row, column))
                          .flatMap(Tabled::day)
                          .flatMap(day -> Option.from(rule.children("Version")
                                                          .stream()
                                                          .filter(version -> Tabled.span(version)
                                                                                   .filter(span -> span.has(day))
                                                                                   .isPresent())
                                                          .findFirst()));

        return Stream.concat(Stream.of(rule), valid.stream());
    }

    // ---- formulas
    private Stream<Refusal> formulas(Node rule, Node holder, Sheet examples, int row) {
        var given = Typing.given(rule);
        var all = holder.children("Formula");
        var expressions = Expressions.expressions(tabled.kinds().names()).among(all.stream().map(Node::name));
        var formulas = all.stream()
                          .filter(formula -> !tabled.wrong()
                                                    .contains(formula.line()))
                          .flatMap(formula -> formula.first("Code")
                                                     .map(code -> Map.entry(formula.name(),
                                                                            Formula.formula(expressions.code(code),
                                                                                            formula.first("Rounding")
                                                                                                   .map(Node::text)
                                                                                                   .or(""),
                                                                                            tabled.kinds()
                                                                                                  .ofFormula(formula.name(),
                                                                                                             given))))
                                                     .stream())
                          .collect(Collectors.toMap(Map.Entry::getKey,
                                                    Map.Entry::getValue,
                                                    (one, _) -> one));
        var values = IntStream.range(0,
                                     examples.columns().size())
                              .boxed()
                              .collect(Collectors.toMap(examples.columns()::get,
                                                        examples.rows().get(row)::get,
                                                        (one, _) -> one));
        var working = Working.working(tabled.kinds(), values, formulas);

        return all.stream()
                  .map(Node::name)
                  .filter(formulas::containsKey)
                  .flatMap(name -> formula(working, name, examples, row).stream());
    }

    private Option<Refusal> formula(Working working, String name, Sheet examples, int row) {
        var formula = working.formulas().get(name);

        return examples.cell(row, name)
                       .flatMap(said -> formula.wanted()
                                               .flatMap(type -> working.written(said, type))
                                               .flatMap(stated -> working.formula(name)
                                                                         .filter(right -> stated.isSame(right)
                                                                                                .filter(same -> !same)
                                                                                                .isPresent()))
                                               .map(right -> Refusal.refusal(Fault.EXAMPLE_CONTRADICTS,
                                                                             file,
                                                                             examples.lines().get(row),
                                                                             "the example says that " + name
                                                                            + " is " + said
                                                                            + ", and `" + formula.expression()
                                                                                                 .text("source")
                                                                                                 .or("")
                                                                            + "` gives " + right.shown())));
    }

    // ---- tables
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
