package org.pragmatica.pspec.reading;

import java.util.Arrays;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.peg.cst.CstArray;


/// One node of the parse tree. Nothing outside this package sees it.
record Node(CstArray tree, int index) {
    /// `- key: value`, without the commentary below it; a value that ends in a comma goes on on the next line.
    record Pair(String key, String value) {
        static Pair pair(String text) {
            var lines = text.split("\n");
            var value = new StringBuilder(lines[0].substring(lines[0].indexOf(':') + 1).strip());

            for (int i = 1; i < lines.length && value.toString().endsWith(","); i++) {
                value.append(' ').append(lines[i].strip());
            }

            return new Pair(lines[0].substring(2, lines[0].indexOf(':')),
                            value.toString());
        }

        List<String> list() {
            return list(value);
        }

        static List<String> list(String value) {
            return value.equals("none")
                   ? List.of()
                   : Arrays.stream(value.split(","))
                           .map(String::strip)
                           .toList();
        }
    }

    static Node node(CstArray tree, int index) {
        return new Node(tree, index);
    }

    static Node root(CstArray tree) {
        return node(tree, tree.rootIndex());
    }

    String kind() {
        return tree.kindNameAt(index);
    }

    String text() {
        return tree.textAt(index)
                   .toString()
                   .strip();
    }

    Pair pair() {
        return Pair.pair(text());
    }

    String firstLine() {
        return text().lines()
                   .findFirst()
                   .orElse("");
    }

    /// What stands between this node and a later one: an operator or a word that is no node of its own.
    String gap(Node later) {
        return tree.input()
                   .substring(tree.spanEnd(index),
                              tree.spanStart(later.index))
                   .strip();
    }

    int line() {
        return lineOf(tree.input(), tree.spanStart(index));
    }

    /// The reader puts one line break before the text, so the breaks before a place are its line number.
    static int lineOf(String input, int offset) {
        int at = offset;

        while (at < input.length() && Character.isWhitespace(input.charAt(at))) {
            at++;
        }

        return Math.max(1,
                        (int) input.substring(0, at).chars().filter(c -> c == '\n').count());
    }

    List<Node> children() {
        return tree.children(index)
                   .mapToObj(this::sibling)
                   .toList();
    }

    List<Node> children(String kind) {
        return children().stream()
                       .filter(child -> child.kind()
                                             .equals(kind))
                       .toList();
    }

    Stream<Node> all(String kind) {
        return IntStream.concat(IntStream.of(index),
                                tree.descendants(index))
                        .distinct()
                        .mapToObj(this::sibling)
                        .filter(node -> node.kind()
                                            .equals(kind));
    }

    Option<Node> first(String kind) {
        return Option.from(all(kind).findFirst());
    }

    /// The first name or name of a field in it; the grammar guarantees there is one where this is used.
    String name() {
        return Option.from(children().stream()
                                   .filter(child -> child.kind()
                                                         .equals("Name") || child.kind()
                                                                                 .equals("FieldName"))
                                   .findFirst())
                     .map(Node::named)
                     .or("");
    }

    /// `- kind:` names the field `kind`.
    String named() {
        return kind().equals("FieldName")
               ? text().replaceAll("^- |\\s*:$", "")
               : text();
    }

    Node parent() {
        return sibling(tree.parentAt(index));
    }

    /// The facts named in this node: the first word of every path that starts with a capital letter.
    Set<String> facts() {
        return all("Path").map(Node::text)
                  .map(Node::rootOf)
                  .filter(Node::isFact)
                  .collect(Collectors.toCollection(LinkedHashSet::new));
    }

    static String rootOf(String path) {
        return path.split("[.\\s]") [0];
    }

    /// `UTC` is written like a fact and is a zone.
    static boolean isFact(String name) {
        return ! name.isEmpty()
               && !name.equals("UTC")
               && Character.isUpperCase(name.charAt(0));
    }

    private Node sibling(int other) {
        return node(tree, other);
    }
}
