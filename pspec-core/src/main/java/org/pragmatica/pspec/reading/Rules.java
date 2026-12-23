package org.pragmatica.pspec.reading;

import java.util.Arrays;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Rule;
import org.pragmatica.pspec.reading.Node.Pair;


/// Reads the rules of a specification.
final class Rules {
    private static final String FAILS_WITH = "fails with ";
    private static final int GLANCE_COLUMNS = 3;
    private static final int GLANCE_ROWS = 5;

    private Rules() {}

    static Map<String, Rule> rules(Node root) {
        return root.all("Rule")
                   .map(Rules::rule)
                   .collect(Collectors.toMap(Rule::name,
                                             rule -> rule,
                                             (first, _) -> first));
    }

    private static Rule rule(Node node) {
        var keys = node.children("RuleKey")
                       .stream()
                       .map(Node::pair)
                       .collect(Collectors.toMap(Pair::key,
                                                 Pair::value,
                                                 (first, _) -> first));
        var own = node.children("Table").stream().map(Rules::rows).toList();
        var tables = Stream.concat(own.stream(),
                                   node.children("Version")
                                       .stream()
                                       .flatMap(v -> v.children("Table")
                                                      .stream())
                                       .map(Rules::rows))
                           .toList();
        var gives = gives(node,
                          Option.option(keys.get("gives")));
        var failures = tables.stream().flatMap(Rules::failures).distinct().toList();

        return Rule.rule(node.name(),
                         gives,
                         uses(node,
                              Option.option(keys.get("chosen by")),
                              tables,
                              gives),
                         failures,
                         failures.isEmpty()
                         ? cases(own)
                         : Option.none());
    }

    /// Without `gives`, a rule gives the facts its formulas are named after.
    private static Set<String> gives(Node node, Option<String> stated) {
        return stated.map(name -> Set.of(name))
                     .or(() -> node.children("Formula")
                                   .stream()
                                   .map(Declared::declaredName)
                                   .collect(Collectors.toSet()));
    }

    private static Set<String> uses(Node node,
                                    Option<String> chosenBy,
                                    List<List<List<String>>> tables,
                                    Set<String> gives) {
        var uses = new LinkedHashSet<String>();

        chosenBy.map(Node::rootOf).onPresent(uses::add);
        node.all("Formula").map(Node::facts).forEach(uses::addAll);
        tables.stream()
              .flatMap(rows -> rows.getFirst()
                                   .stream())
              .filter(Node::isFact)
              .map(Node::rootOf)
              .forEach(uses::add);
        uses.removeAll(gives);

        return uses;
    }

    private static Stream<String> failures(List<List<String>> rows) {
        return rows.stream()
                   .flatMap(List::stream)
                   .filter(cell -> cell.startsWith(FAILS_WITH))
                   .map(cell -> cell.substring(FAILS_WITH.length()));
    }

    /// A numbered table with one condition and one result, short enough to be read at a glance.
    private static Option<String> cases(List<List<List<String>>> tables) {
        return Option.from(tables.stream()
                                 .filter(rows -> rows.getFirst()
                                                     .size() == GLANCE_COLUMNS && rows.size() <= GLANCE_ROWS)
                                 .map(Rules::cases_)
                                 .findFirst());
    }

    private static String cases_(List<List<String>> rows) {
        return rows.stream()
                   .skip(2)
                   .filter(row -> row.size() == GLANCE_COLUMNS)
                   .map(row -> row.get(1) + ": " + row.get(2))
                   .collect(Collectors.joining(", "));
    }

    static List<List<String>> rows(Node table) {
        return table.children()
                    .stream()
                    .map(Node::text)
                    .map(Rules::cells)
                    .toList();
    }

    /// The rows below the names of the columns, without the line of dashes.
    static List<List<String>> data(Node table) {
        return rows(table).stream()
                   .skip(1)
                   .filter(row -> !isRule(row))
                   .toList();
    }

    static boolean isRule(List<String> row) {
        return row.stream()
                  .allMatch(cell -> cell.matches(":?-+:?"));
    }

    private static List<String> cells(String row) {
        return Arrays.stream(row.substring(1).split("(?<!\\\\)\\|"))
                     .map(String::strip)
                     .toList();
    }
}
