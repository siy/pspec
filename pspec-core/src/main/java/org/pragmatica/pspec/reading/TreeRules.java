package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What each declaration must state, whatever the rest of the file says.
record TreeRules(String file, Node root, Draft draft, Declared shared, Vocabulary vocabulary) {
    static TreeRules treeRules(String file, Node root, Draft draft, Declared shared, Vocabulary vocabulary) {
        return new TreeRules(file, root, draft, shared, vocabulary);
    }

    List<Refusal> refusals() {
        return Stream.of(redeclared(),
                         incompleteCalls(),
                         missingModes(),
                         draft.invariants().stream().flatMap(this::inputRule))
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

    private static boolean states(Node leaf, String key) {
        return leaf.children("LeafKey")
                   .stream()
                   .anyMatch(node -> node.pair()
                                         .key()
                                         .equals(key));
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
