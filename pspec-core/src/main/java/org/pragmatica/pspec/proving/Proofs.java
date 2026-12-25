package org.pragmatica.pspec.proving;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Model;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.proving.Finding.Verdict;


/// Asks a solver whether the invariants of a specification follow from its rules.
///
/// Taken for granted are the checks of the input, every invariant that refuses what breaks it, and every one that is only
/// about what calls give: that is for their tests. To be proved is every invariant about what a rule works out.
public record Proofs(Known known, Solver solver) {
    static final int BOUND = 3;
    private static final String LIMIT = "(set-option :timeout 10000)\n";

    private static final Set<String> COUNTING = Set.of("count of", "sum of", "min of", "max of", "any of", "all of");

    private static final Set<String> EXTREMES = Set.of("min of", "max of");
    private static final Set<Verdict> CASES = Set.of(Verdict.BROKEN, Verdict.MAY_BREAK);
    private static final String CHECK = "(check-sat)\n";

    public static Proofs proofs(Spec spec, Solver solver) {
        return new Proofs(Known.known(Model.model(spec)),
                          solver);
    }

    public Result<List<Finding>> findings() {
        return invariants().reduce(Result.success(List.<Finding> of()),
                                   (found, invariant) -> found.flatMap(before -> finding(invariant).map(next -> Stream.concat(before.stream(),
                                                                                                                              Stream.of(next))
                                                                                                                      .toList())),
                                   (first, _) -> first);
    }

    private Stream<Fields> invariants() {
        return Known.each(known.model(), "invariants");
    }

    private static String name(Fields invariant) {
        return invariant.text("name")
                        .or("");
    }

    private static boolean refuses(Fields invariant) {
        return invariant.get("else")
                        .isPresent();
    }

    /// A rule decides whether it holds: by what must hold, or by when. In `when: ClaimTotals.lines > 10`, `must hold:
    /// ApprovalRoute is manager` it is the call giving the route that has to see to it.
    private boolean isWorkedOut(Fields invariant) {
        var must = mentioned(invariant, "mustHold");

        return must.stream()
                   .anyMatch(known::isWorkedOut) || mentioned(invariant, "when").stream()
                                                             .anyMatch(known::isWorkedOut) && must.stream()
                                                                                                  .noneMatch(known::isCalled);
    }

    private static List<String> mentioned(Fields invariant, String key) {
        return invariant.get(key)
                        .stream()
                        .flatMap(Known::mentioned)
                        .toList();
    }

    // ---- one invariant
    /// What follows without counting anything over a list follows for lists of any length, so that is tried first. A case
    /// with one item is easier to read than one with three, so short lists come before long ones.
    private Result<Finding> finding(Fields invariant) {
        return finding(invariant, Encoding.encoding(known, BOUND, false), false).flatMap(finding -> finding.verdict() == Verdict.PROVED
                                                                                                    ? Result.success(finding)
                                                                                                    : withLists(invariant));
    }

    /// A case in which every list has an item is a case for certain, so those come first. But nothing is proved by them.
    private Result<Finding> withLists(Fields invariant) {
        return operators(known.model()).noneMatch(EXTREMES::contains)
               ? upTo(invariant, 1, false)
               : upTo(invariant, 1, true).flatMap(finding -> CASES.contains(finding.verdict())
                                                             ? Result.success(finding)
                                                             : upTo(invariant, 1, false));
    }

    private Result<Finding> upTo(Fields invariant, int items, boolean isFilled) {
        var encoding = Encoding.encoding(known, items, isFilled);

        return finding(invariant, encoding, true).flatMap(finding -> items == BOUND || CASES.contains(finding.verdict())
                                                                     ? Result.success(finding)
                                                                     : upTo(invariant, items + 1, isFilled));
    }

    private Result<Finding> finding(Fields invariant, Encoding encoding, boolean withLists) {
        var item = item(invariant);
        var there = there(invariant, encoding, 0);
        var when = encoding.all(tests(invariant, "when"), item);
        var must = encoding.all(tests(invariant, "mustHold"), item);

        if (there.isEmpty() || when.isEmpty() || must.isEmpty()) {
            return Result.success(unknown(invariant, encoding));
        }

        var shown = List.copyOf(encoding.facts().keySet());
        var taken = assume(invariant, encoding, withLists);
        var asked = Term.all(Stream.of(there, when)
                                   .flatMap(Option::stream)
                                   .filter(test -> !test.equals("true"))
                                   .toList());
        var question = LIMIT + encoding.text() + CHECK + Term.apply("assert", asked)
                     + "\n" + CHECK + Term.apply("assert",
                                                 Term.apply("not", must.or("true")))
                     + "\n" + CHECK + (shown.isEmpty()
                                       ? ""
                                       : Term.apply("get-value", "(" + String.join(" ", shown) + ")"));

        return solver.answer(question)
                     .map(answer -> read(invariant, encoding, taken, answer));
    }

    private static List<Fields> tests(Fields invariant, String key) {
        return Known.each(invariant, key).toList();
    }

    private static Option<Integer> item(Fields invariant) {
        return Known.part(invariant, "for")
                    .flatMap(scope -> scope.text("each"))
                    .map(_ -> 0);
    }

    /// Nothing for groups of items, which are not looked at.
    private static Option<String> there(Fields invariant, Encoding encoding, int item) {
        var scope = Known.part(invariant, "for").or(Fields.NONE);

        return scope.text("groupsOf")
                    .isPresent()
               ? Option.none()
               : scope.text("of")
                      .fold(() -> Option.some("true"),
                            list -> encoding.isThere(list, item));
    }

    private static Finding unknown(Fields invariant, Encoding encoding) {
        return Finding.finding(name(invariant),
                               Verdict.UNKNOWN,
                               List.of("not looked at: " + (encoding.gaps()
                                                                    .isEmpty()
                                                            ? "groups of items"
                                                            : String.join(", ", encoding.gaps()))));
    }

    // ---- what is taken for granted
    /// The other invariants that say something about the same facts, and in turn about theirs. The names of those that were
    /// taken.
    private List<String> assume(Fields goal, Encoding encoding, boolean withLists) {
        var left = invariants().filter(other -> !name(other).equals(name(goal)))
                             .filter(other -> refuses(other) || !isWorkedOut(other))
                             .filter(other -> withLists || !counts(other))
                             .collect(Collectors.toCollection(ArrayList::new));
        var taken = new ArrayList<String>();
        boolean grows = true;

        while (grows) {
            var facts = roots(encoding);
            var next = left.stream()
                           .filter(other -> Known.mentioned(other)
                                                 .flatMap(this::meant)
                                                 .anyMatch(facts::contains))
                           .toList();

            next.forEach(other -> take(other, encoding));
            next.stream().map(Proofs::name).forEach(taken::add);
            left.removeAll(next);
            grows = !next.isEmpty();
        }

        input(encoding);

        return taken;
    }

    private static boolean counts(Fields invariant) {
        return invariant.fields()
                        .stream()
                        .map(Value.Field::value)
                        .flatMap(Proofs::operators)
                        .anyMatch(COUNTING::contains);
    }

    private static Stream<String> operators(Value value) {
        return switch (value) {
            case Value.Items(List<Value> items) -> items.stream().flatMap(Proofs::operators);
            case Fields fields -> Stream.concat(fields.text("op").stream(),
                                                fields.fields().stream().flatMap(field -> operators(field.value())));
            default -> Stream.empty();
        };
    }

    private static void take(Fields other, Encoding encoding) {
        var each = item(other);

        IntStream.range(0,
                        each.isPresent()
                        ? encoding.bound()
                        : 1)
                 .forEach(i -> {
                              var item = each.map(_ -> i);
                              var there = there(other, encoding, i);
                              var when = encoding.all(tests(other, "when"),
                                                      item);
                              var must = encoding.all(tests(other, "mustHold"),
                                                      item);

                              if (there.isPresent()
                                  && when.isPresent()
                                  && must.isPresent()) {
                                  encoding.state(Term.apply("=>",
                                                            Term.all(Stream.of(there, when)
                                                                           .flatMap(Option::stream)
                                                                           .toList()),
                                                            must.or("true")));
                              } else {
                                  encoding.gaps()
                                          .add(name(other));
                              }
                          });
    }

    private static Set<String> roots(Encoding encoding) {
        return encoding.facts()
                       .values()
                       .stream()
                       .map(Encoding.Shown::path)
                       .map(path -> Known.rootOf(path.replace(" is present", "")))
                       .collect(Collectors.toCollection(HashSet::new));
    }

    /// A list says something about its items.
    private Stream<String> meant(String path) {
        var root = Known.rootOf(path);

        return Stream.concat(Stream.of(root),
                             Option.option(known.facts().get(root)).flatMap(fact -> fact.text("of")).stream());
    }

    /// The limits of numbers in the input, for the facts that are there by now.
    private void input(Encoding encoding) {
        var input = Known.part(known.model(), "input").or(Fields.NONE);
        var facts = encoding.facts().values().stream().map(Encoding.Shown::path).collect(Collectors.toSet());

        Stream.concat(Known.each(input, "fields"),
                      Known.each(input, "each").flatMap(each -> Known.each(each, "fields")))
              .forEach(field -> field.text("becomes")
                                     .filter(facts::contains)
                                     .onPresent(path -> Known.each(field, "checks").forEach(check -> limit(path,
                                                                                                           check,
                                                                                                           encoding))));
        items(input, encoding);
    }

    /// `at least one`, for a list.
    private void items(Fields input, Encoding encoding) {
        Known.each(input, "fields").forEach(field -> field.text("becomes")
                                                          .filter(known::isList)
                                                          .onPresent(list -> Known.each(field, "checks")
                                                                                  .filter(check -> check.text("check")
                                                                                                        .equals(Option.some("at least")))
                                                                                  .flatMap(check -> Known.part(check,
                                                                                                               "value")
                                                                                                         .flatMap(value -> value.text("number"))
                                                                                                         .stream())
                                                                                  .forEach(number -> encoding.hasAtLeast(list,
                                                                                                                         Integer.parseInt(number)))));
    }

    private void limit(String path, Fields check, Encoding encoding) {
        if (known.isList(path)) {
            return;
        }

        var operator = switch (check.text("check").or("")) {
            case "at least" -> ">=";
            case "at most" -> "<=";
            default -> "";
        };
        var limit = Known.part(check, "value").filter(value -> !value.text("unit")
                                                                     .equals(Option.some("characters")));

        if (operator.isEmpty()) {
            return;
        }

        limit.map(value -> Fields.one("op", operator).with("args",
                                                           Value.Items.items(List.of(Fields.one("fact", path),
                                                                                     value))))
             .onPresent(test -> IntStream.range(0,
                                                known.itemOf(path).isPresent()
                                                ? encoding.bound()
                                                : 1)
                                         .forEach(i -> encoding.all(List.of(test),
                                                                    known.itemOf(path).map(_ -> i))
                                                               .onPresent(encoding::state)));
    }

    // ---- the answer
    private Finding read(Fields invariant, Encoding encoding, List<String> taken, String answer) {
        var lines = answer.lines().map(String::strip).filter(line -> !line.isEmpty()).toList();
        var checks = lines.stream()
                          .filter(line -> line.equals("sat") || line.equals("unsat") || line.equals("unknown"))
                          .toList();

        if (checks.size() != 3) {
            return Finding.finding(name(invariant),
                                   Verdict.UNKNOWN,
                                   List.of("the solver said: " + lines.stream().findFirst().orElse("nothing")));
        }

        if (checks.get(0).equals("unsat")) {
            return Finding.finding(name(invariant),
                                   Verdict.CONTRADICTION,
                                   List.of(taken.isEmpty()
                                           ? "its rules contradict each other"
                                           : "these cannot all hold: " + String.join(", ", taken)));
        }

        if (checks.get(1).equals("unsat")) {
            return neverAsked(invariant, encoding);
        }

        return switch (checks.get(2)) {
            case "unsat" -> Finding.finding(name(invariant), held(invariant, encoding), List.of());
            case "sat" -> broken(invariant, encoding, answer);
            default -> Finding.finding(name(invariant),
                                       refuses(invariant)
                                       ? Verdict.REFUSES
                                       : Verdict.UNKNOWN,
                                       refuses(invariant)
                                       ? List.of()
                                       : List.of("the solver found no answer in time"));
        };
    }

    /// A list that is longer may be another matter.
    private Finding neverAsked(Fields invariant, Encoding encoding) {
        if (!encoding.usesLists()) {
            return Finding.finding(name(invariant), Verdict.NEVER_ASKED, List.of());
        }

        return refuses(invariant)
               ? Finding.finding(name(invariant), Verdict.REFUSES, List.of())
               : isWorkedOut(invariant)
                 ? Finding.finding(name(invariant),
                                   Verdict.UNKNOWN,
                                   List.of("its condition never holds with lists of up to " + BOUND + " items"))
                 : Finding.finding(name(invariant), Verdict.RESTS_ON_CALLS, List.of());
    }

    private Verdict held(Fields invariant, Encoding encoding) {
        if (refuses(invariant)) {
            return encoding.usesLists()
                   ? Verdict.REFUSES
                   : Verdict.NEVER_REFUSES;
        }

        return encoding.usesLists()
               ? Verdict.PROVED_FOR_FEW
               : Verdict.PROVED;
    }

    private Finding broken(Fields invariant, Encoding encoding, String answer) {
        if (refuses(invariant)) {
            return Finding.finding(name(invariant), Verdict.REFUSES, List.of());
        }

        if (!isWorkedOut(invariant)) {
            return Finding.finding(name(invariant), Verdict.RESTS_ON_CALLS, List.of());
        }

        var found = Example.example(encoding).lines(answer);

        return encoding.gaps()
                       .isEmpty()
               ? Finding.finding(name(invariant), Verdict.BROKEN, found)
               : Finding.finding(name(invariant),
                                 Verdict.MAY_BREAK,
                                 Stream.concat(Stream.of("unless this rules it out: " + String.join(", ",
                                                                                                    encoding.gaps())),
                                               found.stream())
                                       .toList());
    }
}
