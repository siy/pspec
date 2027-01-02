package org.pragmatica.pspec.writing;

import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Sharing;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Text;

import static org.pragmatica.pspec.writing.Phrases.condition;
import static org.pragmatica.pspec.writing.Phrases.fields;
import static org.pragmatica.pspec.writing.Phrases.isSaid;
import static org.pragmatica.pspec.writing.Phrases.items;
import static org.pragmatica.pspec.writing.Phrases.text;
import static org.pragmatica.pspec.writing.Phrases.texts;
import static org.pragmatica.pspec.writing.Phrases.type;
import static org.pragmatica.pspec.writing.Phrases.value;


/// Writes a model section by section, in the order of the language. What the guarantees file declares is left there.
record Sections(Fields model) {
    private static final int WIDTH = 110;
    private static final String FAILS = "the process fails";

    static Sections sections(Fields model) {
        return new Sections(model);
    }

    String written() {
        return Stream.of(frontmatter(),
                         section("Trigger",
                                 trigger(fields(model, "trigger"))),
                         section("Input",
                                 input(fields(model, "input"))),
                         section("On invalid input",
                                 onInvalid(fields(model, "onInvalidInput"))),
                         section("Output",
                                 output(fields(model, "output"))),
                         section("Failures",
                                 own("failures").map(Sections::failure)),
                         section("Steps",
                                 own("steps").flatMap(Sections::part)),
                         section("Undo",
                                 undo(fields(model, "undo"))),
                         section("States",
                                 texts(model, "states").map(name -> "- " + name)),
                         section("Transitions",
                                 own("transitions").map(Sections::transition)),
                         section("Facts",
                                 own("facts").flatMap(Sections::fact)),
                         section("Named values",
                                 own("namedValues").map(Sections::namedValue)),
                         section("Rules",
                                 own("rules").flatMap(this::rule)),
                         section("Contract",
                                 contract()),
                         section("Adapter guarantees",
                                 own("adapterGuarantees").flatMap(Sections::adapterGuarantee)),
                         section("Invariants",
                                 own("invariants").flatMap(one -> invariant("###", one))),
                         section("Entries",
                                 own("guarantees").flatMap(Sections::entry)),
                         section("Parts",
                                 texts(model, "parts").map(name -> "- " + name)),
                         section("Offers",
                                 own("offers").flatMap(Sections::offer)),
                         section("Uses",
                                 own("uses").map(use -> "- " + text(use, "name") + ", from " + text(use, "from"))),
                         section("Keeps",
                                 own("keeps").map(Sections::kept)),
                         section("Change drivers",
                                 own("changeDrivers").flatMap(Sections::changeDriver)))
                     .flatMap(lines -> lines)
                     .collect(Collectors.joining("\n", "", "\n"));
    }

    private Stream<Fields> own(String key) {
        return items(model, key).filter(item -> !Sharing.isShared(item));
    }

    // ---- lines
    private static Stream<String> section(String title, Stream<String> lines) {
        var all = lines.toList();

        return all.isEmpty()
               ? Stream.empty()
               : Stream.concat(Stream.of("", "## " + title), all.stream());
    }

    private static Stream<String> part(String heading, Stream<String> lines) {
        return Stream.concat(Stream.of("", heading), lines);
    }

    private static Stream<String> key(String key, String value) {
        return value.isEmpty()
               ? Stream.empty()
               : Stream.of("- " + key + ": " + value);
    }

    private static Stream<String> key(String key, Stream<String> values) {
        return key(key,
                   values.collect(Collectors.joining(", ")));
    }

    private static Stream<String> lines(List<Stream<String>> parts) {
        return parts.stream()
                    .flatMap(lines -> lines);
    }

    private Stream<String> frontmatter() {
        var about = fields(model, "about").fields().stream().map(Sections::entry).toList();

        return lines(List.of(Stream.of("---"),
                             about.stream().limit(1),
                             Stream.of("kind: " + text(model, "kind")),
                             about.stream().skip(1),
                             Stream.of("---", "# " + text(model, "title"))));
    }

    private static String entry(Field field) {
        return field.key() + ": " + (field.value() instanceof Text(String text)
                                     ? text
                                     : "");
    }

    // ---- what goes in and out
    private static Stream<String> trigger(Fields trigger) {
        return lines(List.of(key("started by", text(trigger, "startedBy")),
                             key("gives", texts(trigger, "gives")),
                             items(trigger, "aspects").flatMap(aspect -> key("aspect",
                                                                             text(aspect, "name")
                                                                            + " gives " + text(aspect, "gives")))));
    }

    private static Stream<String> input(Fields input) {
        return lines(List.of(texts(input, "facts").map(fact -> "- fact: " + fact),
                             items(input, "fields").map(Sections::inputField),
                             items(input, "each").flatMap(each -> part("### Each " + text(each, "name")
                                                                      + " of " + text(each, "of"),
                                                                       items(each, "fields").map(Sections::inputField)))));
    }

    /// Each check is written with its problem, but one that has the same problem as the next leaves it to that one.
    private static String inputField(Fields field) {
        var checks = items(field, "checks").toList();
        var type = type(fields(field, "type"));
        var parts = IntStream.range(0,
                                    checks.size())
                             .mapToObj(i -> check(checks.get(i),
                                                  type) + otherwise(checks, i))
                             .toList();
        boolean required = field.get("required").equals(Option.some(Value.Flag.flag(true)));

        return "- " + text(field, "name")
             + ": " + Stream.of(isChecked(checks, "of its type")
                                ? Stream.<String> empty()
                                : Stream.of(type),
                                parts.stream().limit(isChecked(checks, "of its type")
                                                     ? 1
                                                     : 0),
                                required
                                ? Stream.<String> empty()
                                : Stream.of("optional"),
                                parts.stream().skip(isChecked(checks, "of its type")
                                                    ? 1
                                                    : 0))
                            .flatMap(some -> some)
                            .collect(Collectors.joining(", "))
             + " becomes " + text(field, "becomes");
    }

    private static boolean isChecked(List<Fields> checks, String first) {
        return ! checks.isEmpty() && text(checks.getFirst(), "check").equals(first);
    }

    private static String otherwise(List<Fields> checks, int at) {
        var problem = text(checks.get(at), "problem");
        boolean isSaidLater = at + 1 < checks.size() && text(checks.get(at + 1), "problem").equals(problem);

        return problem.isEmpty() || isSaidLater
               ? ""
               : " else " + problem;
    }

    private static String check(Fields check, String type) {
        var name = text(check, "check");
        var bound = value(fields(check, "value"));

        return switch (name) {
            case "of its type" -> type;
            case "present" -> "required";
            default -> bound.isEmpty()
                       ? name
                       : name + " " + (type.startsWith("list") && bound.equals("1")
                                       ? "one"
                                       : bound);
        };
    }

    private static Stream<String> onInvalid(Fields section) {
        return lines(List.of(key("fails with", text(section, "failsWith")),
                             key("problems reported", text(section, "problemsReported"))));
    }

    private static Stream<String> output(Fields output) {
        return Stream.concat(key("fact", text(output, "fact")),
                             items(output, "fields").flatMap(field -> key(text(field, "name"),
                                                                          text(field, "from") + (isSaid(field,
                                                                                                        "optional")
                                                                                                 ? ", optional"
                                                                                                 : ""))));
    }

    private static String failure(Fields failure) {
        return "- " + text(failure, "name") + (isSaid(failure, "carries")
                                               ? ": carries " + text(failure, "carries")
                                               : "");
    }

    // ---- facts and values
    private static Stream<String> fact(Fields fact) {
        var start = "- " + text(fact, "name") + ": " + text(fact, "is");

        return switch (text(fact, "is")) {
            case "value" -> Stream.of(start + " " + type(fields(fact, "type")));
            case "list" -> Stream.of(start + " of " + text(fact, "of"));
            case "record" -> wrapped(start + " of ",
                                     items(fact, "fields").map(field -> (isSaid(field, "optional")
                                                                         ? "optional "
                                                                         : "") + text(field, "name")
                                                                       + " " + type(fields(field, "type"))).toList());
            case "choice" -> Stream.concat(Stream.of(start + " of " + items(fact, "cases").map(one -> text(one, "name")).collect(Collectors.joining(", "))),
                                           items(fact, "cases").filter(one -> isSaid(one, "meaning")).map(one -> "  - " + text(one,
                                                                                                                               "name")
                                                                                                                + ": " + text(one,
                                                                                                                              "meaning")));
            case "reference" -> Stream.of(start + ", " + text(fact, "meaning"));
            default -> Stream.of(start);
        };
    }

    /// A list may go on on the next line after a comma.
    private static Stream<String> wrapped(String start, List<String> values) {
        var lines = new java.util.ArrayList<String>();
        var line = new StringBuilder(start);

        for (int i = 0; i < values.size(); i++) {
            var next = values.get(i) + (i + 1 < values.size()
                                        ? ","
                                        : "");

            if (line.length() + next.length() > WIDTH && line.toString().endsWith(", ")) {
                lines.add(line.toString().stripTrailing());
                line = new StringBuilder("  ");
            }

            line.append(next).append(" ");
        }

        lines.add(line.toString().stripTrailing());

        return lines.stream();
    }

    private static String namedValue(Fields named) {
        var type = type(fields(named, "type"));
        var value = value(fields(named, "value"));

        return "- " + text(named, "name")
             + ": " + Stream.of(type,
                                isSaid(named, "configured")
                                ? "configured"
                                : "",
                                isSaid(named, "smallestAmount")
                                ? "smallest amount " + value(fields(named, "smallestAmount"))
                                : "",
                                value)
                            .filter(part -> !part.isEmpty())
                            .collect(Collectors.joining(", "));
    }

    // ---- rules
    private Stream<String> rule(Fields rule) {
        var versions = items(rule, "versions").toList();

        return part("### " + text(rule, "name"),
                    lines(List.of(key("kind", text(rule, "kind")),
                                  key("gives", text(rule, "gives")),
                                  key("chosen by", text(rule, "chosenBy")),
                                  driver(rule),
                                  key("from", text(rule, "basis")),
                                  formulas(rule),
                                  versions.stream().flatMap(version -> version(version, versions.size() == 1)),
                                  examples("####", rule))));
    }

    /// The one of the frontmatter need not be said again.
    private Stream<String> driver(Fields of) {
        var driver = text(of, "driver");

        return driver.equals(text(fields(model, "about"), "driver"))
               ? Stream.empty()
               : key("driver", driver);
    }

    private static Stream<String> formulas(Fields of) {
        return items(of, "formulas").map(formula -> "- " + text(formula, "name")
                                                   + ": " + Phrases.code(fields(formula, "value"))
                                                   + ", " + rounding(fields(formula, "rounding")));
    }

    private static String rounding(Fields rounding) {
        return isSaid(rounding, "to")
               ? "rounded " + text(rounding, "mode") + " to " + value(fields(rounding, "to"))
               : text(rounding, "mode");
    }

    private static Stream<String> version(Fields version, boolean isOnly) {
        var rows = items(version, "rows").toList();
        var table = rows.isEmpty()
                    ? Stream.<String> empty()
                    : Stream.concat(Stream.of(""),
                                    Grid.numbered(rows).stream());
        boolean isPlain = isOnly && !isSaid(version, "unread") && !isSaid(version, "validFrom") && !isSaid(version,
                                                                                                           "validTo") && !isSaid(version,
                                                                                                                                 "formulas");

        return isPlain
               ? table
               : part("#### valid " + version.text("unread")
                                             .or(() -> version.text("validFrom")
                                                              .or("the beginning")
                                                      + " to " + version.text("validTo")
                                                                        .or("further notice")),
                      Stream.concat(formulas(version), table));
    }

    private static Stream<String> examples(String level, Fields of) {
        var rows = items(of, "examples").toList();

        return rows.isEmpty()
               ? Stream.empty()
               : part(level + " Examples",
                      Grid.plain(rows).stream());
    }

    // ---- the contract
    private Stream<String> contract() {
        var contract = fields(model, "contract");
        var calls = own("calls").toList();

        return lines(List.of(key("reconciliation", text(contract, "reconciliation")),
                             key("relies on", texts(contract, "reliesOn")),
                             calls.stream()
                                  .map(Sections::container)
                                  .distinct()
                                  .flatMap(container -> part("### " + container,
                                                             calls.stream()
                                                                  .filter(call -> container(call).equals(container))
                                                                  .flatMap(this::call))),
                             own("transactions").flatMap(one -> part("### Transaction " + text(one, "name"),
                                                                     Stream.concat(key("of", texts(one, "of")),
                                                                                   key("inverse", text(one, "inverse")))))));
    }

    private static String container(Fields call) {
        var kind = text(call, "of");

        return (kind.equals("adapter")
                ? "Adapter"
                : kind.equals("company rule")
                  ? "Company rule"
                  : kind)
             + " " + text(call, "name").split("\\.", 2) [0];
    }

    private Stream<String> call(Fields call) {
        var name = text(call, "name").split("\\.", 2);

        return Stream.concat(Stream.of("#### " + name[name.length - 1]),
                             lines(List.of(key("takes", texts(call, "takes")),
                                           key("can do without", texts(call, "canDoWithout")),
                                           key("gives", text(call, "gives")),
                                           canFailWith(call),
                                           key("effect",
                                               Stream.of(text(call, "effect"),
                                                         text(call, "changes"))
                                                     .filter(text -> !text.isEmpty())
                                                     .collect(Collectors.joining(" "))),
                                           inverse(fields(call, "inverse"), name[0] + "."),
                                           key("replaces", texts(call, "replaces")),
                                           key("restores", texts(call, "restores")),
                                           key("at most once per", texts(call, "atMostOncePer")),
                                           driver(call),
                                           examples("#####", call))));
    }

    private static Stream<String> canFailWith(Fields call) {
        return call.items("canFailWith")
                   .isEmpty() && isSaid(call, "canFailWith")
               ? key("can fail with", "none")
               : key("can fail with", texts(call, "canFailWith"));
    }

    /// A call of the same adapter is named without it.
    private static Stream<String> inverse(Fields inverse, String adapter) {
        var call = text(inverse, "call");

        return isSaid(inverse, "impossible")
               ? key("inverse", "cannot be undone")
               : key("inverse",
                     isSaid(inverse, "specification")
                     ? text(inverse, "specification")
                     : call.startsWith(adapter)
                       ? call.substring(adapter.length())
                       : call);
    }

    private static Stream<String> adapterGuarantee(Fields one) {
        return part("### " + text(one, "name"),
                    lines(List.of(key("after", texts(one, "after")),
                                  key("calling", text(one, "calling")),
                                  key("with the same", texts(one, "withTheSame")),
                                  key("must", text(one, "must")))));
    }

    // ---- invariants and steps
    private static Stream<String> invariant(String level, Fields invariant) {
        var scope = fields(invariant, "for");
        var otherwise = fields(invariant, "else");

        return part(level + " " + text(invariant, "name"),
                    lines(List.of(scope.fields()
                                       .isEmpty() || isSaid(scope, "the")
                                  ? Stream.empty()
                                  : key("for", Phrases.scope(scope)),
                                  key("when", condition(invariant, "when")),
                                  key("must hold", condition(invariant, "mustHold")),
                                  key("else",
                                      isSaid(otherwise, "problem")
                                      ? "problem " + text(otherwise, "problem")
                                      : isSaid(otherwise, "failsWith")
                                        ? "fails with " + text(otherwise, "failsWith")
                                        : ""))));
    }

    private static Stream<String> part(Fields part) {
        return isSaid(part, "each")
               ? part("### For each " + text(part, "each")
                     + " of " + text(part, "of") + (isSaid(part, "collectedAs")
                                                    ? ", collected as " + text(part, "collectedAs")
                                                    : ""),
                      items(part, "steps").flatMap(step -> step("####", step)))
               : step("###", part);
    }

    /// A step of a draft may say nothing yet. Then its default stands there, because a heading needs a line.
    private static Stream<String> step(String level, Fields step) {
        var lines = lines(List.of(key("runs when",
                                      isSaid(step, "fallback")
                                      ? "as fallback"
                                      : condition(step, "when")),
                                  key("does", text(step, "does")),
                                  key("needs", texts(step, "needs")),
                                  key("if it fails", ifItFails(fields(step, "ifItFails"))),
                                  key("must follow", texts(step, "mustFollow")))).toList();

        return part(level + " " + text(step, "name"),
                    lines.isEmpty()
                    ? key("if it fails", FAILS)
                    : lines.stream());
    }

    private static String ifItFails(Fields then) {
        return isSaid(then, "try")
               ? "try " + Stream.concat(Stream.of(text(then, "try")),
                                        Stream.of(texts(then, "onlyFor").collect(Collectors.joining(", ")))
                                              .filter(names -> !names.isEmpty())
                                              .map(names -> "only for " + names))
                                .collect(Collectors.joining(", "))
               : isSaid(then, "remark")
                 ? FAILS + " " + text(then, "remark")
                 : "";
    }

    // ---- levels above the process
    private static Stream<String> offer(Fields offer) {
        return part("### " + text(offer, "name"),
                    lines(List.of(key("from", text(offer, "from")),
                                  key("ends", text(offer, "ends")),
                                  key("instead", text(offer, "instead")),
                                  key("calls", texts(offer, "calls")),
                                  items(offer, "answers").map(answer -> "- " + text(answer, "call") + ": " + text(answer, "process")))));
    }

    private static String kept(Fields kept) {
        return "- " + text(kept, "name") + ": " + texts(kept, "adapters").collect(Collectors.joining(", ")) + (isSaid(kept, "readBy")
                                                                              ? ", read by " + text(kept, "readBy")
                                                                              : "");
    }

    private static Stream<String> changeDriver(Fields driver) {
        var asked = items(driver, "asksFor").map(ask -> "  - " + text(ask, "name") + ": " + text(ask, "howOften"))
                         .toList();

        return part("### " + text(driver, "name"),
                    lines(List.of(key("decides", text(driver, "decides")),
                                  key("is", text(driver, "is")),
                                  key("told by", text(driver, "toldBy")),
                                  key("known as", texts(driver, "knownAs")),
                                  asked.isEmpty()
                                  ? Stream.empty()
                                  : Stream.concat(Stream.of("- asks for:"), asked.stream()))));
    }

    // ---- undo, workflows and guarantees files
    private static Stream<String> undo(Fields undo) {
        return Stream.concat(inverse(fields(undo, "inverse"), "\n"),
                             key("at most once per", texts(undo, "atMostOncePer")));
    }

    private static String transition(Fields transition) {
        var after = fields(transition, "after");
        var when = condition(transition, "when");

        return "- " + text(transition, "name")
             + ": " + text(transition, "from")
             + " to " + text(transition, "to") + (after.fields()
                                                       .isEmpty()
                                                  ? ""
                                                  : ", after " + Phrases.moment(after)) + (when.isEmpty()
                                                                                           ? ""
                                                                                           : ", when " + when);
    }

    private static Stream<String> entry(Fields entry) {
        return part("### " + text(entry, "name"),
                    lines(List.of(key("operations", texts(entry, "operations")),
                                  key("guarantee", text(entry, "guarantee")),
                                  key("mechanism", text(entry, "mechanism")),
                                  items(entry, "invariants").flatMap(one -> invariant("####", one)))));
    }
}
