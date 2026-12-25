package org.pragmatica.pspec.writing;

import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;


/// Writes the rows of a rule or of its examples as a table. First come the columns that ask, then those that answer.
final class Grid {
    private Grid() {}

    static List<String> numbered(List<Fields> rows) {
        var plain = cells(rows);

        return lines(IntStream.range(0,
                                     plain.size())
                              .mapToObj(i -> Stream.concat(Stream.of(i == 0
                                                                     ? "#"
                                                                     : String.valueOf(i)),
                                                           plain.get(i).stream())
                                                   .toList())
                              .toList());
    }

    static List<String> plain(List<Fields> rows) {
        return lines(cells(rows));
    }

    private static List<List<String>> cells(List<Fields> rows) {
        var asked = columns(rows, "when");
        var answered = columns(rows, "then");
        var header = Stream.concat(asked.stream(), answered.stream()).toList();

        return Stream.concat(Stream.of(header),
                             rows.stream()
                                 .map(row -> Stream.concat(cells(row, "when", asked),
                                                           cells(row, "then", answered)).toList()))
                     .toList();
    }

    private static List<String> columns(List<Fields> rows, String part) {
        return rows.stream()
                   .flatMap(row -> Phrases.fields(row, part)
                                          .fields()
                                          .stream())
                   .map(Field::key)
                   .distinct()
                   .toList();
    }

    private static Stream<String> cells(Fields row, String part, List<String> columns) {
        return columns.stream()
                      .map(column -> cell(Phrases.fields(Phrases.fields(row, part),
                                                         column)));
    }

    private static String cell(Fields value) {
        if (Phrases.isSaid(value, "any")) {
            return "any";
        }

        if (Phrases.isSaid(value, "granted")) {
            return "granted";
        }

        if (Phrases.isSaid(value, "failsWith")) {
            return "fails with " + Phrases.text(value, "failsWith");
        }

        if (Phrases.isSaid(value, "not")) {
            return "not " + Phrases.value(Phrases.fields(value, "not"));
        }

        if (Phrases.isSaid(value, "over")) {
            return "over " + Phrases.value(Phrases.fields(value, "over"));
        }

        if (Phrases.isSaid(value, "atLeast")) {
            return "at least " + Phrases.value(Phrases.fields(value, "atLeast"));
        }

        return Phrases.isSaid(value, "list")
               ? list(value)
               : Phrases.value(value);
    }

    private static String list(Fields value) {
        var items = Phrases.items(value, "list")
                           .map(item -> Phrases.items(item, "record")
                                               .map(Phrases::value)
                                               .collect(Collectors.joining(", ",
                                                                           "(",
                                                                           ")")))
                           .toList();

        return items.isEmpty()
               ? "empty"
               : String.join(", ", items);
    }

    private static List<String> lines(List<List<String>> rows) {
        var widths = IntStream.range(0,
                                     rows.getFirst().size())
                              .map(i -> rows.stream()
                                            .mapToInt(row -> row.get(i)
                                                                .length())
                                            .max()
                                            .orElse(0))
                              .boxed()
                              .toList();
        var rule = widths.stream().map(width -> "-".repeat(width + 2)).collect(Collectors.joining("|", "|", "|"));

        return IntStream.range(0,
                               rows.size())
                        .boxed()
                        .flatMap(i -> i == 0
                                      ? Stream.of(line(rows.get(i),
                                                       widths),
                                                  rule)
                                      : Stream.of(line(rows.get(i),
                                                       widths)))
                        .toList();
    }

    private static String line(List<String> cells, List<Integer> widths) {
        return IntStream.range(0,
                               cells.size())
                        .mapToObj(i -> cells.get(i) + " ".repeat(widths.get(i) - cells.get(i).length()))
                        .collect(Collectors.joining(" | ", "| ", " |"));
    }
}
