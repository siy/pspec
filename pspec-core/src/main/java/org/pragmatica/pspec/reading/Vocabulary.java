package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.stream.Stream;


/// The closed sets of the language that the grammar does not hold, from `vocabulary.tsv`.
record Vocabulary(List<String> frontmatter,
                  List<String> required,
                  List<Replaced> operators,
                  List<String> failureModes) {
    record Replaced(String refused, String instead) {
        static Replaced replaced(List<String> cells) {
            return new Replaced(cells.get(1), cells.get(2));
        }
    }

    static Vocabulary vocabulary(String table) {
        var rows = table.lines()
                        .filter(line -> !line.isEmpty() && !line.startsWith("#"))
                        .map(line -> List.of(line.split("\t")))
                        .toList();

        return new Vocabulary(of(rows, "frontmatter").map(row -> row.get(1)).toList(),
                              of(rows, "frontmatter").filter(row -> row.get(2)
                                                                       .equals("required"))
                                .map(row -> row.get(1))
                                .toList(),
                              of(rows, "refused").map(Replaced::replaced).toList(),
                              of(rows, "key").filter(row -> row.get(1)
                                                               .equals("FailureMode"))
                                .map(row -> row.get(2))
                                .toList());
    }

    private static Stream<List<String>> of(List<List<String>> rows, String kind) {
        return rows.stream()
                   .filter(row -> row.getFirst()
                                     .equals(kind));
    }
}
