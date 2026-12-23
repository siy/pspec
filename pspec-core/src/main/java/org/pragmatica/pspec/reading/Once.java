package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.reading.Draft.Each;
import org.pragmatica.pspec.reading.Draft.One;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What `at most once per` names must be there before the call is made; otherwise a repeated call cannot be recognized.
/// `keys` has these facts for each call.
record Once(String file, Draft draft, Map<String, List<String>> keys) {
    static Once once(String file, Draft draft, Stream<Node> roots) {
        return new Once(file,
                        draft,
                        roots.flatMap(root -> root.all("Leaf"))
                             .collect(Collectors.toMap(Declared::callName,
                                                       Once::key,
                                                       (_, own) -> own)));
    }

    private static List<String> key(Node leaf) {
        return leaf.children("LeafKey")
                   .stream()
                   .map(Node::pair)
                   .filter(pair -> pair.key()
                                       .equals("at most once per"))
                   .flatMap(pair -> pair.list()
                                        .stream())
                   .map(Node::rootOf)
                   .toList();
    }

    List<Refusal> refusals(Option<Process> process) {
        var given = new HashSet<>(draft.known().given());

        given.addAll(draft.known().named());

        return process.stream()
                      .flatMap(one -> missing(one.order(),
                                              given))
                      .toList();
    }

    private Stream<Refusal> missing(Order order, Set<String> given) {
        return order.steps()
                    .stream()
                    .flatMap(step -> missing(step,
                                             before(step, order, given)));
    }

    private static Set<String> before(Step step, Order order, Set<String> given) {
        return Stream.concat(given.stream(),
                             order.steps()
                                  .stream()
                                  .filter(other -> order.isBefore(other, step))
                                  .flatMap(other -> other.gives()
                                                         .stream()))
                     .collect(Collectors.toSet());
    }

    private Stream<Refusal> missing(Step step, Set<String> known) {
        return switch (step.action()) {
            case Action.Calls calls -> keys.getOrDefault(calls.call().name(),
                                                         List.of()).stream().filter(fact -> !known.contains(fact)).map(fact -> refusal(step,
                                                                                                                                       calls,
                                                                                                                                       fact));
            case Action.ForEach each -> missing(each.steps(),
                                                Stream.concat(known.stream(),
                                                              Stream.of(each.item())).collect(Collectors.toSet()));
            default -> Stream.empty();
        };
    }

    private Refusal refusal(Step step, Action.Calls calls, String fact) {
        return Refusal.refusal(Fault.KEY_NOT_THERE,
                               file,
                               line(step.name()),
                               calls.call()
                                    .name()
                              + " happens at most once per " + fact
                              + ", which is not there yet when step " + step.name()
                              + " starts; let the step need it, or name facts that are there");
    }

    private int line(String step) {
        return draft.steps()
                    .stream()
                    .flatMap(part -> switch (part) {
                                 case One one -> Stream.of(one);
                                 case Each each -> each.steps().stream();
                             })
                    .filter(one -> one.name()
                                      .equals(step))
                    .mapToInt(One::line)
                    .findFirst()
                    .orElse(1);
    }
}
