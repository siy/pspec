package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// Every expression can be worked out with the types of what it uses: a formula gives what its fact or field is, and a test
/// gives yes or no. What a name on the way stands for may be unknown; then nothing is said.
record Calculations(String file, Node root, Kinds kinds) {
    static Calculations calculations(String file, Node root, Kinds kinds) {
        return new Calculations(file, root, kinds);
    }

    List<Refusal> refusals() {
        return Stream.of(fields(),
                         tests(),
                         formulas())
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    /// A field that the fact does not have, wherever it is used.
    private Stream<Refusal> fields() {
        return root.all("Path")
                   .filter(path -> kinds.isMissing(path.text()))
                   .map(path -> Refusal.refusal(Fault.UNDECLARED,
                                                file,
                                                path.line(),
                                                path.text() + " is a field that its fact does not have"));
    }

    // ---- tests
    private Stream<Refusal> tests() {
        var expressions = Expressions.expressions(kinds.names());

        return root.all("Test")
                   .flatMap(node -> test(node.line(),
                                         expressions.test(node)));
    }

    private Stream<Refusal> test(int line, Fields test) {
        var typed = Calculation.calculation(kinds, Map.of()).typed(test);
        var answer = typed.type()
                          .filter(type -> !type.equals("yes or no"))
                          .map(type -> "this is " + type + ", and a condition is yes or no");

        return Stream.of(typed.faults().stream(),
                         answer.stream(),
                         cases(test))
                     .flatMap(faults -> faults)
                     .map(fault -> wrong(line, test, fault));
    }

    private Stream<String> cases(Fields test) {
        return test.items("args")
                   .stream()
                   .filter(Fields.class::isInstance)
                   .map(Fields.class::cast)
                   .flatMap(fact -> fact.text("fact")
                                        .stream())
                   .limit(1)
                   .flatMap(fact -> kinds.of(fact)
                                         .stream()
                                         .flatMap(type -> Calculation.unknownCases(test, type)
                                                                     .stream()
                                                                     .map(name -> "`" + name
                                                                                 + "` is none of the cases of " + fact)));
    }

    // ---- formulas
    private Stream<Refusal> formulas() {
        return root.all("Rule")
                   .flatMap(rule -> Stream.concat(Stream.of(rule),
                                                  rule.children("Version").stream())
                                          .flatMap(holder -> formulas(holder,
                                                                      Typing.given(rule))));
    }

    /// A formula may use the ones before and after it. Its type is that of the fact or field it gives, or, when it only
    /// helps another formula, what it works out to.
    private Stream<Refusal> formulas(Node holder, String given) {
        var all = holder.children("Formula");
        var expressions = Expressions.expressions(kinds.names()).among(all.stream().map(Node::name));
        var types = new HashMap<String, Option<String>>();

        all.forEach(formula -> types.put(formula.name(), wanted(formula.name(), given)));
        all.forEach(_ -> all.stream()
                            .filter(formula -> types.get(formula.name())
                                                    .isEmpty())
                            .forEach(formula -> types.put(formula.name(),
                                                          read(formula, expressions, types).type())));

        return all.stream()
                  .flatMap(formula -> formula(formula,
                                              read(formula, expressions, types),
                                              wanted(formula.name(),
                                                     given)));
    }

    private Calculation.Typed read(Node formula, Expressions expressions, Map<String, Option<String>> types) {
        return formula.first("Code")
                      .map(code -> Calculation.calculation(kinds, types).typed(expressions.code(code)))
                      .or(() -> Calculation.Typed.typed(Option.none(),
                                                        List.of()));
    }

    private Option<String> wanted(String name, String given) {
        return kinds.of(name.equals(given)
                        ? name
                        : given + "." + name);
    }

    private Stream<Refusal> formula(Node formula, Calculation.Typed typed, Option<String> wanted) {
        boolean toOne = formula.first("Rounding").filter(rounding -> rounding.text()
                                                                             .endsWith(" to 1")).isPresent();
        var other = typed.type()
                         .flatMap(type -> wanted.filter(want -> !Calculation.gives(type, want, toOne))
                                                .map(want -> "this is " + type
                                                            + ", and " + formula.name()
                                                            + " is " + want));

        return Stream.concat(typed.faults().stream(),
                             other.stream())
                     .map(fault -> Refusal.refusal(Fault.WRONG_OPERATION,
                                                   file,
                                                   formula.line(),
                                                   formula.name() + ": " + fault));
    }

    private Refusal wrong(int line, Fields test, String fault) {
        return Refusal.refusal(Fault.WRONG_OPERATION,
                               file,
                               line,
                               "`" + test.text("source").or("") + "`: " + fault);
    }
}
