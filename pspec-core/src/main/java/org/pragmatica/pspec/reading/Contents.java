package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.List;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;
import java.util.function.Supplier;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Inverse;


/// Reads everything normative in one file, section by section. Defaults are filled in; commentary is left out.
record Contents(Node root, Names names, Expressions expressions) {
    private static final Pattern VALIDITY = Pattern.compile("(.+?) to (.+)");
    static final Pattern BOUND = Pattern.compile("(at least|at most|exactly) (.+)");
    private static final Pattern NAMED = Pattern.compile("(.+), (?:smallest amount )?([^,]+)");
    private static final String SMALLEST = ", smallest amount ";
    private static final String CONFIGURED = ", configured";
    private static final String NOTHING = "nothing";
    private static final String FAILS = "the process fails";

    /// `shared` is the guarantees file, if there is one; its facts say what the names mean.
    static Contents contents(Node root, Option<Node> shared) {
        var names = Names.names(Stream.concat(Stream.of(root), shared.stream()).toList());

        return new Contents(root, names, Expressions.expressions(names));
    }

    Fields read() {
        var about = root.all("FmEntry")
                        .map(Node::text)
                        .map(line -> line.split(":", 2))
                        .map(pair -> Value.Field.field(pair[0].strip(),
                                                       Value.Text.text(pair[1].strip())))
                        .toList();

        return Fields.one("title",
                          root.first("Title").map(title -> title.text()
                                                                .substring(1)
                                                                .strip()).or(""))
                     .withText("kind",
                               Fields.fields(about).text("kind"))
                     .with("about",
                           Fields.fields(about.stream().filter(field -> !field.key()
                                                                              .equals("kind")).toList()))
                     .with("trigger",
                           section("Trigger", this::trigger))
                     .with("input",
                           section("Input", this::input))
                     .with("onInvalidInput",
                           section("OnInvalid", this::onInvalid))
                     .with("output",
                           section("Output", this::output))
                     .withItems("failures",
                                items("Failures", this::failures))
                     .withItems("facts",
                                items("Facts", this::facts))
                     .withItems("namedValues",
                                items("NamedValues", this::namedValues))
                     .withItems("rules",
                                root.all("Rule").map(this::rule).toList())
                     .with("contract",
                           section("Contract", this::contract))
                     .withItems("calls",
                                root.all("Leaf").map(this::call).toList())
                     .withItems("transactions",
                                root.all("TransactionOf").map(Node::parent).map(Contents::transaction).toList())
                     .withItems("adapterGuarantees",
                                items("AdapterGuar", Contents::adapterGuarantees))
                     .withItems("invariants",
                                items("Invariants",
                                      section -> invariants(section.children())))
                     .withItems("steps",
                                items("Steps", this::steps))
                     .with("undo",
                           section("Undo", Contents::undo))
                     .withItems("states",
                                items("States",
                                      states -> states.children("Name")
                                                      .stream()
                                                      .map(Node::text)
                                                      .map(Value.Text::text)
                                                      .toList()))
                     .withItems("transitions",
                                items("Transitions", this::transitions))
                     .withItems("guarantees",
                                root.all("Entry").map(this::guarantee).toList())
                     .withTexts("parts",
                                root.all("PartItem").map(item -> item.children("SpecRef")
                                                                     .getFirst()
                                                                     .text()))
                     .withItems("offers",
                                root.all("Offer").map(Contents::offer).toList())
                     .withItems("uses",
                                root.all("UsedFact").map(Contents::usedFact).toList())
                     .withItems("keeps",
                                root.all("Kept").map(Contents::kept).toList())
                     .withItems("changeDrivers",
                                root.all("Driver").map(Contents::changeDriver).toList());
    }

    private interface Reader<T> {
        T read(Node section);
    }

    private Option<Fields> section(String kind, Reader<Fields> reader) {
        return root.first(kind)
                   .map(reader::read)
                   .filter(content -> !content.fields()
                                              .isEmpty());
    }

    private <T extends Value> List<T> items(String kind, Reader<List<T>> reader) {
        return root.first(kind)
                   .map(reader::read)
                   .or(List.of());
    }

    // ---- what goes in and out
    private Fields trigger(Node section) {
        var keys = Keys.keys(section.children(), "TriggerKey");

        return Fields.NONE.withText("startedBy",
                                    keys.text("started by"))
                          .withTexts("gives",
                                     keys.list("gives").filter(name -> !name.equals(NOTHING)))
                          .withItems("aspects",
                                     keys.all("aspect")
                                         .map(node -> node.children("Name"))
                                         .map(pair -> Fields.one("name",
                                                                 pair.getFirst().text())
                                                            .with("gives",
                                                                  pair.getLast().text()))
                                         .toList());
    }

    private Fields input(Node section) {
        return Fields.NONE.withTexts("facts",
                                     Keys.keys(section.children(),
                                               "InputFact")
                                         .all("fact")
                                         .map(node -> node.pair()
                                                          .value()))
                          .withItems("fields",
                                     fields(section))
                          .withItems("each",
                                     section.children("NestedInput").stream().map(this::nested).toList());
    }

    private Fields nested(Node node) {
        var words = node.children("Name");

        return Fields.one("name",
                          words.getFirst().text())
                     .with("of",
                           words.getLast().text())
                     .withItems("fields",
                                fields(node));
    }

    private List<Fields> fields(Node section) {
        return section.children("FieldDecl")
                      .stream()
                      .map(this::field)
                      .toList();
    }

    private Fields field(Node node) {
        var type = node.children("FieldType").getFirst().text();
        var required = node.children("Presence").getFirst().text().equals("required");

        return Fields.one("name",
                          node.name())
                     .with("type",
                           names.type(type))
                     .with("required",
                           Value.Flag.flag(required))
                     .with("becomes",
                           node.children("Path").getFirst().text())
                     .withItems("checks",
                                checks(node));
    }

    /// An `else` names the problem of every check since the one before it.
    private List<Fields> checks(Node node) {
        var done = new ArrayList<Fields>();
        var waiting = new ArrayList<Fields>();

        node.children()
            .forEach(child -> {
                         waiting.addAll(checksIn(child));
                         if (child.kind()
                                  .equals("Problem")) {
                             waiting.stream()
                                    .map(check -> check.with("problem",
                                                             child.name()))
                                    .forEach(done::add);
                             waiting.clear();
                         }
                     });
        done.addAll(waiting);

        return done;
    }

    private List<Fields> checksIn(Node part) {
        return switch (part.kind()) {
            case "FieldType" -> part.text().equals("text")
                                ? List.of()
                                : List.of(Fields.one("check", "of its type"));
            case "Presence" -> part.text().equals("required")
                               ? List.of(Fields.one("check", "present"))
                               : List.of();
            case "Constraint" -> Stream.of(part.text().split(" and ")).map(String::strip).map(this::check).toList();
            default -> List.of();
        };
    }

    private Fields check(String text) {
        var bound = BOUND.matcher(text);

        return bound.matches()
               ? Fields.one("check",
                            bound.group(1))
                       .with("value",
                             bound.group(2).equals("one")
                             ? Fields.one("number", "1")
                             : names.value(bound.group(2)))
               : Fields.one("check", text);
    }

    private Fields onInvalid(Node section) {
        var keys = Keys.keys(section.children(), "OnInvalidKey");

        return Fields.NONE.withText("failsWith",
                                    keys.text("fails with"))
                          .withText("problemsReported",
                                    keys.text("problems reported"));
    }

    private Fields output(Node section) {
        var fields = section.children("FieldName");
        var sources = section.children("Path");

        return Fields.NONE.withText("fact",
                                    Keys.keys(section.children(),
                                              "OutputFact").text("fact"))
                          .withItems("fields",
                                     IntStream.range(0,
                                                     fields.size())
                                              .mapToObj(i -> Fields.one("name",
                                                                        fields.get(i).named())
                                                                   .with("from",
                                                                         sources.get(i).text())
                                                                   .withFlag("optional",
                                                                             Drafting.mayMiss(section,
                                                                                              sources.get(i))))
                                              .toList());
    }

    private List<Fields> failures(Node section) {
        return Invariants.grouped(section.children())
                         .stream()
                         .map(group -> Fields.one("name",
                                                  group.getFirst().text())
                                             .withText("carries",
                                                       Option.from(group.stream()
                                                                        .filter(node -> node.kind()
                                                                                            .equals("Text"))
                                                                        .map(Node::text)
                                                                        .findFirst())))
                         .toList();
    }

    // ---- facts and values
    private List<Fields> facts(Node section) {
        var facts = new ArrayList<Fields>();
        var nodes = section.children();

        IntStream.range(0,
                        nodes.size())
                 .filter(i -> nodes.get(i)
                                   .kind()
                                   .equals("FactDecl"))
                 .mapToObj(i -> fact(nodes.get(i),
                                     nodes.stream()
                                          .skip(i + 1L)
                                          .takeWhile(node -> !node.kind()
                                                                  .equals("FactDecl"))
                                          .filter(node -> node.kind()
                                                              .equals("CaseItem"))
                                          .map(Node::pair)
                                          .toList()))
                 .forEach(facts::add);

        return facts;
    }

    private Fields fact(Node node, List<Node.Pair> meanings) {
        var type = node.children("FactType").getFirst();
        var text = node.pair().value();
        var kind = text.split("[ ,]", 2) [0];
        var fact = Fields.one("name", node.name()).with("is", kind);

        return switch (kind) {
            case "value" -> fact.with("type",
                                      names.type(text.substring("value ".length())));
            case "list" -> fact.with("of", type.name());
            case "record" -> fact.withItems("fields",
                                            type.children("FieldSpec").stream().map(this::recordField).toList());
            case "choice" -> fact.withItems("cases",
                                            type.children("ChoiceCase").stream().map(Node::text).map(name -> choiceCase(name,
                                                                                                                        meanings)).toList());
            case Kinds.REFERENCE -> fact.with("meaning",
                                              type.children("Text").getFirst().text());
            default -> fact;
        };
    }

    private Fields recordField(Node node) {
        return Fields.one("name",
                          node.name())
                     .with("type",
                           names.type(Declared.fieldType(node)))
                     .withFlag("optional",
                               Declared.isOptionalField(node));
    }

    private static Fields choiceCase(String name, List<Node.Pair> meanings) {
        return Fields.one("name", name).withText("meaning",
                                                 Option.from(meanings.stream()
                                                                     .filter(pair -> pair.key()
                                                                                         .strip()
                                                                                         .equals(name))
                                                                     .map(Node.Pair::value)
                                                                     .findFirst()));
    }

    private List<Fields> namedValues(Node section) {
        return Invariants.grouped(section.children())
                         .stream()
                         .map(group -> namedValue(group.getFirst().text(),
                                                  group.get(1).text()))
                         .toList();
    }

    private Fields namedValue(String name, String text) {
        var value = Fields.one("name", name);
        var parts = NAMED.matcher(text);

        if (names.literal(text).isPresent() || !parts.matches()) {
            return value.with("value", names.value(text));
        }

        var typed = value.with("type",
                               names.type(parts.group(1)));

        if (text.endsWith(CONFIGURED)) {
            return typed.withFlag("configured", true);
        }

        return typed.with(text.contains(SMALLEST)
                          ? "smallestAmount"
                          : "value",
                          names.value(parts.group(2)));
    }

    // ---- rules
    private Fields rule(Node node) {
        var keys = Keys.keys(node.children(), "RuleKey");
        var tables = Tables.tables(names,
                                   keys.text("gives").or(""));
        var own = formulas(node);

        return Fields.one("name",
                          node.name())
                     .withText("kind",
                               keys.text("kind"))
                     .withText("gives",
                               keys.text("gives"))
                     .withText("chosenBy",
                               keys.text("chosen by"))
                     .withText("driver",
                               keys.text("driver").orElse(this::driver))
                     .withText("basis",
                               keys.text("from"))
                     .withItems("formulas", own)
                     .withItems("versions",
                                Stream.concat(node.children("Table")
                                                  .stream()
                                                  .map(table -> Fields.NONE.withItems("rows",
                                                                                      tables.rows(table))),
                                              node.children("Version").stream().map(version -> version(version, tables)))
                                      .toList())
                     .withItems("examples",
                                examples(node, "Examples", tables));
    }

    private Option<String> driver() {
        return Option.from(root.all("FmEntry")
                               .map(Node::text)
                               .filter(line -> line.startsWith("driver:"))
                               .map(line -> line.substring("driver:".length())
                                                .strip())
                               .findFirst());
    }

    private static List<Fields> examples(Node node, String kind, Tables tables) {
        return node.children(kind)
                   .stream()
                   .flatMap(examples -> examples.children("Table")
                                                .stream())
                   .flatMap(table -> tables.rows(table)
                                           .stream())
                   .toList();
    }

    /// `the beginning` and `further notice` are no bound, so they are left out.
    private Fields version(Node node, Tables tables) {
        var validity = VALIDITY.matcher(node.children("Text").getFirst().text());
        var stated = validity.matches();

        return Fields.NONE.withText("unread",
                                    stated
                                    ? Option.none()
                                    : Option.some(node.children("Text").getFirst().text()))
                          .withText("validFrom",
                                    bound(stated,
                                          () -> validity.group(1),
                                          "the beginning"))
                          .withText("validTo",
                                    bound(stated,
                                          () -> validity.group(2),
                                          "further notice"))
                          .withItems("formulas",
                                     formulas(node))
                          .withItems("rows",
                                     node.children("Table")
                                         .stream()
                                         .flatMap(table -> tables.rows(table)
                                                                 .stream())
                                         .toList());
    }

    private static Option<String> bound(boolean stated, Supplier<String> text, String open) {
        return stated
               ? Option.some(text.get()).filter(date -> !date.equals(open))
               : Option.none();
    }

    private List<Fields> formulas(Node node) {
        var formulas = node.children("Formula");
        var among = expressions.among(formulas.stream().map(Node::name));

        return formulas.stream()
                       .map(formula -> Fields.one("name",
                                                  formula.name())
                                             .with("value",
                                                   among.code(formula.children("Code").getFirst()))
                                             .with("rounding",
                                                   rounding(formula.children("Rounding").getFirst().text())))
                       .toList();
    }

    private static Fields rounding(String text) {
        var parts = text.replaceFirst("^rounded ", "").split(" to ");

        return parts.length == 1
               ? Fields.one("mode", text)
               : Fields.one("mode", parts[0]).with("to", Fields.one("number", parts[1]));
    }

    // ---- the contract
    private Fields contract(Node section) {
        var keys = Keys.keys(section.children(), "ContractKey");

        return Fields.NONE.withText("reconciliation",
                                    keys.text("reconciliation"))
                          .withTexts("reliesOn",
                                     keys.list("relies on"));
    }

    private Fields call(Node leaf) {
        var keys = Keys.keys(leaf.children(), "LeafKey");
        var gives = keys.text("gives");

        return Fields.one("name",
                          Declared.callName(leaf))
                     .with("of",
                           leaf.parent().text().startsWith("### Company rule")
                           ? "company rule"
                           : "adapter")
                     .withTexts("takes",
                                keys.list("takes"))
                     .withTexts("canDoWithout",
                                keys.list("can do without"))
                     .withText("gives", gives)
                     .with("canFailWith",
                           keys.node("can fail with").map(_ -> Value.Items.texts(keys.list("can fail with"))))
                     .withText("effect",
                               keys.text("effect").map(text -> text.split(" ", 2) [0]))
                     .withText("changes",
                               keys.text("effect")
                                   .filter(text -> text.startsWith(Declared.CHANGES))
                                   .map(text -> text.substring(Declared.CHANGES.length())))
                     .with("inverse",
                           keys.text("inverse").map(text -> inverse(Declared.statedInverse(leaf.parent().name(),
                                                                                           text))))
                     .withTexts("replaces",
                                keys.list("replaces"))
                     .withTexts("restores",
                                keys.list("restores"))
                     .withTexts("atMostOncePer",
                                keys.list("at most once per"))
                     .withText("driver",
                               keys.text("driver").orElse(this::driver))
                     .withItems("examples",
                                examples(leaf,
                                         "LeafExamples",
                                         Tables.tables(names,
                                                       gives.or(""))));
    }

    private static Fields inverse(Inverse inverse) {
        return switch (inverse) {
            case Inverse.By(String call) -> Fields.one(call.contains(".")
                                                       ? "call"
                                                       : "specification",
                                                       call);
            case Inverse.OfTransaction(_, String call) -> Fields.one("call", call);
            case Inverse.Absent _ -> Fields.NONE.withFlag("impossible", true);
        };
    }

    private static Fields transaction(Node container) {
        return Fields.one("name",
                          container.name())
                     .withTexts("of",
                                Keys.keys(container.children(),
                                          "TransactionOf").list("of"))
                     .withText("inverse",
                               Keys.keys(container.children(),
                                         "TransactionInverse").text("inverse"));
    }

    private static List<Fields> adapterGuarantees(Node section) {
        return Invariants.grouped(section.children(),
                                  "Text")
                         .stream()
                         .map(group -> adapterGuarantee(group.getFirst().text(),
                                                        Keys.keys(group, "GuarKey")))
                         .toList();
    }

    private static Fields adapterGuarantee(String name, Keys keys) {
        return Fields.one("name", name)
                     .withTexts("after",
                                keys.list("after"))
                     .withText("calling",
                               keys.text("calling"))
                     .withTexts("withTheSame",
                                keys.list("with the same"))
                     .withText("must",
                               keys.text("must"));
    }

    private Fields guarantee(Node entry) {
        var groups = Invariants.grouped(entry.children());
        var keys = Keys.keys(groups.getFirst(), "EntryKey");

        return Fields.one("name",
                          entry.name())
                     .withTexts("operations",
                                keys.list("operations"))
                     .withText("guarantee",
                               keys.text("guarantee"))
                     .withText("mechanism",
                               keys.text("mechanism"))
                     .withItems("invariants",
                                groups.stream().skip(1).map(this::invariant).toList());
    }

    // ---- invariants and steps
    private List<Fields> invariants(List<Node> nodes) {
        return Invariants.grouped(nodes)
                         .stream()
                         .map(this::invariant)
                         .toList();
    }

    private Fields invariant(List<Node> group) {
        var keys = Keys.keys(group, "InvKey");
        var otherwise = keys.node("else");

        return Fields.one("name",
                          group.getFirst().text())
                     .with("for",
                           keys.node("for").map(expressions::scope).or(Fields.one("the", "process")))
                     .withItems("when",
                                tests(keys.node("when")))
                     .withItems("mustHold",
                                keys.all("must hold").flatMap(node -> expressions.condition(node)
                                                                                 .stream()).toList())
                     .with("else",
                           otherwise.map(Contents::otherwise));
    }

    private static Fields otherwise(Node key) {
        return Fields.one(key.pair().value().startsWith("problem ")
                          ? "problem"
                          : "failsWith",
                          key.children("Name").getLast().text());
    }

    private List<Fields> tests(Option<Node> key) {
        return key.map(expressions::condition)
                  .or(List.of());
    }

    private List<Fields> steps(Node section) {
        return section.children()
                      .stream()
                      .flatMap(this::part)
                      .toList();
    }

    private Stream<Fields> part(Node node) {
        return switch (node.kind()) {
            case "Step" -> Stream.of(step(node.children()));
            case "Repetition" -> Stream.of(repetition(Drafting.nameOf(node),
                                                      Drafting.collectedAs(node),
                                                      Invariants.grouped(node.children())));
            default -> Stream.empty();
        };
    }

    private Fields repetition(String name, Option<String> collectedAs, List<List<Node>> groups) {
        var words = groups.stream().limit(2).map(group -> group.getFirst()
                                                               .text()).toList();

        return Fields.one("name", name)
                     .with("each",
                           words.get(0))
                     .with("of",
                           words.get(1))
                     .withText("collectedAs", collectedAs)
                     .withItems("steps",
                                groups.stream().skip(2).map(this::step).toList());
    }

    private Fields step(List<Node> group) {
        var keys = Keys.keys(group, "StepKey");

        return Fields.one("name",
                          group.getFirst().text())
                     .withItems("when",
                                tests(keys.node("runs when")))
                     .withFlag("fallback",
                               keys.text("runs when").filter("as fallback"::equals).isPresent())
                     .withText("does",
                               keys.text("does"))
                     .withTexts("needs",
                                keys.list("needs"))
                     .with("ifItFails",
                           ifItFails(keys.text("if it fails").or(FAILS)))
                     .withTexts("mustFollow",
                                keys.list("must follow"));
    }

    private static Fields ifItFails(String text) {
        return Fallback.fallback(text)
                       .map(then -> Fields.one("try",
                                               then.step())
                                          .withTexts("onlyFor",
                                                     then.onlyFor().stream()))
                       .or(() -> fails(text));
    }

    private static Fields fails(String text) {
        return Fields.one("process", "fails").withText("remark",
                                                       Option.some(text.substring(FAILS.length()).strip()).filter(rest -> !rest.isEmpty()));
    }

    // ---- levels above the process
    private static Fields offer(Node offer) {
        var keys = Keys.keys(offer.children(), "OfferKey");

        return Fields.one("name",
                          offer.name())
                     .withText("from",
                               keys.text("from"))
                     .withText("ends",
                               keys.text("ends"))
                     .withText("instead",
                               keys.text("instead"))
                     .withTexts("calls",
                                keys.list("calls"))
                     .withItems("answers",
                                offer.children("Answer")
                                     .stream()
                                     .map(answer -> Fields.one("call",
                                                               answer.children("Name").getFirst().text())
                                                          .with("process",
                                                                answer.children("SpecRef").getFirst().text()))
                                     .toList());
    }

    private static Fields usedFact(Node item) {
        var names = item.children("Name");

        return Fields.one("name",
                          names.getFirst().text())
                     .with("from",
                           names.getLast().text());
    }

    private static Fields kept(Node item) {
        var said = item.children("Text").getFirst().text().split(", read by ", 2);

        return Fields.one("name",
                          item.children("Name").stream().map(Node::text).collect(Collectors.joining(" ")))
                     .withTexts("adapters",
                                Stream.of(said[0].split(",")).map(String::strip))
                     .withText("readBy",
                               Option.some(said).filter(parts -> parts.length > 1).map(parts -> parts[1].strip()));
    }

    private static Fields changeDriver(Node driver) {
        var keys = Keys.keys(driver.children(), "DriverKey");

        return Fields.one("name",
                          driver.name())
                     .withText("decides",
                               keys.text("decides"))
                     .withText("is",
                               keys.text("is"))
                     .withText("toldBy",
                               keys.text("told by"))
                     .withTexts("knownAs",
                                keys.text("known as")
                                    .stream()
                                    .flatMap(names -> Stream.of(names.split(",")))
                                    .map(String::strip))
                     .withItems("asksFor",
                                keys.all("asks for")
                                    .flatMap(node -> node.children("Asked")
                                                         .stream())
                                    .map(asked -> Fields.one("name",
                                                             asked.children("SpecRef").getFirst().text())
                                                        .with("howOften",
                                                              asked.children("Text").getFirst().text()))
                                    .toList());
    }

    // ---- workflows
    private static Fields undo(Node section) {
        var keys = Keys.keys(section.children(), "UndoKey");

        return Fields.NONE.with("inverse",
                                keys.text("inverse").map(text -> inverse(Declared.statedInverse("", text))))
                          .withTexts("atMostOncePer",
                                     keys.list("at most once per"));
    }

    private List<Fields> transitions(Node section) {
        return section.children("Transition")
                      .stream()
                      .map(this::transition)
                      .toList();
    }

    private Fields transition(Node node) {
        var states = node.children("Name");

        return Fields.one("name",
                          node.children("SpecRef").getFirst().text())
                     .with("from",
                           states.getFirst().text())
                     .with("to",
                           states.getLast().text())
                     .with("after",
                           node.first("After").map(this::after))
                     .withItems("when",
                                tests(node.first("Condition")));
    }

    private Fields after(Node node) {
        return Fields.NONE.with("time",
                                expressions.moment(node))
                          .with("zone",
                                node.first("ZoneRef").map(zone -> names.value(zone.text())));
    }
}
