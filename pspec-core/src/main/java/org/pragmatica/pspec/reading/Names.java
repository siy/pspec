package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.function.Predicate;
import java.util.regex.MatchResult;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import java.util.stream.Stream;
import java.util.stream.Collectors;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;


/// What the names in a file stand for, so that a name, a case and a literal can be told apart. `types` has the declared
/// type of each fact and of each field of a record (`InvoiceLine.category`), and `optional` the fields that a record may leave out.
record Names(Set<String> named, Map<String, String> types, Set<String> optional) {
    private static final Pattern NUMBER = Pattern.compile("(-?(?:\\d{1,3}(?: \\d{3})+|\\d+)(?:\\.\\d+)?)(?:(%)| ?([A-Za-z].*))?");

    private static final Pattern DATE = Pattern.compile("\\d{4}-\\d{2}-\\d{2}");
    private static final Pattern INSTANT = Pattern.compile("\\d{4}-\\d{2}-\\d{2}T\\d{2}:\\d{2}:\\d{2}Z");
    private static final Pattern TIME = Pattern.compile("\\d{2}:\\d{2}");
    private static final Pattern STRING = Pattern.compile("\"[^\"]*\"");
    private static final Pattern REFERENCE = Pattern.compile("[A-Z]\\w*(?:\\.\\w+)*");
    private static final Pattern FIELD = Pattern.compile("(optional )?(\\w+) (.+)");
    static final Set<String> YES_NO = Set.of("yes", "no");
    private static final String CHOICE_OF = "choice of ";
    private static final String RECORD_OF = "record of ";
    private static final String VALUE = "value ";

    private static final Map<String, String> UNITS = Map.of("day",
                                                            "days",
                                                            "week",
                                                            "weeks",
                                                            "month",
                                                            "months",
                                                            "year",
                                                            "years",
                                                            "hour",
                                                            "hours",
                                                            "minute",
                                                            "minutes",
                                                            "second",
                                                            "seconds",
                                                            "character",
                                                            "characters");

    static Names names(List<Node> roots) {
        var named = new HashSet<String>();

        roots.stream()
             .flatMap(root -> root.all("NamedValues"))
             .flatMap(section -> section.children("Name")
                                        .stream())
             .map(Node::text)
             .forEach(named::add);

        return new Names(Set.copyOf(named), Map.of(), Set.of()).with(roots.stream()
                                                                          .flatMap(root -> root.all("FactDecl"))
                                                                          .map(Node::pair)
                                                                          .toList());
    }

    /// The same with more facts. A later one takes the place of an earlier one with its name.
    Names with(List<Node.Pair> facts) {
        var all = new HashMap<>(types);
        var left = new HashSet<>(optional);

        facts.forEach(fact -> {
            all.keySet()
               .removeIf(name -> name.startsWith(fact.key() + "."));
            left.removeIf(name -> name.startsWith(fact.key() + "."));
            all.putAll(typesOf(fact));
            fields(fact).filter(field -> field.group(1) != null)
                  .forEach(field -> left.add(fact.key() + "." + field.group(2)));
        });

        return new Names(named, Map.copyOf(all), Set.copyOf(left));
    }

    private static Stream<MatchResult> fields(Node.Pair fact) {
        return fact.value()
                   .startsWith(RECORD_OF)
               ? Stream.of(fact.value().substring(RECORD_OF.length()).split(","))
                       .map(field -> FIELD.matcher(field.strip().replaceAll("\\s+", " ")))
                       .filter(Matcher::matches)
                       .map(Matcher::toMatchResult)
               : Stream.empty();
    }

    /// A part of a path that may be missing. `inItem` when it is a part of an item of a list, so that some items have it and
    /// others do not.
    record MayMiss(String path, boolean inItem) {
        static MayMiss mayMiss(String path, boolean inItem) {
            return new MayMiss(path, inItem);
        }
    }

    /// The parts on the way to the end of `path` that a record may leave out, the outermost first.
    List<MayMiss> mayMiss(String path) {
        var parts = path.split("\\.");
        var result = new ArrayList<MayMiss>();
        var at = parts[0];
        var owner = behind(at);
        boolean inItem = isList(at);

        for (int i = 1; i < parts.length; i++) {
            var field = owner + "." + parts[i];

            at += "." + parts[i];
            if (optional.contains(field)) {
                result.add(MayMiss.mayMiss(at, inItem));
            }

            inItem = inItem || isList(field);
            owner = behind(field);
        }

        return result;
    }

    boolean isOptional(String path) {
        return mayMiss(path).stream()
                      .anyMatch(part -> part.path()
                                            .equals(path));
    }

    /// The fields of a record that is declared under this name, in the order of the alphabet.
    List<String> fieldsOf(String fact) {
        return types.keySet()
                    .stream()
                    .filter(name -> name.startsWith(fact + "."))
                    .sorted()
                    .toList();
    }

    boolean isField(String path) {
        return path.contains(".") && typeAt(path).isPresent();
    }

    private boolean isList(String name) {
        return follow(name, type -> type.startsWith(Kinds.LIST_OF)).isPresent();
    }

    /// The record that a fact or a field holds, or that the items of its list are.
    private String behind(String name) {
        return follow(name, type -> type.startsWith(RECORD_OF)).or(name);
    }

    /// The first name on the way from `name` whose type is meant.
    private Option<String> follow(String name, Predicate<String> isMeant) {
        var seen = new HashSet<String>();
        var at = name;

        while (seen.add(at)) {
            var type = Option.option(types.get(at)).or("");

            if (isMeant.test(type)) {
                return Option.some(at);
            }

            at = Kinds.item(type);
        }

        return Option.none();
    }

    /// What a type comes to, whatever names stand on the way: `text` for the name of a text. A reference, a record, a choice and
    /// a list are known by their own names.
    String meant(String type) {
        var seen = new HashSet<String>();
        var at = type;

        while (REFERENCE.matcher(at).matches() && seen.add(at)) {
            var next = typeAt(at);

            if (next.isEmpty()) {
                return at;
            }

            if (next.filter(Names::hasItsName).isPresent()) {
                return at.contains(".")
                       ? next.unwrap()
                       : at;
            }

            at = next.unwrap();
        }

        return at;
    }

    private static boolean hasItsName(String type) {
        return type.equals(Kinds.REFERENCE) || type.equals("permission") || Stream.of(RECORD_OF,
                                                                                      CHOICE_OF,
                                                                                      Kinds.LIST_OF).anyMatch(type::startsWith);
    }

    private Option<String> typeAt(String path) {
        int dot = path.lastIndexOf('.');

        return Option.option(types.get(dot < 0
                                       ? path
                                       : behindPath(path.substring(0, dot)) + path.substring(dot)));
    }

    private String behindPath(String path) {
        int dot = path.lastIndexOf('.');

        return behind(dot < 0
                      ? path
                      : behindPath(path.substring(0, dot)) + path.substring(dot));
    }

    /// The type of a fact, and of each field when it is a record.
    static Map<String, String> typesOf(Node.Pair fact) {
        var types = new HashMap<String, String>();

        types.put(fact.key(),
                  fact.value().startsWith(VALUE)
                  ? fact.value().substring(VALUE.length())
                  : Declared.declaredType(fact));
        fields(fact).forEach(field -> types.put(fact.key() + "." + field.group(2),
                                                field.group(3)));

        return types;
    }

    /// The cases a fact or field can have; none when it is not a choice, or its type is not declared.
    List<String> cases(String path) {
        return cases(path, Set.of());
    }

    private List<String> cases(String path, Set<String> seen) {
        var type = Option.option(types.get(path)).filter(_ -> !seen.contains(path)).or("");

        if (type.startsWith(CHOICE_OF)) {
            return Arrays.stream(type.substring(CHOICE_OF.length()).split(","))
                         .map(String::strip)
                         .toList();
        }

        return type.isEmpty()
               ? List.of()
               : cases(type,
                       Stream.concat(seen.stream(), Stream.of(path)).collect(Collectors.toSet()));
    }

    /// `UTC` is the one zone that is written without quotes.
    Fields reference(String path) {
        if (path.equals("UTC")) {
            return Fields.one("text", path);
        }

        return Fields.one(named.contains(Node.rootOf(path))
                          ? "named"
                          : "fact",
                          path);
    }

    /// A value as it is written in a table or after a colon. What is not understood is passed on as `unread`.
    Fields value(String text) {
        return literal(text).or(() -> Fields.one("unread", text));
    }

    /// The same for a place that holds a value of `path`, which may be a choice.
    Fields value(String text, String path) {
        return isCase(text, path)
               ? Fields.one("case", text)
               : value(text);
    }

    private boolean isCase(String text, String path) {
        return YES_NO.contains(text) || cases(path).contains(text);
    }

    Option<Fields> literal(String text) {
        if (STRING.matcher(text).matches()) {
            return Option.some(Fields.one("text",
                                          text.substring(1, text.length() - 1)));
        }

        if (INSTANT.matcher(text).matches()) {
            return Option.some(Fields.one("instant", text));
        }

        if (DATE.matcher(text).matches()) {
            return Option.some(Fields.one("date", text));
        }

        if (TIME.matcher(text).matches()) {
            return Option.some(Fields.one("time", text));
        }

        return REFERENCE.matcher(text).matches()
               ? Option.some(reference(text))
               : number(text);
    }

    private static Option<Fields> number(String text) {
        var number = NUMBER.matcher(text);

        return number.matches()
               ? Option.some(Fields.one("number",
                                        number.group(1).replace(" ", ""))
                                   .withText("unit",
                                             Option.option(number.group(2)).orElse(() -> Option.option(number.group(3)).map(unit -> UNITS.getOrDefault(unit,
                                                                                                                                                       unit)))))
               : Option.none();
    }

    Value type(String text) {
        if (REFERENCE.matcher(text).matches()) {
            return Fields.one("fact", text);
        }

        return parameter(text, "date and time", " in ", "zone").orElse(() -> parameter(text,
                                                                                       "amount",
                                                                                       " in ",
                                                                                       "currency"))
                        .orElse(() -> parameter(text, "exchange rate", " to ", "to"))
                        .or(() -> text.startsWith("list of ")
                                  ? Fields.one("type", "list").with("of",
                                                                    type(text.substring("list of ".length())))
                                  : Fields.one("type", text));
    }

    private Option<Fields> parameter(String text, String type, String word, String key) {
        return Option.some(text)
                     .filter(whole -> whole.startsWith(type + word))
                     .map(whole -> Fields.one("type", type).with(key,
                                                                 value(whole.substring(type.length() + word.length()))));
    }
}
