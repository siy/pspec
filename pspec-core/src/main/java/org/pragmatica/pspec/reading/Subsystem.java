package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// Some processes under one name, what they promise to others, and what they use of others. `parts` are those that its file
/// lists itself. `members` has them and all that lie below, or why one cannot be used, and `offered` finds what another subsystem offers.
record Subsystem(String file,
                 List<Node> parts,
                 Map<String, Result<Member>> members,
                 List<Said> offers,
                 List<Said> uses,
                 Fn1<Result<Set<String>>, String> offered) {
    private static final Pattern DATE = Pattern.compile("\\d{4}-\\d\\d-\\d\\d");

    /// `node` is where it stands, and `fields` what it says.
    record Said(Node node, Fields fields) {
        static Said said(Node node, Fields fields) {
            return new Said(node, fields);
        }

        String name() {
            return text("name").or("");
        }

        Option<String> text(String key) {
            return fields.text(key);
        }

        static List<Said> all(Node root, String kind, List<Fields> content) {
            var nodes = root.all(kind).toList();

            return IntStream.range(0,
                                   nodes.size())
                            .mapToObj(i -> said(nodes.get(i),
                                                content.get(i)))
                            .toList();
        }
    }

    static Subsystem subsystem(String file,
                               Node root,
                               Fields content,
                               Fn1<Result<Member>, String> open,
                               Fn1<Result<Set<String>>, String> offered) {
        var parts = listed(root, false);
        var members = new LinkedHashMap<String, Result<Member>>();

        parts.stream().map(Node::text).distinct().forEach(name -> members.put(name, open.apply(name)));

        return new Subsystem(file,
                             parts,
                             members,
                             Said.all(root, "Offer", Member.fields(content, "offers")),
                             Said.all(root, "UsedFact", Member.fields(content, "uses")),
                             offered);
    }

    /// A process begins with a small letter, and every level above it with a capital one.
    static List<Node> listed(Node root, boolean levels) {
        return root.all("PartItem")
                   .map(item -> item.children("SpecRef")
                                    .getFirst())
                   .filter(part -> Character.isUpperCase(part.text().charAt(0)) == levels)
                   .toList();
    }

    Subsystem with(Map<String, Result<Member>> below) {
        var all = new LinkedHashMap<>(members);

        below.forEach(all::putIfAbsent);

        return new Subsystem(file, parts, all, offers, uses, offered);
    }

    /// The names under `## Offers` of a file, whatever else is wrong with it.
    static Set<String> offeredIn(Node root) {
        return root.all("Offer")
                   .map(Node::name)
                   .collect(Collectors.toSet());
    }

    boolean isWhole() {
        return members.values()
                      .stream()
                      .allMatch(Result::isSuccess);
    }

    List<Member> known() {
        return members.values()
                      .stream()
                      .flatMap(Result::stream)
                      .toList();
    }

    Set<String> gives() {
        return known().stream()
                    .flatMap(member -> member.gives()
                                             .stream())
                    .collect(Collectors.toSet());
    }

    /// What its processes need and none of them gives.
    Set<String> needs() {
        var needed = known().stream()
                          .flatMap(member -> member.uses()
                                                   .stream())
                          .collect(Collectors.toCollection(HashSet::new));

        needed.removeAll(gives());

        return needed;
    }

    boolean saysThatItUses(String fact, String from) {
        return uses.stream()
                   .anyMatch(use -> use.name()
                                       .equals(fact) && use.text("from")
                                                           .filter(from::equals)
                                                           .isPresent());
    }

    /// What a system offers and uses are calls, and not facts.
    List<Refusal> refusals(boolean isApart) {
        Stream<Refusal> facts = isApart
                                ? Stream.empty()
                                : Stream.concat(offers.stream().flatMap(this::offer),
                                                uses.stream().flatMap(this::used));

        return Stream.of(twice(parts, Node::text, Fault.PLACE, " is already a part"),
                         parts().stream().flatMap(this::unusable),
                         twice(offers, Said::name, Said::node, Fault.PROMISE, " is already offered above"),
                         twice(uses, Subsystem::use, Said::node, Fault.PROMISE, " is already listed"),
                         facts)
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    private static String use(Said use) {
        return use.name() + ", from " + use.text("from")
                                           .or("");
    }

    private Stream<Refusal> twice(List<Node> items, Fn1<String, Node> name, Fault fault, String text) {
        return twice(items, name, node -> node, fault, text);
    }

    private <T> Stream<Refusal> twice(List<T> items, Fn1<String, T> name, Fn1<Node, T> node, Fault fault, String text) {
        return repeated(items, name).map(item -> refusal(fault, node.apply(item), name.apply(item) + text));
    }

    static <T> Stream<T> repeated(List<T> items, Fn1<String, T> name) {
        var seen = new HashSet<String>();

        return items.stream()
                    .filter(item -> !seen.add(name.apply(item)))
                    .toList()
                    .stream();
    }

    private Stream<Refusal> unusable(Node part) {
        return members.get(part.text())
                      .fold(why -> Stream.of(refusal(Fault.SPECIFICATION,
                                                     part,
                                                     "this part is " + part.text() + ": " + why.message())),
                            member -> member.draft()
                                      ? Stream.of(refusal(Fault.NOT_FINAL,
                                                          part,
                                                          "this part is " + member.name() + ", which is still a draft"))
                                      : Stream.empty());
    }

    // ---- what it promises
    private Stream<Refusal> offer(Said offer) {
        var ends = offer.text("ends")
                        .filter(day -> !DATE.matcher(day).matches())
                        .map(day -> refusal(Fault.WRONG_VALUE,
                                            offer.node(),
                                            offer.name()
                                           + " ends on a day, written as in `2027-06-30`, and not on `" + day
                                           + "`"));
        var names = offers.stream().map(Said::name).toList();
        var instead = offer.text("instead")
                           .filter(name -> name.equals(offer.name()) || !names.contains(name))
                           .map(name -> refusal(Fault.PROMISE,
                                                offer.node(),
                                                "in place of " + offer.name()
                                               + " there is to be " + name
                                               + ", and that is no other offer of this file"));

        return Stream.of(from(offer),
                         ends.stream(),
                         instead.stream())
                     .flatMap(refusals -> refusals);
    }

    private Stream<Refusal> from(Said offer) {
        return offer.text("from")
                    .fold(() -> Stream.of(refusal(Fault.PROMISE,
                                                  offer.node(),
                                                  "which process gives " + offer.name() + "? Add `- from: <process>`")),
                          name -> Option.option(members.get(name)).fold(() -> Stream.of(refusal(Fault.PROMISE,
                                                                                                offer.node(),
                                                                                                offer.name()
                                                                                               + " is offered from " + name
                                                                                               + ", which is no process here")),
                                                                        member -> member.stream()
                                                                                        .filter(found -> !found.gives()
                                                                                                               .contains(offer.name()))
                                                                                        .map(found -> refusal(Fault.PROMISE,
                                                                                                              offer.node(),
                                                                                                              name
                                                                                                             + " does not give " + offer.name()
                                                                                                             + "; " + gives(found)))));
    }

    private static String gives(Member member) {
        return member.gives()
                     .isEmpty()
               ? "it gives nothing"
               : "it gives " + member.gives()
                                     .stream()
                                     .sorted()
                                     .collect(Collectors.joining(", "));
    }

    // ---- what it relies on
    private Stream<Refusal> used(Said use) {
        var from = use.text("from").or("");
        var there = offered.apply(from)
                           .fold(why -> Stream.of(refusal(Fault.SPECIFICATION,
                                                          use.node(),
                                                          "this comes from " + from + ": " + why.message())),
                                 names -> names.contains(use.name())
                                          ? Stream.<Refusal> empty()
                                          : Stream.of(refusal(Fault.PROMISE,
                                                              use.node(),
                                                              from
                                                             + " does not offer " + use.name() + Likeness.closest(use.name(),
                                                                                                                  names.stream()
                                                                                                                       .sorted()
                                                                                                                       .toList())
                                                                                                         .map(name -> "; did you mean " + name
                                                                                                                     + "?")
                                                                                                         .or(""))));
        var here = Stream.of(use)
                         .filter(_ -> isWhole() && !needs().contains(use.name()))
                         .map(_ -> refusal(Fault.PROMISE,
                                           use.node(),
                                           gives().contains(use.name())
                                           ? "a process here gives " + use.name() + " itself"
                                           : "no process here uses " + use.name()));

        return Stream.concat(there, here);
    }

    private Refusal refusal(Fault fault, Node node, String text) {
        return Refusal.refusal(fault, file, node.line(), text);
    }
}
