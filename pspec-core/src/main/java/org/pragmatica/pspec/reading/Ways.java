package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeSet;
import java.util.function.Predicate;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Step;


/// The ways a process can go, as far as they decide whether a fact is there when a step runs. A way has an answer to every
/// question that the conditions ask, and says which of the `optional` input is there. Whether a fact that a step gives is there is no question: it follows from the others.
record Ways(List<Step> steps, Names names, Set<String> optional) {
    private static final int MOST = 4096;
    private static final Set<String> THERE = Set.of("present", "missing");
    private static final Pattern AND = Pattern.compile(" and (?=(?:[^`]*`[^`]*`)*[^`]*$)");
    private static final Pattern IS = Pattern.compile("([\\w.]+) is (not )?([^`]+)");
    private static final String OTHER = "";

    enum Kind {
        CASE,
        THERE,
        HOLDS,
        FAILS
    }

    record Question(Kind kind, String about) {
        static Question question(Kind kind, String about) {
            return new Question(kind, about);
        }
    }

    /// One part of a condition: the answers with which it holds.
    private record Test(Question question, boolean negated, List<String> answers) {
        static Test test(Question question, boolean negated, List<String> answers) {
            return new Test(question, negated, answers);
        }

        boolean holds(String answer) {
            return negated != answers.contains(answer);
        }
    }

    /// `steps` are those whose facts can be used: the steps inside a `For each`, and those outside.
    static Ways ways(List<Step> steps, Names names, Set<String> optional) {
        return new Ways(steps, names, optional);
    }

    /// The answer that is enough to leave `fact` out when `user` runs, in words; nothing when no single one is.
    Option<String> missing(String fact, Option<Step> user) {
        var asked = new HashMap<Question, Set<String>>();

        user.onPresent(step -> askWhen(step, asked, new HashSet<>()));
        askGivers(fact, asked, new HashSet<>());
        var answers = asked.entrySet()
                           .stream()
                           .collect(Collectors.toMap(Map.Entry::getKey,
                                                     entry -> answers(entry.getKey(),
                                                                      entry.getValue())));

        return isTooMany(answers)
               ? Option.none()
               : missing(fact, user, answers, all(answers));
    }

    /// Whether `user` may run on some way without `fact`, which can also be a part of one that a record may leave out. That a step
    /// asks for it, or runs only after one that asked, is enough. `also` are other conditions that hold then. With too many ways
    /// to look at, only what is asked right here counts.
    boolean mayLack(String fact, Option<Step> user, List<String> also) {
        if (givers(fact).anyMatch(Ways::isSure)) {
            return false;
        }

        var hold = also.stream().map(Ways::test).toList();
        var asked = new HashMap<Question, Set<String>>();
        var seen = new HashSet<String>();

        user.onPresent(step -> askWhen(step, asked, seen));
        hold.forEach(test -> ask(test, asked, seen));
        askGivers(fact, asked, seen);
        var answers = asked.entrySet()
                           .stream()
                           .collect(Collectors.toMap(Map.Entry::getKey,
                                                     entry -> answers(entry.getKey(),
                                                                      entry.getValue())));

        return isTooMany(answers)
               ? Stream.concat(user.stream().flatMap(Ways::tests),
                               hold.stream())
                       .noneMatch(test -> isThere(test, fact))
               : all(answers).stream()
                    .filter(way -> hold.stream()
                                       .allMatch(test -> test.holds(answer(test.question(),
                                                                           way,
                                                                           Set.of()))))
                    .filter(way -> user.filter(step -> !runs(step,
                                                             way,
                                                             Set.of()))
                                       .isEmpty())
                    .anyMatch(way -> isPart(fact)
                                     ? !"present".equals(way.get(Question.question(Kind.THERE, fact)))
                                     : !isGiven(fact,
                                                way,
                                                Set.of()));
    }

    private static boolean isSure(Step step) {
        return step.when()
                   .isEmpty()
               && !step.fallback()
               && step.instead()
                      .isEmpty();
    }

    /// The conditions that a text joins with `and`.
    static Stream<String> parts(String text) {
        return AND.splitAsStream(text).map(String::strip);
    }

    private static boolean isThere(Test test, String part) {
        return test.question()
                   .equals(Question.question(Kind.THERE, part)) && !test.holds("missing");
    }

    private static boolean isTooMany(Map<Question, List<String>> answers) {
        return answers.values()
                      .stream()
                      .mapToLong(List::size)
                      .reduce(1,
                              (all, more) -> Math.min(MOST + 1L, all * more)) > MOST;
    }

    private Option<String> missing(String fact,
                                   Option<Step> user,
                                   Map<Question, List<String>> answers,
                                   List<Map<Question, String>> ways) {
        Predicate<Map<Question, String>> runs = way -> user.filter(step -> !runs(step,
                                                                                 way,
                                                                                 Set.of()))
                                                           .isEmpty();
        Predicate<Map<Question, String>> lacks = way -> !isGiven(fact, way, Set.of());

        if (ways.stream().anyMatch(runs) && ways.stream().filter(runs).allMatch(lacks)) {
            return Option.some("whenever it runs");
        }

        return Option.from(answers.entrySet()
                                  .stream()
                                  .flatMap(entry -> entry.getValue()
                                                         .stream()
                                                         .filter(answer -> ways.stream()
                                                                               .filter(way -> way.get(entry.getKey())
                                                                                                 .equals(answer))
                                                                               .allMatch(runs.and(lacks)))
                                                         .map(answer -> words(entry.getKey(),
                                                                              answer,
                                                                              entry.getValue())))
                                  .sorted()
                                  .findFirst());
    }

    // ---- what decides
    private void askWhen(Step step, Map<Question, Set<String>> asked, Set<String> seen) {
        if (!seen.add("runs " + step.name())) {
            return;
        }

        triedBefore(step).forEach(first -> askGiving(first, asked, seen));
        tests(step).forEach(test -> ask(test, asked, seen));
    }

    private void askGiving(Step step, Map<Question, Set<String>> asked, Set<String> seen) {
        askWhen(step, asked, seen);
        step.instead().onPresent(_ -> asked.put(Question.question(Kind.FAILS, step.name()),
                                                Set.of("yes", "no")));
    }

    private void askGivers(String fact, Map<Question, Set<String>> asked, Set<String> seen) {
        if (isPart(fact)) {
            asked.put(Question.question(Kind.THERE, fact), Set.of());
            askGivers(Node.rootOf(fact), asked, seen);

            return;
        }

        if (optional.contains(fact)) {
            asked.put(Question.question(Kind.THERE, fact), Set.of());
        }

        givers(fact).forEach(step -> askGiving(step, asked, seen));
    }

    private void ask(Test test, Map<Question, Set<String>> asked, Set<String> seen) {
        if (isWorkedOut(test.question())) {
            askGivers(asked(test.question()), asked, seen);
        } else {
            asked.merge(test.question(),
                        Set.copyOf(test.answers()),
                        Ways::both);
        }
    }

    private static Set<String> both(Set<String> some, Set<String> others) {
        return Stream.concat(some.stream(),
                             others.stream())
                     .collect(Collectors.toCollection(TreeSet::new));
    }

    private boolean isWorkedOut(Question question) {
        return question.kind() == Kind.THERE && (isPart(question.about()) || givers(Node.rootOf(question.about())).findAny()
                                                                                   .isPresent());
    }

    /// A part of a record that may be missing although the record is there.
    private boolean isPart(String path) {
        return path.contains(".") && names.isOptional(path);
    }

    private String asked(Question question) {
        return isPart(question.about())
               ? question.about()
               : Node.rootOf(question.about());
    }

    /// The answers that are asked for, and one that stands for all the others there are.
    private List<String> answers(Question question, Set<String> named) {
        return switch (question.kind()) {
            case THERE -> List.of("present", "missing");
            case HOLDS, FAILS -> List.of("yes", "no");
            case CASE -> Stream.concat(named.stream(),
                                       others(question.about(), named).stream()).toList();
        };
    }

    private Option<String> others(String fact, Set<String> named) {
        var cases = cases(fact);

        return cases.isEmpty()
               ? Option.some(OTHER)
               : Option.from(cases.stream().filter(name -> !named.contains(name)).findFirst());
    }

    private List<String> cases(String fact) {
        return Option.option(names.types().get(fact))
                     .filter("yes or no"::equals)
                     .isPresent()
               ? List.of("yes", "no")
               : names.cases(fact);
    }

    private static List<Map<Question, String>> all(Map<Question, List<String>> answers) {
        var ways = List.of(Map.<Question, String> of());

        for (var entry : answers.entrySet()) {
            ways = ways.stream()
                       .flatMap(way -> entry.getValue()
                                            .stream()
                                            .map(answer -> with(way,
                                                                entry.getKey(),
                                                                answer)))
                       .toList();
        }

        return ways;
    }

    private static Map<Question, String> with(Map<Question, String> way, Question question, String answer) {
        var more = new HashMap<>(way);

        more.put(question, answer);

        return Map.copyOf(more);
    }

    // ---- on one way
    /// `open` has the steps whose running is being decided: no step waits for itself.
    private boolean runs(Step step, Map<Question, String> way, Set<String> open) {
        if (open.contains(step.name())) {
            return false;
        }

        var more = Stream.concat(open.stream(),
                                 Stream.of(step.name())).collect(Collectors.toSet());

        return step.fallback()
               ? triedBefore(step).anyMatch(first -> runs(first, way, more) && fails(first, way))
               : tests(step).allMatch(test -> test.holds(answer(test.question(), way, more)));
    }

    private String answer(Question question, Map<Question, String> way, Set<String> open) {
        if (!isWorkedOut(question)) {
            return way.get(question);
        }

        return isGiven(asked(question), way, open)
               ? "present"
               : "missing";
    }

    private boolean isGiven(String fact, Map<Question, String> way, Set<String> open) {
        if (isPart(fact)) {
            var record = Node.rootOf(fact);

            return "present".equals(way.get(Question.question(Kind.THERE, fact)))
                   && (isGiven(record, way, open) || !optional.contains(record) && givers(record).findAny()
                                                                                         .isEmpty());
        }

        return "present".equals(way.get(Question.question(Kind.THERE, fact))) || givers(fact).anyMatch(step -> runs(step,
                                                                                                                    way,
                                                                                                                    open) && !fails(step,
                                                                                                                                    way));
    }

    /// A step that fails with nothing tried instead ends the process, so nobody misses what it gives.
    private static boolean fails(Step step, Map<Question, String> way) {
        return step.instead()
                   .isPresent() && way.get(Question.question(Kind.FAILS,
                                                             step.name()))
                                      .equals("yes");
    }

    private Stream<Step> givers(String fact) {
        return steps.stream()
                    .filter(step -> step.gives()
                                        .contains(fact));
    }

    private Stream<Step> triedBefore(Step fallback) {
        return steps.stream()
                    .filter(step -> fallback.fallback() && step.instead()
                                                               .filter(fallback.name()::equals)
                                                               .isPresent());
    }

    // ---- conditions
    private static Stream<Test> tests(Step step) {
        return step.when()
                   .stream()
                   .map(Condition::text)
                   .flatMap(Ways::parts)
                   .map(Ways::test);
    }

    private static Test test(String text) {
        var is = IS.matcher(text);

        if (!is.matches()) {
            return Test.test(Question.question(Kind.HOLDS, text), false, List.of("yes"));
        }

        var answers = Stream.of(is.group(3).split(" or ")).map(String::strip).toList();

        return Test.test(Question.question(THERE.containsAll(answers)
                                           ? Kind.THERE
                                           : Kind.CASE,
                                           is.group(1)),
                         is.group(2) != null,
                         answers);
    }

    private static String words(Question question, String answer, List<String> answers) {
        return switch (question.kind()) {
            case HOLDS -> "when " + question.about() + (answer.equals("yes")
                                                        ? " holds"
                                                        : " does not hold");
            case FAILS -> "when step " + question.about() + (answer.equals("yes")
                                                             ? " fails"
                                                             : " does not fail");
            case THERE -> "when " + question.about() + " is " + answer;
            case CASE -> "when " + question.about() + (answer.equals(OTHER)
                                                       ? " is not " + answers.stream().filter(name -> !name.equals(OTHER)).collect(Collectors.joining(" or "))
                                                       : " is " + answer);
        };
    }
}
