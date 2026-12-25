package org.pragmatica.pspec.reading;

import java.util.Arrays;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Pattern;
import java.util.stream.Stream;
import java.util.stream.Collectors;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;


/// What the names in a file stand for, so that a name, a case and a literal can be told apart. `types` has the declared
/// type of each fact and of each field of a record (`InvoiceLine.category`).
record Names(Set<String> named, Map<String, String> types) {
    private static final Pattern NUMBER = Pattern.compile("(-?(?:\\d{1,3}(?: \\d{3})+|\\d+)(?:\\.\\d+)?)(?:(%)| ?([A-Za-z].*))?");

    private static final Pattern DATE = Pattern.compile("\\d{4}-\\d{2}-\\d{2}");
    private static final Pattern INSTANT = Pattern.compile("\\d{4}-\\d{2}-\\d{2}T\\d{2}:\\d{2}:\\d{2}Z");
    private static final Pattern TIME = Pattern.compile("\\d{2}:\\d{2}");
    private static final Pattern STRING = Pattern.compile("\"[^\"]*\"");
    private static final Pattern REFERENCE = Pattern.compile("[A-Z]\\w*(?:\\.\\w+)*");
    private static final Pattern FIELD = Pattern.compile("(\\w+) (.+)");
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
        var types = new HashMap<String, String>();

        roots.stream()
             .flatMap(root -> root.all("NamedValues"))
             .flatMap(section -> section.children("Name")
                                        .stream())
             .map(Node::text)
             .forEach(named::add);
        roots.stream().flatMap(root -> root.all("FactDecl")).map(Node::pair).map(Names::typesOf).forEach(types::putAll);

        return new Names(Set.copyOf(named), Map.copyOf(types));
    }

    /// The type of a fact, and of each field when it is a record.
    static Map<String, String> typesOf(Node.Pair fact) {
        var types = new HashMap<String, String>();

        types.put(fact.key(),
                  fact.value().startsWith(VALUE)
                  ? fact.value().substring(VALUE.length())
                  : Declared.declaredType(fact));
        if (fact.value().startsWith(RECORD_OF)) {
            Stream.of(fact.value().substring(RECORD_OF.length()).split(","))
                  .map(field -> FIELD.matcher(field.strip()))
                  .filter(field -> field.matches())
                  .forEach(field -> types.put(fact.key() + "." + field.group(1),
                                              field.group(2)));
        }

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
