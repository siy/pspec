package org.pragmatica.pspec.reading;

import java.util.Arrays;
import java.util.List;
import java.util.regex.MatchResult;
import java.util.regex.Pattern;
import java.util.stream.Stream;
import java.util.stream.IntStream;

import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Items;


/// Reads the tables of a rule: each row as what it asks and what it answers. `given` is the fact the rule gives; a
/// column named after it, or after one of its fields, is an answer.
record Tables(Names names, String given) {
    private static final String NUMBER = "#";
    private static final String FAILS_WITH = "fails with ";
    private static final String NOT = "not ";
    private static final String OVER = "over ";
    private static final String AT_LEAST = "at least ";
    private static final Pattern TUPLES = Pattern.compile("(\\([^()]*\\))(, *\\([^()]*\\))*");
    private static final Pattern TUPLE = Pattern.compile("\\(([^()]*)\\)");
    private static final Pattern COMMA = Pattern.compile(",(?=(?:[^\"]*\"[^\"]*\")*[^\"]*$)");

    static Tables tables(Names names, String given) {
        return new Tables(names, given);
    }

    static boolean isQuestion(String cell) {
        return cell.equals("any") || cell.startsWith(NOT) || cell.startsWith(OVER) || cell.startsWith(AT_LEAST);
    }

    static boolean isList(String cell) {
        return cell.equals("empty") || TUPLES.matcher(cell).matches();
    }

    /// The items of a list, each as the values it is written with.
    static Stream<List<String>> items(String cell) {
        return TUPLE.matcher(cell)
                    .results()
                    .map(tuple -> values(tuple.group(1)).toList());
    }

    List<Fields> rows(Node table) {
        var header = Rules.rows(table).getFirst();

        return Rules.data(table)
                    .stream()
                    .map(row -> row(header, row))
                    .toList();
    }

    private Fields row(List<String> header, List<String> cells) {
        return Fields.NONE.with("when", part(header, cells, false)).with("then", part(header, cells, true));
    }

    private Fields part(List<String> header, List<String> cells, boolean answers) {
        return Fields.fields(IntStream.range(0,
                                             header.size())
                                      .filter(i -> !header.get(i)
                                                          .equals(NUMBER) && isAnswer(header.get(i)) == answers)
                                      .mapToObj(i -> Value.Field.field(header.get(i),
                                                                       cell(i < cells.size()
                                                                            ? cells.get(i)
                                                                            : "",
                                                                            path(header.get(i)))))
                                      .toList());
    }

    private boolean isAnswer(String column) {
        return column.equals(given) || !column.contains(" ") && !Node.isFact(column);
    }

    private String path(String column) {
        return Node.isFact(column)
               ? column
               : given + "." + column;
    }

    private Value cell(String text, String path) {
        if (text.equals("any")) {
            return Fields.NONE.withFlag("any", true);
        }

        if (text.equals("granted")) {
            return Fields.NONE.withFlag("granted", true);
        }

        if (text.equals("empty")) {
            return Fields.NONE.with("list",
                                    Items.items(List.of()));
        }

        if (text.startsWith(FAILS_WITH)) {
            return Fields.one("failsWith",
                              text.substring(FAILS_WITH.length()));
        }

        if (text.startsWith(NOT)) {
            return Fields.NONE.with("not",
                                    names.value(text.substring(NOT.length()),
                                                path));
        }

        if (text.startsWith(OVER)) {
            return Fields.NONE.with("over",
                                    names.value(text.substring(OVER.length())));
        }

        if (text.startsWith(AT_LEAST)) {
            return Fields.NONE.with("atLeast",
                                    names.value(text.substring(AT_LEAST.length())));
        }

        return TUPLES.matcher(text).matches()
               ? Fields.NONE.with("list",
                                  Items.items(TUPLE.matcher(text).results().map(this::tuple).toList()))
               : names.value(text, path);
    }

    /// A record written as the values of its fields, in the order of its declaration.
    private Value tuple(MatchResult tuple) {
        return Fields.NONE.withItems("record",
                                     values(tuple.group(1)).map(text -> names.value(text, "")).toList());
    }

    private static Stream<String> values(String text) {
        return Arrays.stream(COMMA.split(text)).map(String::strip);
    }
}
