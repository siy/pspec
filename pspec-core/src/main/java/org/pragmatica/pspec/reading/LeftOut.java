package org.pragmatica.pspec.reading;

import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.function.Predicate;
import java.util.function.UnaryOperator;
import java.util.regex.MatchResult;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Rule;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What a record says `optional` of may be missing although the record is there. So whoever uses such a field asks for it
/// first. The same holds for a whole fact that a condition or an invariant compares, and for one that keeps a call from happening
/// twice. This is refused whenever a step may run without it: the condition can always be written.
record LeftOut(String file, List<Node> roots, Draft draft, Names names, Set<String> absent) {
    private static final Pattern THERE = Pattern.compile("([A-Z]\\w*(?:\\.\\w+)*) is (?:present|not missing)");
    private static final Pattern WHERE = Pattern.compile("(\\S+) where (\\w+) is over\\b.*", Pattern.DOTALL);
    private static final Pattern ASKED = Pattern.compile("[\\w.]+ is (?:not )?(?:present|missing)");
    private static final Pattern PATH = Pattern.compile("\\b[A-Z]\\w*(?:\\.\\w+)*");
    private static final Pattern TEXT = Pattern.compile("\"[^\"]*\"");
    private static final String BECOMES = " becomes ";

    /// `roots` are this specification, which comes last, and what it shares.
    static LeftOut leftOut(String file, List<Node> roots, Draft draft, Names names) {
        return new LeftOut(file, roots, draft, names, Supplied.absent(draft, roots));
    }

    List<Refusal> refusals(Option<Process> process) {
        return Stream.of(input(),
                         neverGiven(),
                         ofLists(),
                         ownOutput(),
                         process.stream().flatMap(one -> inSteps(one.order().steps())),
                         process.stream().flatMap(one -> inInvariants(one.order().steps())),
                         process.stream().flatMap(one -> inOutput(one.order().steps())))
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    private Node own() {
        return roots.getLast();
    }

    // ---- what comes in
    private Stream<Refusal> input() {
        return own().all("FieldDecl")
                  .filter(Drafting::isOptional)
                  .flatMap(field -> input(field,
                                          becomes(field)));
    }

    private static String becomes(Node field) {
        return field.text()
                    .substring(field.text().lastIndexOf(BECOMES) + BECOMES.length())
                    .strip();
    }

    /// A record that the input builds field by field gets every field that is not optional. Said where the first one stands.
    private Stream<Refusal> neverGiven() {
        var parts = own().all("FieldDecl")
                       .filter(field -> becomes(field).indexOf('.') > 0 && becomes(field).indexOf('.') == becomes(field).lastIndexOf('.'))
                       .toList();
        var given = own().all("FieldDecl").map(LeftOut::becomes).toList();
        var first = new LinkedHashMap<String, Node>();

        parts.forEach(field -> first.putIfAbsent(Node.rootOf(becomes(field)), field));

        return first.entrySet()
                    .stream()
                    .flatMap(built -> names.fieldsOf(built.getKey())
                                           .stream()
                                           .filter(field -> given.stream()
                                                                 .noneMatch(path -> path.equals(field) || path.startsWith(field
                                                                                                                         + ".")) && !names.isOptional(field))
                                           .map(field -> refusal(Fault.NOT_ALWAYS_THERE,
                                                                 built.getValue().line(),
                                                                 "the input puts " + built.getKey()
                                                                + " together, and no field of it becomes " + field
                                                                + "; add one, or write `optional " + field.substring(field.indexOf('.') + 1)
                                                                + "` in the record")));
    }

    private Stream<Refusal> input(Node field, String path) {
        return path.contains(".") && !names.isOptional(path) && names.isField(path)
               ? Stream.of(refusal(Fault.NOT_ALWAYS_THERE,
                                   field.line(),
                                   "the input may leave out " + path
                                  + ", and its record says that it is always there; write `optional " + path.substring(path.lastIndexOf('.') + 1)
                                  + "` there"))
               : Stream.empty();
    }

    // ---- lists
    /// Some items have the field and others do not, so nothing says what the whole is.
    private Stream<Refusal> ofLists() {
        var root = own();

        return Stream.of(root.all("Agg")
                             .flatMap(node -> node.children("Path")
                                                  .stream()
                                                  .flatMap(path -> ofList(node,
                                                                          path.text()))),
                         root.all("Unary")
                             .flatMap(node -> WHERE.matcher(node.text())
                                                   .results()
                                                   .flatMap(found -> ofList(node,
                                                                            found.group(1) + "." + found.group(2)))),
                         root.all("Scope").flatMap(node -> node.all("Path")
                                                               .flatMap(path -> ofList(node,
                                                                                       path.text()))))
                     .flatMap(refusals -> refusals);
    }

    private Stream<Refusal> ofList(Node node, String path) {
        return names.mayMiss(path)
                    .stream()
                    .filter(Names.MayMiss::inItem)
                    .limit(1)
                    .map(part -> refusal(Fault.NOT_ALWAYS_THERE,
                                         node.line(),
                                         "`" + node.text()
                                        + "`: not every item has " + part.path()
                                        + ", and nothing says what counts for one without it; leave `optional` out of the record, or let a step "
                                        + "work out a value for each item"));
    }

    // ---- the output
    /// The record that the output puts together may also be declared here.
    private Stream<Refusal> ownOutput() {
        var types = roots.stream()
                         .flatMap(root -> root.all("FactDecl"))
                         .map(Node::pair)
                         .collect(Collectors.toMap(Node.Pair::key,
                                                   Declared::declaredType,
                                                   (_, own) -> own));

        return Agreement.output(types,
                                draft.result())
                        .stream()
                        .flatMap(output -> Agreement.differences(types, output, "under `## Facts`", "in the output")
                                                    .stream()
                                                    .map(difference -> refusal(Fault.DECLARED_OTHERWISE,
                                                                               draft.result().line(),
                                                                               output.key()
                                                                              + " is not one thing: " + difference)));
    }

    private Stream<Refusal> inOutput(List<Step> steps) {
        return Stream.concat(shown(steps), onceUndone(steps));
    }

    private Stream<Refusal> onceUndone(List<Step> steps) {
        return own().all("UndoKey")
                  .filter(key -> key.pair()
                                    .key()
                                    .equals("at most once per"))
                  .flatMap(key -> key.all("Path")
                                     .flatMap(path -> Stream.concat(whole(path.text(),
                                                                          steps),
                                                                    parts(path.text())))
                                     .filter(part -> !isDemanded(part, _ -> false))
                                     .filter(part -> mayLack(part,
                                                             Option.none(),
                                                             steps,
                                                             List.of()))
                                     .map(part -> refusal(Fault.NOT_ALWAYS_THERE,
                                                          key.line(),
                                                          "the undo happens at most once per " + part
                                                         + ", which may be missing; name facts that are always there")));
    }

    private Stream<Refusal> shown(List<Step> steps) {
        return draft.result()
                    .uses()
                    .stream()
                    .filter(use -> !use.optional())
                    .flatMap(use -> parts(use.path()).filter(part -> !isDemanded(part, _ -> false))
                                         .filter(part -> mayLack(part,
                                                                 Option.none(),
                                                                 steps,
                                                                 List.of()))
                                         .limit(1)
                                         .map(part -> refusal(Fault.NOT_ALWAYS_THERE,
                                                              use.line(),
                                                              "the output uses " + use.path()
                                                             + ", and " + part
                                                             + " may be missing; say `, optional` after it")));
    }

    // ---- steps
    /// One for each field, where it is used first.
    private Stream<Refusal> inSteps(List<Step> steps) {
        return inSteps(steps, steps).collect(Collectors.toMap(Map.Entry::getKey,
                                                              Map.Entry::getValue,
                                                              (first, _) -> first,
                                                              LinkedHashMap::new))
                      .values()
                      .stream();
    }

    /// `around` has every step whose facts can be used here.
    private Stream<Map.Entry<String, Refusal>> inSteps(List<Step> steps, List<Step> around) {
        return steps.stream()
                    .flatMap(step -> step.action() instanceof Action.ForEach each
                                     ? inSteps(each.steps().steps(),
                                               Stream.concat(around.stream(),
                                                             each.steps().steps().stream()).toList())
                                     : inStep(step, around));
    }

    private Stream<Map.Entry<String, Refusal>> inStep(Step step, List<Step> around) {
        return Stream.of(lacking(step,
                                 around,
                                 step.when()
                                     .stream()
                                     .map(Condition::text)
                                     .flatMap(LeftOut::compared)
                                     .flatMap(path -> compared(path, around)),
                                 part -> "step " + step.name()
                                        + " asks about " + part
                                        + ", which may be missing; say `runs when: " + part
                                        + " is present and ...`"),
                         lacking(step,
                                 around,
                                 used(step.action()).flatMap(this::parts),
                                 part -> "step " + step.name()
                                        + " uses " + part
                                        + ", which its record may leave out; say `runs when: " + part
                                        + " is present`" + (step.action() instanceof Action.Calls(var call)
                                                            ? ", or say of " + call.name() + " that it can do without"
                                                            : "")),
                         lacking(step,
                                 around,
                                 leaves(step.action()).flatMap(LeftOut::once)
                                       .flatMap(path -> Stream.concat(whole(path, around),
                                                                      parts(path))),
                                 part -> step.call()
                                             .map(Call::name)
                                             .or("the call")
                                        + " happens at most once per " + part
                                        + ", which may be missing when step " + step.name()
                                        + " runs; name facts that are always there"))
                     .flatMap(refusals -> refusals);
    }

    private Stream<Map.Entry<String, Refusal>> lacking(Step step,
                                                       List<Step> around,
                                                       Stream<String> parts,
                                                       UnaryOperator<String> text) {
        return parts.distinct()
                    .filter(part -> !isDemanded(part,
                                                name -> isCheckedBy(step, name)))
                    .filter(part -> mayLack(part,
                                            Option.some(step),
                                            around,
                                            List.of()))
                    .map(part -> Map.entry(part,
                                           refusal(Fault.NOT_ALWAYS_THERE,
                                                   draft.line(step.name()),
                                                   text.apply(part))));
    }

    private boolean mayLack(String part, Option<Step> user, List<Step> around, List<String> also) {
        return Ways.ways(around, names, absent).mayLack(part, user, also);
    }

    private static boolean isCheckedBy(Step step, String invariant) {
        return step.checks()
                   .stream()
                   .anyMatch(check -> check.name()
                                           .equals(invariant));
    }

    // ---- invariants
    private Stream<Refusal> inInvariants(List<Step> steps) {
        return Supplied.invariants(List.of(own())).flatMap(group -> inInvariant(group, steps));
    }

    /// One that a step needs is asked when that step runs. One that no step needs is asked at the end.
    private Stream<Refusal> inInvariant(List<Node> group, List<Step> steps) {
        var name = group.stream().limit(1).map(Node::text).collect(Collectors.joining());
        var users = users(name, steps, steps).toList();

        return (users.isEmpty()
                ? inInvariant(group, name, Option.none(), steps)
                : users.stream()
                       .flatMap(user -> inInvariant(group,
                                                    name,
                                                    Option.some(user.getKey()),
                                                    user.getValue()))).distinct()
                                                                      .map(part -> refusal(Fault.NOT_ALWAYS_THERE,
                                                                                           line(group),
                                                                                           name
                                                                                          + " compares " + part
                                                                                          + ", which may be missing; say `- when: " + part
                                                                                          + " is present`"));
    }

    private Stream<String> inInvariant(List<Node> group, String name, Option<Step> user, List<Step> around) {
        var scope = value(group, "for").collect(Collectors.joining(" "));
        var when = value(group, "when").flatMap(Ways::parts).toList();
        var must = value(group, "must hold").flatMap(Ways::parts).toList();
        var also = Stream.concat(when.stream(),
                                 must.stream().filter(part -> THERE.matcher(part).matches())).toList();

        return Stream.concat(when.stream(),
                             must.stream())
                     .flatMap(LeftOut::compared)
                     .filter(path -> !scope.matches(".*\\b" + Node.rootOf(path) + "\\b.*") || path.contains("."))
                     .flatMap(path -> compared(path, around))
                     .distinct()
                     .filter(part -> !isDemanded(part,
                                                 other -> user.filter(step -> isCheckedBy(step, other))
                                                              .isPresent()))
                     .filter(part -> mayLack(part, user, around, also));
    }

    /// Every step that needs the invariant, with the steps whose facts it can use.
    private static Stream<Map.Entry<Step, List<Step>>> users(String invariant, List<Step> steps, List<Step> around) {
        return steps.stream()
                    .flatMap(step -> Stream.concat(isCheckedBy(step, invariant)
                                                   ? Stream.of(Map.entry(step, around))
                                                   : Stream.empty(),
                                                   step.action() instanceof Action.ForEach each
                                                   ? users(invariant,
                                                           each.steps().steps(),
                                                           Stream.concat(around.stream(),
                                                                         each.steps().steps().stream())
                                                                 .toList())
                                                   : Stream.empty()));
    }

    private static int line(List<Node> group) {
        return group.stream()
                    .mapToInt(Node::line)
                    .findFirst()
                    .orElse(0);
    }

    // ---- what is meant by a path
    /// The fact itself, if the input may leave it out or steps give it, and the parts of it that may be missing. What some items
    /// of a list lack is refused by itself.
    private Stream<String> compared(String path, List<Step> around) {
        return Stream.concat(whole(path, around),
                             names.mayMiss(path).stream().filter(part -> !part.inItem()).map(Names.MayMiss::path));
    }

    private Stream<String> whole(String path, List<Step> around) {
        var fact = Node.rootOf(path);
        boolean isFromSteps = !draft.known().given().contains(fact) && around.stream()
                                                                             .anyMatch(step -> step.gives()
                                                                                                   .contains(fact));

        return absent.contains(fact) || isFromSteps
               ? Stream.of(fact)
               : Stream.empty();
    }

    private Stream<String> parts(String path) {
        return names.mayMiss(path)
                    .stream()
                    .map(Names.MayMiss::path);
    }

    /// The fields that must be there for what a step does. Whoever takes a whole record knows what may be missing in it.
    private Stream<String> used(Action action) {
        return switch (action) {
            case Action.Calls _ -> leaves(action).flatMap(LeftOut::taken);
            case Action.Applies(var rule) -> roots.stream().flatMap(root -> root.all("Rule")).filter(node -> node.name()
                                                                                                                 .equals(rule.name())).flatMap(node -> asked(node,
                                                                                                                                                             rule));
            case Action.Runs _, Action.ForEach _ -> Stream.empty();
        };
    }

    private Stream<Node> leaves(Action action) {
        return action instanceof Action.Calls(var call)
               ? roots.stream()
                      .flatMap(root -> root.all("Leaf"))
                      .filter(leaf -> Declared.callName(leaf).equals(call.name()))
               : Stream.empty();
    }

    private static Stream<String> taken(Node leaf) {
        var spared = Declared.canDoWithout(leaf);

        return Keys.keys(leaf.children(),
                         "LeafKey")
                   .list("takes")
                   .filter(path -> !spared.contains(path) && !spared.contains(Node.rootOf(path)));
    }

    /// What keeps the call from happening twice, apart from what it cannot do without anyway.
    private static Stream<String> once(Node leaf) {
        var taken = taken(leaf).collect(Collectors.toSet());

        return Keys.keys(leaf.children(),
                         "LeafKey")
                   .list("at most once per")
                   .filter(path -> !taken.contains(path));
    }

    /// The facts and fields of which a condition says something other than whether they are there.
    private static Stream<String> compared(String condition) {
        return Ways.parts(condition)
                   .map(part -> TEXT.matcher(part).replaceAll(""))
                   .filter(part -> !ASKED.matcher(part).matches())
                   .flatMap(part -> PATH.matcher(part).results())
                   .map(MatchResult::group);
    }

    /// What is asked of a whole list is refused by itself.
    private static Stream<String> asked(Node node, Rule rule) {
        return Stream.of(node.all("Formula")
                             .flatMap(formula -> formula.all("Path"))
                             .filter(path -> !path.parent()
                                                  .kind()
                                                  .equals("Agg"))
                             .map(Node::text),
                         node.all("Table").flatMap(table -> Rules.rows(table)
                                                                 .stream()
                                                                 .limit(1)
                                                                 .flatMap(List::stream)),
                         Keys.keys(node.children(),
                                   "RuleKey").text("chosen by").stream())
                     .flatMap(paths -> paths)
                     .filter(path -> !rule.gives()
                                          .contains(Node.rootOf(path)));
    }

    // ---- what an invariant demands
    /// One without `when` holds always. If it fails with a failure, only a step that asks for it can rely on it. The same goes for
    /// a fact that a step gives: saying that it is there does not make the step run.
    private boolean isDemanded(String part, Predicate<String> isChecked) {
        return Supplied.invariants(roots)
                       .filter(group -> isAlways(group)
                                        && (part.contains(".") && !isAFailure(group) || group.stream()
                                                                                             .limit(1)
                                                                                             .map(Node::text)
                                                                                             .anyMatch(isChecked)))
                       .flatMap(group -> value(group, "must hold"))
                       .flatMap(text -> Stream.of(text.split(" and ")))
                       .map(text -> THERE.matcher(text.strip()))
                       .anyMatch(there -> there.matches() && there.group(1)
                                                                  .equals(part));
    }

    private static boolean isAlways(List<Node> group) {
        return value(group, "when").findAny()
                    .isEmpty();
    }

    private static boolean isAFailure(List<Node> group) {
        return value(group, "else").anyMatch(text -> text.startsWith("fails with"));
    }

    private static Stream<String> value(List<Node> group, String key) {
        return Supplied.pairs(group)
                       .filter(pair -> pair.key()
                                           .equals(key))
                       .map(Node.Pair::value);
    }

    private Refusal refusal(Fault fault, int line, String text) {
        return Refusal.refusal(fault, file, line, text);
    }
}
