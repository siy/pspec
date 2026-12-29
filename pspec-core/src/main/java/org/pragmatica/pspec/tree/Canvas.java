package org.pragmatica.pspec.tree;

import java.util.ArrayList;
import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.IntStream;


/// Lines of text with failures in a column of their own, and forks that close parallel work on the right. It is
/// confined to one drawing.
final class Canvas {
    private static final int WIDTH = 72;
    private static final int NO_TAIL = -1;

    private final List<StringBuilder> rows = new ArrayList<>();
    private final List<String> failures = new ArrayList<>();
    private final List<Join> joins = new ArrayList<>();

    private record Join(List<Integer> ends, int tail, String gives) {
        static Join join(List<Integer> ends, int tail, String gives) {
            return new Join(ends, tail, gives);
        }
    }

    private Canvas() {}

    static Canvas canvas(String title) {
        var canvas = new Canvas();

        canvas.add(title, "");

        return canvas;
    }

    /// Something that can be drawn below a prefix. It returns the row its work ends on, where a fork picks it up.
    interface Item {
        int draw(String prefix, boolean last);
    }

    /// Returns the row of the first line; text wider than the page goes on below, indented.
    int line(String prefix, boolean last, String text, List<String> failures) {
        int first = add(prefix + (last
                                  ? "└─ "
                                  : "├─ "),
                        failures.isEmpty()
                        ? ""
                        : "✗ " + String.join(", ", failures));
        boolean empty = true;

        for (var word : text.split(" ", -1)) {
            if (!empty && rows.getLast().length() + 1 + word.length() > WIDTH) {
                rows.getLast().setLength(rows.getLast().toString().stripTrailing().length());
                add(prefix + (last
                              ? "     "
                              : "│    "),
                    "");
                empty = true;
            }

            rows.getLast().append(empty
                                  ? ""
                                  : " ").append(word);
            empty = false;
        }

        return first;
    }

    /// Draws the items one below the other and returns the rows their work ends on.
    List<Integer> items(List<Item> items, String prefix) {
        return IntStream.range(0,
                               items.size())
                        .mapToObj(i -> items.get(i)
                                            .draw(prefix,
                                                  i == items.size() - 1))
                        .toList();
    }

    /// A line with others below it.
    Item headed(String text, List<Item> below) {
        return (prefix, last) -> {
            int row = line(prefix, last, text, List.of());

            items(below,
                  prefix + (last
                            ? "   "
                            : "│  "));

            return row;
        };
    }

    /// Closes parallel work and returns the row it ends on: the tail that names what it gives, or its last branch. An
    /// inner fork that runs straight into this one leaves the naming to it.
    int join(List<Integer> ends, String gives, String prefix, boolean last) {
        joins.replaceAll(join -> ends.contains(join.tail())
                                 ? Join.join(join.ends(), join.tail(), "")
                                 : join);
        if (gives.isEmpty()) {
            joins.add(Join.join(ends, NO_TAIL, ""));

            return ends.getLast();
        }

        int tail = add(prefix + (last
                                 ? " "
                                 : "│"),
                       "");

        joins.add(Join.join(ends, tail, "gives " + gives));

        return tail;
    }

    String text() {
        joins.forEach(this::draw);
        int column = IntStream.range(0,
                                     rows.size())
                              .filter(this::hasFailures)
                              .map(i -> rows.get(i)
                                            .length())
                              .max()
                              .orElse(0) + 2;

        return IntStream.range(0,
                               rows.size())
                        .mapToObj(i -> hasFailures(i)
                                       ? pad(rows.get(i),
                                             column) + failures.get(i)
                                       : rows.get(i)
                                             .toString())
                        .collect(Collectors.joining("\n", "", "\n"));
    }

    private boolean hasFailures(int row) {
        return ! failures.get(row)
                         .isEmpty();
    }

    private int add(String text, String failure) {
        rows.add(new StringBuilder(text));
        failures.add(failure);

        return rows.size() - 1;
    }

    /// Inner forks come first. An outer fork that starts where an inner one ends turns its corner into a tee.
    private void draw(Join join) {
        int first = join.ends().getFirst();
        int bottom = Math.max(join.ends().getLast(),
                              join.tail());

        if (first == bottom) {
            return;
        }

        int column = IntStream.rangeClosed(first, bottom).map(i -> rows.get(i)
                                                                       .length()).max().orElse(0) + 2;

        for (int i = first; i <= bottom; i++) {
            if (i == join.tail()) {
                pad(rows.get(i), column).append(join.gives().isEmpty()
                                                ? "└"
                                                : "└─ " + join.gives());
            } else if (join.ends().contains(i)) {
                connect(rows.get(i), column).append(i == first
                                                    ? '┐'
                                                    : i == bottom
                                                      ? '┘'
                                                      : '┤');
            } else {
                pad(rows.get(i), column).append('│');
            }
        }
    }

    private static StringBuilder connect(StringBuilder row, int column) {
        char end = row.charAt(row.length() - 1);

        if (end == '┘') {
            row.setCharAt(row.length() - 1, '┴');
        } else if (end != '└') {
            row.append(' ');
        }

        return row.append("─".repeat(column - row.length()));
    }

    private static StringBuilder pad(StringBuilder row, int column) {
        return row.append(" ".repeat(column - row.length()));
    }
}
