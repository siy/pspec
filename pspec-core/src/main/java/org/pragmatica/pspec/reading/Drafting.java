package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Request;
import org.pragmatica.pspec.reading.Draft.Each;
import org.pragmatica.pspec.reading.Draft.Known;
import org.pragmatica.pspec.reading.Draft.Listed;
import org.pragmatica.pspec.reading.Draft.Named;
import org.pragmatica.pspec.reading.Draft.One;
import org.pragmatica.pspec.reading.Draft.Part;


/// Reads the sections of a draft from the parse tree.
final class Drafting {
    private static final Pattern OPTIONAL = Pattern.compile("^[^,]*,\\s*optional\\b");
    private static final String BECOMES = " becomes ";
    private static final String LIST_OF = "list of ";

    private Drafting() {}

    static Request request(Node root) {
        return Request.request(root.first("Input").map(Drafting::fields).or(List.of()),
                               root.all("NestedInput")
                                   .map(node -> Request.Items.items(node.name(),
                                                                    fields(node)))
                                   .toList(),
                               Option.from(values(root, "OnInvalidKey", "fails with").findFirst()));
    }

    static Known known(Node root) {
        var given = new HashSet<String>();

        root.all("FieldDecl").map(Drafting::becomes).forEach(given::add);
        values(root, "InputFact", "fact").forEach(given::add);
        root.all("TriggerKey")
            .map(Node::pair)
            .filter(pair -> pair.key()
                                .equals("gives"))
            .flatMap(pair -> pair.list()
                                 .stream())
            .forEach(given::add);
        values(root, "TriggerKey", "aspect").map(value -> value.substring(value.lastIndexOf(' ') + 1))
              .forEach(given::add);
        var asked = Set.copyOf(given);

        root.all("FactDecl")
            .map(Node::pair)
            .filter(pair -> pair.value()
                                .startsWith(LIST_OF) && given.contains(pair.key()))
            .toList()
            .forEach(pair -> given.add(pair.value().substring(LIST_OF.length())));

        return Known.known(asked,
                           Set.copyOf(given),
                           root.all("NamedValues")
                               .flatMap(node -> node.children("Name")
                                                    .stream())
                               .map(Node::text)
                               .collect(Collectors.toSet()),
                           root.all("FieldDecl")
                               .filter(Drafting::isOptional)
                               .filter(field -> !isPart(field))
                               .map(Drafting::becomes)
                               .collect(Collectors.toSet()));
    }

    static Draft.Result result(Node root) {
        var uses = root.all("Output").flatMap(Drafting::shown).toList();

        return Draft.Result.result(Option.from(values(root, "OutputFact", "fact").findFirst()),
                                   uses,
                                   root.first("OutputFact").map(Node::line).or(1));
    }

    private static Stream<Named> shown(Node output) {
        var fields = output.children("FieldName");
        var paths = output.children("Path");

        return IntStream.range(0,
                               paths.size())
                        .mapToObj(i -> Named.named(fields.get(i).named(),
                                                   paths.get(i).text(),
                                                   mayMiss(output,
                                                           paths.get(i)),
                                                   paths.get(i).line()));
    }

    static boolean mayMiss(Node output, Node path) {
        var all = output.children();
        int next = all.indexOf(path) + 1;

        return next < all.size() && all.get(next)
                                       .kind()
                                       .equals("MayMiss");
    }

    static Listed failures(Node root) {
        var section = root.first("Failures");

        return Listed.listed(section.map(node -> node.children("Name")
                                                     .stream()
                                                     .map(Node::text)
                                                     .toList()).or(List.of()),
                             section.map(Node::line).or(1));
    }

    /// How the whole is undone, when another specification runs it.
    static Inverse inverse(Node root) {
        return Option.from(values(root, "UndoKey", "inverse").findFirst())
                     .map(text -> Declared.statedInverse("", text))
                     .or(Inverse.Absent.UNSTATED);
    }

    static List<Part> steps(Node root) {
        return root.all("Steps")
                   .flatMap(section -> section.children()
                                              .stream())
                   .flatMap(Drafting::part)
                   .toList();
    }

    private static Stream<Part> part(Node node) {
        return switch (node.kind()) {
            case "Step" -> Invariants.grouped(node.children()).stream().map(Drafting::one);
            case "Repetition" -> Stream.of(each(node));
            default -> Stream.empty();
        };
    }

    /// `For each <Item> of <List>, collected as <Name>`, where the last may be left out, then the names and keys of its steps.
    private static Each each(Node node) {
        var names = node.children("Name").stream().map(Node::text).toList();
        var steps = Invariants.grouped(node.children()).stream().skip(2).map(Drafting::one).toList();

        return Each.each(nameOf(node), names.get(0), names.get(1), collectedAs(node), steps, node.line());
    }

    /// Several can go over one list; then each is also called after what it collects.
    static String nameOf(Node repetition) {
        var names = repetition.children("Name").stream().map(Node::text).toList();
        long same = repetition.parent()
                              .children("Repetition")
                              .stream()
                              .filter(other -> other.children("Name")
                                                    .getFirst()
                                                    .text()
                                                    .equals(names.getFirst()))
                              .count();

        return "for each " + names.getFirst() + (same > 1
                                                 ? collectedAs(repetition).map(list -> " collected as " + list)
                                                              .or(" doing " + names.get(2))
                                                 : "");
    }

    static Option<String> collectedAs(Node repetition) {
        return Option.from(repetition.children("CollectedAs").stream().findFirst()).map(Node::name);
    }

    private static One one(List<Node> nodes) {
        var name = nodes.getFirst();
        var keys = nodes.stream().filter(node -> node.kind()
                                                     .equals("StepKey")).toList();
        var when = key(keys, "runs when").filter(node -> !node.pair()
                                                              .value()
                                                              .equals("always"));
        var fallback = when.filter(node -> node.pair()
                                               .value()
                                               .equals("as fallback")).isPresent();

        return One.one(name.text(),
                       key(keys, "does").map(node -> node.pair()
                                                         .value()).or(""),
                       fallback
                       ? Option.none()
                       : when.map(node -> Condition.condition(node.pair().value(),
                                                              node.facts())),
                       fallback,
                       key(keys, "needs").map(node -> node.pair()
                                                          .list()).or(List.of()),
                       key(keys, "if it fails").map(node -> node.pair()
                                                                .value())
                          .flatMap(Fallback::fallback)
                          .map(Fallback::step),
                       key(keys, "if it fails").map(node -> node.pair()
                                                                .value())
                          .flatMap(Fallback::fallback)
                          .map(Fallback::onlyFor)
                          .or(List.of()),
                       name.line());
    }

    private static Option<Node> key(List<Node> keys, String name) {
        return Option.from(keys.stream().filter(node -> node.pair()
                                                            .key()
                                                            .equals(name)).findFirst());
    }

    private static List<String> fields(Node node) {
        return node.children("FieldDecl")
                   .stream()
                   .map(Declared::declaredName)
                   .toList();
    }

    static boolean isOptional(Node field) {
        return OPTIONAL.matcher(field.text()).find();
    }

    /// Whether the field becomes a part of a record: then the record is there without it.
    private static boolean isPart(Node field) {
        var text = field.text();

        return text.substring(text.lastIndexOf(BECOMES))
                   .contains(".");
    }

    private static String becomes(Node field) {
        var text = field.text();

        return Node.rootOf(text.substring(text.lastIndexOf(BECOMES) + BECOMES.length()));
    }

    private static Stream<String> values(Node root, String kind, String key) {
        return root.all(kind)
                   .map(Node::pair)
                   .filter(pair -> pair.key()
                                       .equals(key))
                   .map(Node.Pair::value);
    }
}
