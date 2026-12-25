package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.Set;
import java.util.stream.IntStream;
import java.util.stream.Stream;
import java.util.stream.Collectors;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;


/// Reads expressions, conditions and scopes. `formulas` names the other formulas of the same rule, which an expression
/// may use.
record Expressions(Names names, Set<String> formulas) {
    private static final Set<String> WEEKDAYS = Set.of("monday",
                                                       "tuesday",
                                                       "wednesday",
                                                       "thursday",
                                                       "friday",
                                                       "saturday",
                                                       "sunday");

    private static final String IN_PLACE = " in place ";

    static Expressions expressions(Names names) {
        return new Expressions(names, Set.of());
    }

    Expressions among(Stream<String> others) {
        return new Expressions(names,
                               others.collect(Collectors.toSet()));
    }

    /// An expression with its text, for people and for messages.
    Fields code(Node code) {
        var text = code.text();

        return withText(text.substring(1, text.length() - 1).strip(),
                        expression(code.children("Expr").getFirst()));
    }

    private static Fields withText(String text, Fields read) {
        return Fields.fields(Stream.concat(Fields.one("source",
                                                      oneSpaced(text)).fields().stream(),
                                           read.fields().stream())
                                   .toList());
    }

    private static String oneSpaced(String text) {
        return text.replaceAll("\\s+", " ");
    }

    /// What stands after `after`: a fact or an expression.
    Fields moment(Node after) {
        var name = after.first("Path").map(Node::text).or("");

        return Option.from(after.children("Code").stream().findFirst()).fold(() -> names.reference(name),
                                                                             code -> code(code));
    }

    // ---- conditions
    /// The tests of a condition; all of them must hold.
    List<Fields> condition(Node node) {
        return node.all("Test")
                   .map(this::test)
                   .toList();
    }

    Fields test(Node test) {
        return Option.from(test.children("Code").stream().findFirst()).fold(() -> withText(test.text(), is(test)),
                                                                            code -> code(code));
    }

    private Fields is(Node test) {
        var path = test.children("Path").getFirst();
        var cases = test.children("CaseName");
        var negated = path.gap(cases.getFirst()).endsWith(" not");
        var first = cases.getFirst().text();
        var fact = names.reference(path.text());

        return switch (first) {
            case "present" -> operation(negated
                                        ? "is missing"
                                        : "is present",
                                        fact);
            case "missing" -> operation(negated
                                        ? "is present"
                                        : "is missing",
                                        fact);
            default -> operation(negated
                                 ? "is not"
                                 : "is",
                                 fact).withTexts("cases",
                                                 cases.stream().map(Node::text).map(Expressions::oneSpaced));
        };
    }

    Fields scope(Node key) {
        var text = key.pair().value();
        var scope = key.children("Scope").getFirst();
        var words = scope.children("Name").stream().map(Node::text).toList();

        if (text.startsWith("each ")) {
            return Fields.one("each",
                              words.getFirst())
                         .with("of",
                               words.getLast());
        }

        return words.isEmpty()
               ? Fields.one("the", "process")
               : Fields.one("groupsOf",
                            words.getFirst())
                       .withFlag("inPlace",
                                 text.contains(IN_PLACE))
                       .withTexts("by",
                                  scope.all("Path").map(Node::text));
    }

    // ---- expressions
    private Fields expression(Node node) {
        return leftToRight(node.children().stream().filter(child -> child.kind()
                                                                         .equals("Sum")).toList(),
                           this::sum,
                           (left, right) -> Option.from(node.children("CmpOp").stream().findFirst())
                                                  .map(Node::text)
                                                  .or(""));
    }

    private Fields sum(Node node) {
        return leftToRight(node.children("Prod"), this::product, Node::gap);
    }

    private Fields product(Node node) {
        return leftToRight(node.children("Unary"), this::unary, Node::gap);
    }

    private interface Reader {
        Fields read(Node node);
    }

    private interface Operator {
        String between(Node left, Node right);
    }

    private static Fields leftToRight(List<Node> nodes, Reader reader, Operator operator) {
        return IntStream.range(1,
                               nodes.size())
                        .boxed()
                        .reduce(reader.read(nodes.getFirst()),
                                (left, i) -> operation(operator.between(nodes.get(i - 1),
                                                                        nodes.get(i)),
                                                       left,
                                                       reader.read(nodes.get(i))),
                                (one, _) -> one);
    }

    private static Fields operation(String name, Fields... operands) {
        return Fields.one("op", name).withItems("args", List.of(operands));
    }

    private Fields unary(Node node) {
        var first = node.children().getFirst();

        return switch (first.kind()) {
            case "Agg" -> operation(firstWord(first) + " of",
                                    path(first.children("Path").getFirst()));
            case "Expr" -> operation(firstWord(node).replace("(", ""),
                                     node.children("Expr").stream().map(this::expression).toArray(Fields[]::new));
            case "DateOperand" -> operation("days between",
                                            node.children("DateOperand").stream().map(this::onClock).toArray(Fields[]::new));
            case "Name" -> operation("position of",
                                     names.reference(first.text()));
            case "Path" -> onClock(node);
            default -> selection(node, atom(first));
        };
    }

    private static String firstWord(Node node) {
        return node.text()
                   .split("[\\s(]",
                          2) [0];
    }

    /// `day of X in <zone>` and its relatives, or a bare path.
    private Fields onClock(Node node) {
        var path = node.children("Path").getFirst();

        return node.text()
                   .equals(path.text())
               ? path(path)
               : operation(firstWord(node) + " of", path(path)).with("zone",
                                                                     Option.from(node.children("ZoneRef")
                                                                                     .stream()
                                                                                     .map(Node::text)
                                                                                     .findFirst()).map(names::value));
    }

    /// `X where field is over v`.
    private Fields selection(Node node, Fields from) {
        var atoms = node.children("Atom");

        return atoms.size() == 1
               ? from
               : operation("where", from).with("field",
                                               node.name())
                          .with("over",
                                atom(atoms.getLast()));
    }

    private Fields atom(Node node) {
        return Option.from(node.children().stream().findFirst()).fold(() -> names.value(oneSpaced(node.text())),
                                                                      child -> child.kind()
                                                                                    .equals("Expr")
                                                                               ? expression(child)
                                                                               : path(child));
    }

    private Fields path(Node node) {
        var text = node.text();

        if (formulas.contains(text)) {
            return Fields.one("formula", text);
        }

        return WEEKDAYS.contains(text)
               ? Fields.one("weekday", text)
               : names.value(text);
    }
}
