package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// Every type is one of the language, and every value in a table, in a named value or in an input check is one of the type
/// that its place has.
record Typing(String file, Node root, Kinds kinds) {
    private static final String NUMBER = "#";
    private static final String CONFIGURED = ", configured";
    private static final Pattern NAMED = Pattern.compile("(.+), (?:smallest amount )?([^,]+)");
    private static final Pattern TYPED = Pattern.compile("(?:date and time|exchange rate|amount|list)\\b.*|[a-z ]+");
    private static final Set<String> SHORT = Set.of("choice", "list");
    private static final String VALUE = "value ";

    static Typing typing(String file, Node root, Option<Node> shared) {
        var roots = Stream.concat(shared.stream(), Stream.of(root)).toList();
        var named = roots.stream()
                         .flatMap(node -> node.all("NamedValues"))
                         .flatMap(section -> Invariants.grouped(section.children()).stream())
                         .collect(Collectors.toMap(group -> group.getFirst()
                                                                 .text(),
                                                   group -> group.get(1)
                                                                 .text(),
                                                   (_, own) -> own));

        return new Typing(file,
                          root,
                          Kinds.kinds(Names.names(roots), named));
    }

    List<Refusal> refusals() {
        return Stream.of(types(),
                         namedValues(),
                         bounds(),
                         tables("Rule"),
                         tables("Leaf"))
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    // ---- types
    private Stream<Refusal> types() {
        var values = root.all("FactType")
                         .filter(type -> type.text()
                                             .startsWith(VALUE))
                         .flatMap(type -> type(type,
                                               type.text().substring(VALUE.length())));
        var fields = root.all("FieldSpec")
                         .flatMap(field -> type(field,
                                                field.text().substring(field.name().length()).strip()));
        var inputs = root.all("FieldDecl").flatMap(this::input);

        return Stream.of(values, fields, inputs).flatMap(refusals -> refusals);
    }

    /// `choice` and `list` are enough here: the fact says of what. Text from outside may become anything that is
    /// written, so only a type that contradicts the fact is wrong.
    private Stream<Refusal> input(Node field) {
        return field.first("FieldType")
                    .stream()
                    .flatMap(type -> field.first("Path")
                                          .stream()
                                          .flatMap(fact -> input(type,
                                                                 fact.text())));
    }

    private Stream<Refusal> input(Node type, String fact) {
        return SHORT.contains(type.text()) || Kinds.isType(type.text())
               ? kinds.of(fact)
                      .filter(declared -> !kinds.mayBecome(type.text(),
                                                           declared))
                      .stream()
                      .map(declared -> wrong(type.line(),
                                             type.text(),
                                             "cannot become " + fact + ", which is " + declared))
               : type(type, type.text());
    }

    /// Without its zone a point in time has a refusal of its own.
    private Stream<Refusal> type(Node node, String type) {
        return Kinds.isType(type) || type.equals("date and time")
               ? Stream.empty()
               : Stream.of(Refusal.refusal(Fault.UNKNOWN_TYPE,
                                           file,
                                           node.line(),
                                           "`" + type + "` is no type; the types are " + Kinds.ALL));
    }

    // ---- values after a colon
    private Stream<Refusal> namedValues() {
        return root.all("NamedValues")
                   .flatMap(section -> Invariants.grouped(section.children()).stream())
                   .flatMap(this::namedValue);
    }

    private Stream<Refusal> namedValue(List<Node> group) {
        return group.stream()
                    .limit(1)
                    .flatMap(name -> group.stream()
                                          .skip(1)
                                          .limit(1)
                                          .flatMap(text -> namedValue(name,
                                                                      text.text())));
    }

    /// A configured value that is given all the same has a refusal of its own.
    private Stream<Refusal> namedValue(Node name, String text) {
        if (kinds.names().literal(text).isPresent()) {
            return Stream.empty();
        }

        if (text.endsWith(CONFIGURED)) {
            return type(name,
                        text.substring(0,
                                       text.length() - CONFIGURED.length()));
        }

        if (text.contains(CONFIGURED)) {
            return Stream.empty();
        }

        var parts = NAMED.matcher(text);

        if (!parts.matches() || !TYPED.matcher(parts.group(1)).matches()) {
            return Stream.of(wrong(name.line(), text, "is no value; text is written in quotes"));
        }

        var type = parts.group(1).equals("currency")
                   ? "decimal number"
                   : parts.group(1);

        return Stream.concat(type(name, parts.group(1)),
                             Kinds.isType(type)
                             ? fault(name.line(), parts.group(2), type)
                             : Stream.empty());
    }

    /// `at least 1`: the bound must be a value; `at least one` is said of a list.
    private Stream<Refusal> bounds() {
        return root.all("Constraint")
                   .flatMap(part -> Stream.of(part.text().split(" and "))
                                          .map(String::strip)
                                          .map(Contents.BOUND::matcher)
                                          .filter(bound -> bound.matches()
                                                           && !bound.group(2)
                                                                    .equals("one")
                                                           && kinds.names()
                                                                   .literal(bound.group(2))
                                                                   .isEmpty())
                                          .map(bound -> wrong(part.line(),
                                                              bound.group(2),
                                                              "is no value")));
    }

    // ---- tables
    private Stream<Refusal> tables(String kind) {
        return root.all(kind)
                   .flatMap(node -> node.all("Table")
                                        .flatMap(table -> table(table,
                                                                given(node))));
    }

    /// The fact that a rule or a call gives; its fields are the columns that start with a small letter.
    static String given(Node node) {
        return key(node, "gives").or("");
    }

    static Option<String> key(Node node, String name) {
        return Option.from(Stream.of("RuleKey", "LeafKey")
                                 .flatMap(kind -> node.children(kind)
                                                      .stream())
                                 .map(Node::pair)
                                 .filter(pair -> pair.key()
                                                     .equals(name))
                                 .map(Node.Pair::value)
                                 .findFirst());
    }

    private Stream<Refusal> table(Node table, String given) {
        var rows = Rules.rows(table);
        var columns = rows.getFirst().stream().map(name -> Column.column(name, given, kinds)).toList();
        var unknown = columns.stream()
                             .filter(column -> kinds.isMissing(column.path()))
                             .map(column -> Refusal.refusal(Fault.UNDECLARED,
                                                            file,
                                                            table.line(),
                                                            Node.rootOf(column.path())
                                                           + " has no field for the column " + column.name()));
        var cells = IntStream.range(1,
                                    rows.size())
                             .filter(i -> !Rules.isRule(rows.get(i)))
                             .boxed()
                             .flatMap(i -> row(table.children().get(i).line(),
                                               columns,
                                               rows.get(i)));

        return Stream.concat(unknown, cells);
    }

    private record Column(String name, String path, boolean answers, Option<String> type) {
        static Column column(String name, String given, Kinds kinds) {
            boolean isField = !name.contains(" ") && !Node.isFact(name) && !name.equals(NUMBER);
            var path = isField
                       ? given + "." + name
                       : name;

            return new Column(name, path, isField || name.equals(given), kinds.of(path));
        }
    }

    private Stream<Refusal> row(int line, List<Column> columns, List<String> cells) {
        return IntStream.range(0,
                               Math.min(columns.size(),
                                        cells.size()))
                        .filter(i -> !columns.get(i)
                                             .name()
                                             .equals(NUMBER))
                        .boxed()
                        .flatMap(i -> cell(line,
                                           columns.get(i),
                                           cells.get(i)));
    }

    private Stream<Refusal> cell(int line, Column column, String text) {
        if (text.isEmpty()) {
            return Stream.of(wrong(line, column.name(), "has an empty cell; `any` says that the value does not matter"));
        }

        if (column.answers()) {
            return answer(line, column, text);
        }

        if (text.equals("any")) {
            return Stream.empty();
        }

        if (text.startsWith("not over ") || text.startsWith("not at least ") || text.equals("not any")) {
            return Stream.of(wrong(line,
                                   text,
                                   "cannot be asked; `not` takes a value. For what is not `over` or not `at least` a value, use a first-match table "
                                  + "and put it in a later row"));
        }

        if (text.startsWith("not ")) {
            return value(line,
                         column,
                         text.substring("not ".length()));
        }

        return Stream.of("over ", "at least ")
                     .filter(text::startsWith)
                     .findFirst()
                     .map(asks -> ordered(line,
                                          column,
                                          asks,
                                          text.substring(asks.length())))
                     .orElseGet(() -> value(line, column, text));
    }

    private Stream<Refusal> answer(int line, Column column, String text) {
        return Tables.isQuestion(text)
               ? Stream.of(wrong(line,
                                 text,
                                 "is a question; the column " + column.name() + " is an answer, and needs one value"))
               : value(line, column, text);
    }

    private Stream<Refusal> ordered(int line, Column column, String asks, String text) {
        return column.type()
                     .filter(type -> !Kinds.isOrdered(type))
                     .fold(() -> value(line, column, text),
                           _ -> Stream.of(wrong(line,
                                                asks + text,
                                                "asks for an order, which " + column.name() + " does not have")));
    }

    private Stream<Refusal> value(int line, Column column, String text) {
        if (text.startsWith("fails with ")) {
            return Stream.empty();
        }

        return column.type()
                     .fold(() -> readable(line, text),
                           type -> typed(line,
                                         column.name(),
                                         text,
                                         type));
    }

    /// Nothing says what stands here, but something that is no value at all is still wrong.
    private Stream<Refusal> readable(int line, String text) {
        boolean isValue = Names.YES_NO.contains(text) || text.equals("granted") || Tables.isList(text) || kinds.names()
                                                                                                               .literal(text)
                                                                                                               .isPresent();

        return isValue
               ? Stream.empty()
               : Stream.of(wrong(line, text, "is no value; text is written in quotes"));
    }

    private Stream<Refusal> typed(int line, String column, String text, String type) {
        if (type.equals("permission")) {
            return text.equals("granted")
                   ? Stream.empty()
                   : Stream.of(wrong(line,
                                     text,
                                     "is no answer for a permission; write `granted` or `fails with <Failure>`"));
        }

        if (type.startsWith(Kinds.LIST_OF)) {
            return list(line,
                        column,
                        text,
                        type.substring(Kinds.LIST_OF.length()));
        }

        return type.startsWith(Kinds.RECORD_OF)
               ? Stream.of(wrong(line,
                                 column,
                                 "is a record; give each of its fields a column of its own, like `" + column
                                + ".<field>`"))
               : fault(line, text, type);
    }

    private Stream<Refusal> list(int line, String column, String text, String item) {
        if (kinds.names().literal(text).flatMap(value -> value.text("fact")).isPresent()) {
            return Stream.empty();
        }

        if (!Tables.isList(text)) {
            return Stream.of(wrong(line, text, "is no list; write `empty`, or `(a, b), (c, d)`"));
        }

        return kinds.plain(item)
                    .stream()
                    .flatMap(type -> Tables.items(text).flatMap(values -> item(line, column, values, type)));
    }

    private Stream<Refusal> item(int line, String column, List<String> values, String type) {
        var types = type.startsWith(Kinds.RECORD_OF)
                    ? Kinds.fields(type).stream().map(field -> field.substring(field.indexOf(' ') + 1)
                                                                    .strip()).toList()
                    : List.of(type);

        if (types.size() != values.size()) {
            return Stream.of(wrong(line,
                                   "(" + String.join(", ", values) + ")",
                                   "has " + values.size() + " values, and an item of " + column + " has " + types.size()));
        }

        return IntStream.range(0,
                               values.size())
                        .boxed()
                        .flatMap(i -> kinds.plain(types.get(i))
                                           .stream()
                                           .flatMap(plain -> fault(line,
                                                                   values.get(i),
                                                                   plain)));
    }

    private Stream<Refusal> fault(int line, String text, String type) {
        return kinds.fault(text, type)
                    .stream()
                    .map(fault -> wrong(line, text, fault));
    }

    private Refusal wrong(int line, String text, String fault) {
        return Refusal.refusal(Fault.WRONG_VALUE, file, line, "`" + text + "` " + fault);
    }
}
