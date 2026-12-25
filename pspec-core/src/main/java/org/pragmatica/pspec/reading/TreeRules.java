package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What each declaration must state, whatever the rest of the file says.
record TreeRules(String file, Node root, Draft draft, Declared shared, Vocabulary vocabulary) {
    private static final Set<String> STARTS = Set.of("Name", "Text");

    private static final Set<String> KEYED = Set.of("TriggerKey",
                                                    "InputFact",
                                                    "OnInvalidKey",
                                                    "OutputFact",
                                                    "RuleKey",
                                                    "ContractKey",
                                                    "LeafKey",
                                                    "GuarKey",
                                                    "InvKey",
                                                    "StepKey",
                                                    "UndoKey",
                                                    "EntryKey");

    static TreeRules treeRules(String file, Node root, Draft draft, Declared shared, Vocabulary vocabulary) {
        return new TreeRules(file, root, draft, shared, vocabulary);
    }

    List<Refusal> refusals() {
        return Stream.of(redeclared(),
                         incompleteCalls(),
                         missingModes(),
                         tables(),
                         repeatedKeys(root),
                         transactions(),
                         draft.invariants().stream().flatMap(this::inputRule),
                         unreported())
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    private Stream<Refusal> redeclared() {
        var facts = root.all("FactDecl")
                        .filter(node -> shared.facts()
                                              .contains(Declared.declaredName(node)))
                        .map(node -> redeclared(node,
                                                Declared.declaredName(node)));
        var calls = root.all("Leaf")
                        .filter(node -> shared.calls()
                                              .containsKey(Declared.callName(node)))
                        .map(node -> redeclared(node,
                                                Declared.callName(node)));

        return Stream.concat(facts, calls);
    }

    private Refusal redeclared(Node node, String name) {
        return refusal(Fault.REDECLARED,
                       node.line(),
                       name + " is declared in the guarantees file; use it, do not declare it again");
    }

    private Stream<Refusal> incompleteCalls() {
        return root.all("Leaf")
                   .flatMap(leaf -> Stream.of("effect", "can fail with")
                                          .filter(key -> !states(leaf, key))
                                          .map(key -> refusal(Fault.CALL_INCOMPLETE,
                                                              leaf.line(),
                                                              Declared.callName(leaf)
                                                             + " does not say `" + key
                                                             + "` (`none` is an answer)")));
    }

    /// A transaction has the calls of its own file, and no call is in two.
    private Stream<Refusal> transactions() {
        var declared = root.all("Leaf").map(Declared::callName).collect(Collectors.toSet());
        var undone = root.all("Leaf")
                         .filter(leaf -> states(leaf, "inverse"))
                         .map(Declared::callName)
                         .collect(Collectors.toSet());
        var before = new HashSet<String>();
        var twice = root.all("TransactionOf")
                        .flatMap(of -> of.pair()
                                         .list()
                                         .stream()
                                         .filter(undone::contains)
                                         .map(call -> refusal(Fault.CALL_CONTRADICTS,
                                                              of.line(),
                                                              call
                                                             + " names an `inverse` of its own, and the transaction it belongs to is undone as one; "
                                                             + "take one of the two away")));

        return Stream.concat(twice,
                             root.all("TransactionOf")
                                 .flatMap(of -> of.pair()
                                                  .list()
                                                  .stream()
                                                  .flatMap(call -> inTransaction(of,
                                                                                 call,
                                                                                 declared.contains(call),
                                                                                 before.add(call)))));
    }

    private Stream<Refusal> inTransaction(Node of, String call, boolean isDeclared, boolean isFirst) {
        if (!isDeclared) {
            return Stream.of(refusal(Fault.UNDECLARED,
                                     of.line(),
                                     "the transaction has " + call + ", which no adapter of this file has"));
        }

        return isFirst
               ? Stream.empty()
               : Stream.of(refusal(Fault.TRANSACTION_SPLIT,
                                   of.line(),
                                   call
                                  + " is named in a transaction already; it can happen together with one group of calls only"));
    }

    private static boolean states(Node leaf, String key) {
        return leaf.children("LeafKey")
                   .stream()
                   .anyMatch(node -> node.pair()
                                         .key()
                                         .equals(key));
    }

    /// A row that does not fill the columns would be read as something nobody wrote.
    private Stream<Refusal> tables() {
        return root.all("Table")
                   .flatMap(table -> table(table.children(),
                                           Rules.rows(table)));
    }

    private Stream<Refusal> table(List<Node> lines, List<List<String>> rows) {
        var columns = rows.getFirst();
        var wrong = IntStream.range(1,
                                    rows.size())
                             .filter(i -> rows.get(i)
                                              .size() != columns.size())
                             .mapToObj(i -> refusal(Fault.TABLE_SHAPE,
                                                    lines.get(i).line(),
                                                    "the row has " + rows.get(i)
                                                                         .size()
                                                   + " cells and the table has " + columns.size()
                                                   + " columns"));
        var twice = columns.stream()
                           .filter(name -> Collections.frequency(columns, name) > 1)
                           .distinct()
                           .map(name -> refusal(Fault.TABLE_SHAPE,
                                                lines.getFirst().line(),
                                                "the table has more than one column " + name));

        return Stream.of(shape(lines, rows), wrong, twice).flatMap(refusals -> refusals);
    }

    /// Names, a line of dashes, and at least one row. Without the line the first row would be taken for it.
    private Stream<Refusal> shape(List<Node> lines, List<List<String>> rows) {
        if (Rules.isRule(rows.getFirst())) {
            return Stream.of(refusal(Fault.TABLE_SHAPE,
                                     lines.getFirst().line(),
                                     "the names of the columns are missing above this line"));
        }

        if (!Rules.isRule(rows.get(1))) {
            return Stream.of(refusal(Fault.TABLE_SHAPE,
                                     lines.get(1).line(),
                                     "the line of dashes under the names of the columns is missing; write `|"
                                    + "---|".repeat(rows.getFirst().size())
                                    + "`"));
        }

        return rows.size() == 2
               ? Stream.of(refusal(Fault.TABLE_SHAPE,
                                   lines.getFirst().line(),
                                   "the table has no rows"))
               : Stream.empty();
    }

    /// Only the first of two equal keys would be read. A trigger may have several aspects,
    /// and an input several facts, each once.
    private Stream<Refusal> repeatedKeys(Node node) {
        var seen = new HashSet<String>();
        var refusals = new ArrayList<Refusal>();

        node.children()
            .forEach(child -> {
                         if (STARTS.contains(child.kind())) {
                             seen.clear();
                         }

                         if (KEYED.contains(child.kind()) && !child.pair()
                                                                   .key()
                                                                   .equals("aspect") && !seen.add(child.kind()
                                                                                                       .equals("InputFact")
                                                                                                  ? child.pair()
                                                                                                         .value()
                                                                                                  : child.pair()
                                                                                                         .key())) {
                             refusals.add(refusal(Fault.REPEATED_KEY,
                                                  child.line(),
                                                  "`" + child.pair().key() + "` is already said above"));
                         }
                     });

        return Stream.concat(refusals.stream(),
                             node.children().stream().flatMap(this::repeatedKeys));
    }

    private Stream<Refusal> missingModes() {
        return root.all("Entry")
                   .flatMap(this::missingModes);
    }

    private Stream<Refusal> missingModes(Node entry) {
        var stated = entry.all("UnderFailure")
                          .flatMap(node -> node.text()
                                               .lines())
                          .map(String::strip)
                          .filter(line -> line.startsWith("- "))
                          .map(line -> line.substring(2)
                                           .split(":") [0])
                          .collect(Collectors.toSet());
        var missing = vocabulary.failureModes().stream().filter(mode -> !stated.contains(mode)).toList();

        return missing.isEmpty()
               ? Stream.empty()
               : Stream.of(refusal(Fault.FAILURE_MODE,
                                   entry.line(),
                                   entry.name() + " does not say what happens under: " + String.join(", ", missing)));
    }

    /// Whoever sends a request that is refused hears of it as a failure, and of one problem or of all.
    private Stream<Refusal> unreported() {
        var said = root.all("OnInvalidKey").map(Node::pair).map(Node.Pair::key).toList();
        var missing = Stream.of("fails with: <Failure>", "problems reported: all of them")
                            .filter(item -> !said.contains(item.substring(0,
                                                                          item.indexOf(':'))))
                            .map(item -> "`- " + item + "`")
                            .collect(Collectors.joining(" and "));
        var problems = Stream.concat(root.all("Problem").map(Node::line),
                                     draft.invariants()
                                          .stream()
                                          .filter(invariant -> invariant.problem()
                                                                        .isPresent())
                                          .map(Invariant::line));

        return problems.limit(1)
                       .filter(_ -> !missing.isEmpty())
                       .map(line -> refusal(Fault.INPUT_RULE,
                                            line,
                                            "a request with a problem is refused; how does the caller hear of it? Write " + missing
                                           + " under `## On invalid input`"));
    }

    /// A rule over the request alone is a check of the request, so it names its problem. A rule over anything made
    /// later cannot be a problem of the request.
    private Stream<Refusal> inputRule(Invariant invariant) {
        var facts = invariant.uses().stream().filter(fact -> !draft.known()
                                                                   .named()
                                                                   .contains(fact)).sorted().toList();
        var later = facts.stream().filter(fact -> !draft.known()
                                                        .given()
                                                        .contains(fact)).toList();

        if (!facts.isEmpty() && later.isEmpty() && invariant.isSilent()) {
            return Stream.of(refusal(Fault.INPUT_RULE,
                                     invariant.line(),
                                     invariant.name()
                                    + " checks the request alone; which problem is reported when it does not hold? Add `- else: problem <ProblemName>`"));
        }

        return ! later.isEmpty() && invariant.problem()
                                             .isPresent()
               ? Stream.of(refusal(Fault.INPUT_RULE,
                                   invariant.line(),
                                   invariant.name()
                                  + " uses " + String.join(", ", later)
                                  + ", which the input check does not have; write `- else: fails with <Failure>`"))
               : Stream.empty();
    }

    private Refusal refusal(Fault fault, int line, String text) {
        return Refusal.refusal(fault, file, line, text);
    }
}
