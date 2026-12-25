package org.pragmatica.pspec.reading;

import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Text;


/// Where the results of one process lead from one state: every result must lead to one state and not to two. `conditions`
/// has what each transition asks, and `answers` has all that a fact or field can be.
record Results(List<List<Ask>> conditions, Fn1<List<String>, String> answers) {
    static final String PRESENT = "present";
    static final String MISSING = "missing";

    /// One test, such as `Returned.condition is good`.
    record Ask(String path, boolean negated, List<String> cases) {
        static Ask ask(Fields test) {
            var path = test.items("args")
                           .stream()
                           .filter(Fields.class::isInstance)
                           .map(Fields.class::cast)
                           .flatMap(fact -> fact.text("fact")
                                                .stream())
                           .findFirst()
                           .orElse("");
            var operator = test.text("op").or("");

            return switch (operator) {
                case "is present" -> new Ask(path, true, List.of(MISSING));
                case "is missing" -> new Ask(path, false, List.of(MISSING));
                default -> new Ask(path, operator.equals("is not"), cases(test));
            };
        }

        private static List<String> cases(Fields test) {
            return test.items("cases")
                       .stream()
                       .filter(Text.class::isInstance)
                       .map(Text.class::cast)
                       .map(Text::text)
                       .toList();
        }

        /// What is missing is no case, and is not another case either. It has to be asked for.
        boolean holds(String answer) {
            return answer.equals(MISSING)
                   ? !negated && cases.contains(MISSING)
                   : negated != cases.contains(answer);
        }
    }

    static Results results(List<List<Ask>> conditions, Fn1<List<String>, String> answers) {
        return new Results(conditions, answers);
    }

    /// The first condition that no result meets.
    Option<List<Ask>> neverMet() {
        return Option.from(conditions.stream()
                                     .filter(asks -> asks.stream()
                                                         .anyMatch(ask -> isNeverMet(ask.path(),
                                                                                     asks)))
                                     .findFirst());
    }

    private boolean isNeverMet(String path, List<Ask> asks) {
        return answers.apply(path)
                      .stream()
                      .noneMatch(answer -> isMet(asks, path, answer));
    }

    /// A result that leads nowhere, or to two states at once.
    Option<String> unclear() {
        return unclear(conditions, Map.of());
    }

    private Option<String> unclear(List<List<Ask>> open, Map<String, String> known) {
        if (open.isEmpty()) {
            return Option.some("nothing says where it leads when " + words(known));
        }

        var next = open.stream()
                       .flatMap(List::stream)
                       .map(Ask::path)
                       .min((one, other) -> Integer.compare(one.length(),
                                                            other.length()));

        return Option.from(next).fold(() -> twice(open.size(), known),
                                      path -> Option.from(possible(path, known).stream()
                                                                  .flatMap(answer -> unclear(with(open, path, answer),
                                                                                             and(known, path, answer)).stream())
                                                                  .findFirst()));
    }

    private static Option<String> twice(int transitions, Map<String, String> known) {
        return transitions == 1
               ? Option.none()
               : Option.some(known.isEmpty()
                             ? "two transitions say where it leads; let each say `when`"
                             : "two transitions apply when " + words(known));
    }

    /// Nothing inside a thing that is missing is there, and what is inside a thing that is there may be.
    private List<String> possible(String path, Map<String, String> known) {
        var around = known.entrySet()
                          .stream()
                          .filter(entry -> path.startsWith(entry.getKey() + "."))
                          .map(Map.Entry::getValue)
                          .toList();

        if (around.contains(MISSING)) {
            return List.of(MISSING);
        }

        return around.isEmpty()
               ? answers.apply(path)
               : answers.apply(path)
                        .stream()
                        .filter(answer -> !answer.equals(MISSING))
                        .toList();
    }

    private static List<List<Ask>> with(List<List<Ask>> open, String path, String answer) {
        return open.stream()
                   .filter(asks -> isMet(asks, path, answer))
                   .map(asks -> asks.stream()
                                    .filter(ask -> !ask.path()
                                                       .equals(path))
                                    .toList())
                   .toList();
    }

    private static boolean isMet(List<Ask> asks, String path, String answer) {
        return asks.stream()
                   .filter(ask -> ask.path()
                                     .equals(path))
                   .allMatch(ask -> ask.holds(answer));
    }

    private static Map<String, String> and(Map<String, String> known, String path, String answer) {
        var all = new LinkedHashMap<>(known);

        all.put(path, answer);

        return all;
    }

    private static String words(Map<String, String> known) {
        return known.entrySet()
                    .stream()
                    .map(entry -> entry.getKey() + " is " + entry.getValue())
                    .collect(Collectors.joining(" and ", "`", "`"));
    }
}
