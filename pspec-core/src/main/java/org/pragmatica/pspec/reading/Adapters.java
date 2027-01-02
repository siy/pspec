package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeMap;
import java.util.TreeSet;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.reading.Subsystem.Said;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// Who is behind each adapter that the processes of a level call: a store that the level keeps, a system beside it, or somebody
/// outside. `own` are the calls of its processes, `near` are the parts that belong to the same system, and `systems` those
/// that are systems or have systems in them.
record Adapters(String file,
                Node title,
                boolean isApart,
                Set<String> processes,
                Map<String, Set<String>> own,
                List<Said> keeps,
                Map<String, Adapters> near,
                List<Said> offers,
                List<Said> uses,
                Map<String, Adapters> systems,
                List<Node> items) {
    static final String OUTSIDE = "outside";

    static Set<String> stored(Said kept) {
        return Member.texts(kept.fields(), "adapters")
                     .collect(Collectors.toCollection(TreeSet::new));
    }

    Set<String> kept() {
        return allKeeps().stream()
                       .map(Adapters::stored)
                       .flatMap(Set::stream)
                       .collect(Collectors.toCollection(TreeSet::new));
    }

    /// The stores that are kept here and in the parts that belong to the same system.
    List<Said> allKeeps() {
        return Stream.concat(keeps.stream(),
                             near.values().stream().flatMap(part -> part.allKeeps()
                                                                        .stream()))
                     .toList();
    }

    boolean saysWhoIsBehind() {
        return !allKeeps().isEmpty() || !uses.isEmpty();
    }

    Set<String> allProcesses() {
        return Stream.concat(Stream.of(processes),
                             systems.values().stream().map(Adapters::allProcesses))
                     .flatMap(Set::stream)
                     .collect(Collectors.toSet());
    }

    /// What is called from here, by a process or by a system that says it comes from outside.
    Map<String, Set<String>> called() {
        var called = new TreeMap<String, Set<String>>();

        own.forEach((adapter, calls) -> called.computeIfAbsent(adapter,
                                                               _ -> new TreeSet<>()).addAll(calls));
        systems.values()
               .forEach(system -> system.from(OUTSIDE)
                                        .forEach((adapter, calls) -> called.computeIfAbsent(adapter,
                                                                                            _ -> new TreeSet<>())
                                                                           .addAll(calls)));

        return called;
    }

    /// What is called of `source`, for each adapter.
    Map<String, Set<String>> from(String source) {
        var called = called();

        return uses.stream()
                   .filter(use -> source(use).equals(source))
                   .collect(Collectors.toMap(Said::name,
                                             use -> called.getOrDefault(use.name(),
                                                                        Set.of()),
                                             (first, _) -> first,
                                             TreeMap::new));
    }

    private static String source(Said use) {
        return use.text("from")
                  .or("");
    }

    Option<Said> offer(String adapter) {
        return Option.from(offers.stream().filter(offer -> offer.name()
                                                                .equals(adapter))
                                 .findFirst());
    }

    static List<String> answers(Said offer, String key) {
        return Member.fields(offer.fields(),
                             "answers").stream()
                     .flatMap(answer -> answer.text(key)
                                              .stream())
                     .toList();
    }

    static Set<String> offered(Said offer) {
        return Stream.concat(Member.texts(offer.fields(), "calls"),
                             answers(offer, "call").stream())
                     .collect(Collectors.toCollection(TreeSet::new));
    }

    // ---- what is wrong
    List<Refusal> refusals(boolean isWhole) {
        var onLines = Stream.concat(keeps.stream().flatMap(this::noAdapter),
                                    isApart
                                    ? offers.stream().flatMap(this::offersNoCalls)
                                    : Stream.empty());

        return Stream.concat(onLines,
                             isApart && isWhole
                             ? between()
                             : Stream.empty())
                     .toList();
    }

    private Stream<Refusal> noAdapter(Said kept) {
        return stored(kept).stream()
                     .filter(name -> !name.matches("[A-Z]\\w*"))
                     .map(name -> refusal(Fault.KEEPS,
                                          kept.node(),
                                          "`" + name + "` is no name of an adapter; what is kept stands as `- <what>: <Adapter>`, and who works with it as `, read by <whom>` at the end"));
    }

    private Stream<Refusal> offersNoCalls(Said offer) {
        if (offer.text("from").isPresent() || offered(offer).isEmpty()) {
            return Stream.of(refusal(Fault.PROMISE,
                                     offer.node(),
                                     "a system offers calls; for each call of " + offer.name() + " say which process answers it, as in `- refund: refund-booking`"));
        }

        return items.isEmpty() || offer.fields()
                                       .items("calls")
                                       .isEmpty()
               ? Stream.empty()
               : Stream.of(refusal(Fault.PROMISE,
                                   offer.node(),
                                   "`calls` is for a system that is known from outside only; say which process answers each call of " + offer.name()));
    }

    /// Nobody has to say who is behind an adapter. Once a level says it for one, it does for all.
    private Stream<Refusal> between() {
        return Stream.of(offers.stream().flatMap(this::answeredByNobody),
                         systems.keySet().stream().flatMap(this::neighbours),
                         twice(),
                         uses.stream().flatMap(this::notCalled),
                         unusedStores(),
                         saysWhoIsBehind()
                         ? nobodyBehind()
                         : Stream.<Refusal> empty())
                     .flatMap(refusals -> refusals);
    }

    private Stream<Refusal> answeredByNobody(Said offer) {
        var here = allProcesses();

        return answers(offer, "process").stream()
                      .distinct()
                      .filter(process -> !here.contains(process))
                      .map(process -> refusal(Fault.PROMISE,
                                              offer.node(),
                                              offer.name() + " is answered by " + process + ", which is no process here"));
    }

    private Node item(String part) {
        return items.stream()
                    .filter(item -> item.text()
                                        .equals(part))
                    .findFirst()
                    .orElse(title);
    }

    private Stream<Refusal> neighbours(String part) {
        return systems.get(part)
                      .uses()
                      .stream()
                      .flatMap(use -> source(use).equals(OUTSIDE)
                                      ? passedOn(part, use)
                                      : neighbour(part, use))
                      .map(text -> refusal(Fault.PROMISE, item(part), text));
    }

    private Stream<String> passedOn(String part, Said use) {
        return uses.stream()
                   .anyMatch(own -> own.name()
                                       .equals(use.name())) || kept().contains(use.name())
               ? Stream.empty()
               : Stream.of(part + " uses " + use.name()
                          + " from outside, and this file does not say where that is; add `- " + use.name()
                          + ", from outside` under `## Uses`");
    }

    private Stream<String> neighbour(String part, Said use) {
        var source = source(use);

        if (source.equals(part) || !systems.containsKey(source)) {
            return Stream.of(part + " uses " + use.name() + " from " + source + ", which is no system beside it");
        }

        return systems.get(source)
                      .offer(use.name())
                      .fold(() -> Stream.of(source + " does not offer " + use.name() + ", which " + part + " uses"),
                            offer -> systems.get(part)
                                            .from(source)
                                            .get(use.name())
                                            .stream()
                                            .filter(call -> !offered(offer).contains(call))
                                            .map(call -> part + " calls " + use.name() + "." + call + ", and " + source
                                                        + " does not offer it"));
    }

    private Stream<Refusal> twice() {
        var seen = new HashSet<String>();
        var here = keeps.stream()
                        .flatMap(kept -> stored(kept).stream()
                                               .filter(name -> !seen.add(name))
                                               .map(name -> refusal(Fault.KEEPS, kept.node(), name + ALREADY)))
                        .toList();
        var below = near.entrySet()
                             .stream()
                             .flatMap(part -> part.getValue()
                                                  .kept()
                                                  .stream()
                                                  .filter(name -> !seen.add(name))
                                                  .map(name -> refusal(Fault.KEEPS, item(part.getKey()), name + ALREADY)))
                             .toList();

        return Stream.concat(here.stream(), below.stream());
    }

    private static final String ALREADY = " is kept in two places; say once who keeps it";

    private Stream<Refusal> notCalled(Said use) {
        return kept().contains(use.name())
               ? Stream.of(refusal(Fault.KEEPS, use.node(), use.name() + " is kept here, and does not come from " + source(use)))
               : called().containsKey(use.name())
                 ? Stream.empty()
                 : Stream.of(refusal(Fault.PROMISE, use.node(), "nothing here calls " + use.name()));
    }

    private Stream<Refusal> unusedStores() {
        var called = called().keySet();

        return Stream.concat(keeps.stream().flatMap(kept -> stored(kept).stream()
                                                                  .filter(name -> !called.contains(name))
                                                                  .map(name -> refusal(Fault.KEEPS,
                                                                                       kept.node(),
                                                                                       "nothing here calls " + name))),
                             near.entrySet().stream()
                                      .flatMap(part -> part.getValue()
                                                           .kept()
                                                           .stream()
                                                           .filter(name -> !called.contains(name))
                                                           .map(name -> refusal(Fault.KEEPS,
                                                                                item(part.getKey()),
                                                                                part.getKey() + " keeps " + name + ", and nothing calls it"))));
    }

    private Stream<Refusal> nobodyBehind() {
        var known = Stream.concat(kept().stream(),
                                  uses.stream().map(Said::name)).collect(Collectors.toSet());

        return called().entrySet()
                     .stream()
                     .filter(call -> !known.contains(call.getKey()))
                     .map(call -> refusal(Fault.KEEPS,
                                          title,
                                          "who is behind " + call.getKey() + "? Something here calls "
                                         + call.getValue().stream().map(name -> call.getKey() + "." + name).collect(Collectors.joining(", "))
                                         + "; say who keeps it under `## Keeps`, or where it comes from under `## Uses`"));
    }

    private Refusal refusal(Fault fault, Node node, String text) {
        return Refusal.refusal(fault, file, node.line(), text);
    }
}
