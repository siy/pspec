package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.stream.IntStream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Invariant;


/// Reads the invariants. The grammar keeps them flat: a name, then its keys, then the next name.
final class Invariants {
    private static final String FAILS_WITH = "fails with ";
    private static final String PROBLEM = "problem ";

    private Invariants() {}

    static List<Invariant> invariants(Node root) {
        return root.all("Invariants")
                   .flatMap(section -> grouped(section.children()).stream())
                   .map(Invariants::invariant)
                   .toList();
    }

    /// Splits flat children into groups, each a name and what follows it.
    static List<List<Node>> grouped(List<Node> nodes) {
        return grouped(nodes, "Name");
    }

    static List<List<Node>> grouped(List<Node> nodes, String first) {
        var starts = IntStream.range(0, nodes.size()).filter(i -> nodes.get(i)
                                                                       .kind()
                                                                       .equals(first)).boxed().toList();
        var groups = new ArrayList<List<Node>>();

        for (int i = 0; i < starts.size(); i++) {
            groups.add(nodes.subList(starts.get(i),
                                     i + 1 < starts.size()
                                     ? starts.get(i + 1)
                                     : nodes.size()));
        }

        return groups;
    }

    private static Invariant invariant(List<Node> group) {
        var keys = group.stream().filter(node -> node.kind()
                                                     .equals("InvKey")).toList();
        var uses = new LinkedHashSet<String>();
        var otherwise = Option.from(keys.stream()
                                        .map(Node::pair)
                                        .filter(pair -> pair.key()
                                                            .equals("else"))
                                        .map(Node.Pair::value)
                                        .findFirst());

        keys.stream().map(Node::facts).forEach(uses::addAll);

        return Invariant.invariant(group.getFirst().text(),
                                   uses,
                                   after(FAILS_WITH, otherwise),
                                   after(PROBLEM, otherwise),
                                   group.getFirst().line());
    }

    private static Option<String> after(String start, Option<String> text) {
        return text.filter(value -> value.startsWith(start))
                   .map(value -> value.substring(start.length())
                                      .strip());
    }
}
