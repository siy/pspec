package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Set;
import java.util.regex.Pattern;
import java.util.stream.Stream;

import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// Every name that is used as a fact is declared, here or as the output of a specification that a step runs. Without this a misspelt name is a second fact that nobody notices.
record FactRules(String file, Node root, Draft draft, Declared shared, Others others) {
    /// The fact that the reconciliation call takes.
    private static final String BUILT_IN = Reconciled.UNFINISHED;
    private static final Pattern NAME = Pattern.compile("[A-Z]\\w*(?:\\.\\w+)*");

    /// Their values name calls, not facts.
    private static final Set<String> OF_CALLS = Set.of("operations",
                                                       "reconciliation",
                                                       "after",
                                                       "calling",
                                                       "of",
                                                       "inverse",
                                                       "does");

    private static final Set<String> OF_NAMES = Set.of("gives", "needs", "replaces", "restores", "with the same");

    private static final List<String> KEYED = List.of("TriggerKey",
                                                      "InputFact",
                                                      "LeafKey",
                                                      "RuleKey",
                                                      "GuarKey",
                                                      "StepKey");

    private record Use(String name, int line) {
        static Use use(String name, int line) {
            return new Use(name, line);
        }
    }

    static FactRules factRules(String file, Node root, Draft draft, Declared shared, Others others) {
        return new FactRules(file, root, draft, shared, others);
    }

    /// A name is reported where it is used first.
    List<Refusal> refusals() {
        var declared = declared();
        var first = new LinkedHashMap<String, Integer>();

        uses().filter(use -> Node.isFact(use.name()) && !declared.contains(use.name()))
            .sorted((left, right) -> Integer.compare(left.line(),
                                                     right.line()))
            .forEach(use -> first.putIfAbsent(use.name(),
                                              use.line()));

        return first.entrySet()
                    .stream()
                    .map(use -> undeclared(use.getKey(),
                                           use.getValue(),
                                           declared))
                    .toList();
    }

    private Refusal undeclared(String name, int line, Set<String> declared) {
        return Refusal.refusal(Fault.UNDECLARED,
                               file,
                               line,
                               name
                              + " is used here and declared nowhere; " + Likeness.closest(name,
                                                                                          declared.stream()
                                                                                                  .sorted()
                                                                                                  .toList())
                                                                                 .fold(this::advice,
                                                                                       known -> "did you mean " + known
                                                                                               + "?"));
    }

    private String advice() {
        return others.unreadable()
                     .isEmpty()
               ? "say what it is under `## Facts`"
               : "it may be the output of a specification that cannot be read: " + String.join(", ", others.unreadable());
    }

    private Set<String> declared() {
        var names = new HashSet<>(shared.facts());

        names.add(BUILT_IN);
        names.addAll(draft.declared().facts());
        names.addAll(draft.known().named());
        others.outputs().values().forEach(output -> output.onPresent(names::add));

        return names;
    }

    private Stream<Use> uses() {
        return Stream.of(paths(), names(), columns(), cells(), lists()).flatMap(uses -> uses);
    }

    private Stream<Use> paths() {
        return root.all("Path")
                   .filter(path -> !path.parent()
                                        .kind()
                                        .equals("SpecRef") && !isOfCalls(path))
                   .map(path -> Use.use(Node.rootOf(path.text()),
                                        path.line()));
    }

    private static boolean isOfCalls(Node path) {
        var holder = path.parent().kind().equals("PathList")
                     ? path.parent().parent()
                     : path.parent();

        return holder.firstLine()
                     .startsWith("- ") && OF_CALLS.contains(holder.pair().key());
    }

    /// `needs` may also name a rule or an invariant that must have been checked.
    private Stream<Use> names() {
        var checks = new ArrayList<>(draft.rules().keySet());

        draft.invariants().stream().map(Invariant::name).forEach(checks::add);

        return KEYED.stream()
                    .flatMap(root::all)
                    .filter(node -> OF_NAMES.contains(node.pair().key()) || node.kind()
                                                                                .equals("InputFact"))
                    .flatMap(node -> node.pair()
                                         .list()
                                         .stream()
                                         .filter(name -> !checks.contains(name))
                                         .map(name -> Use.use(name,
                                                              node.line())));
    }

    /// The first row holds the names of the columns.
    private Stream<Use> columns() {
        return root.all("Table")
                   .flatMap(table -> Rules.rows(table)
                                          .stream()
                                          .limit(1)
                                          .flatMap(List::stream)
                                          .map(column -> Use.use(Node.rootOf(column),
                                                                 table.line())));
    }

    private Stream<Use> cells() {
        return root.all("Table")
                   .flatMap(table -> table.children()
                                          .stream()
                                          .skip(1))
                   .flatMap(row -> Rules.cells(row.text())
                                        .stream()
                                        .map(cell -> cell.replaceFirst("^(not|over|at least) ",
                                                                       ""))
                                        .filter(NAME.asMatchPredicate())
                                        .map(cell -> Use.use(Node.rootOf(cell),
                                                             row.line())));
    }

    /// `list of <Name>`
    private Stream<Use> lists() {
        return root.all("FactType")
                   .filter(type -> type.text()
                                       .startsWith("list of "))
                   .map(type -> Use.use(type.name(),
                                        type.line()));
    }
}
