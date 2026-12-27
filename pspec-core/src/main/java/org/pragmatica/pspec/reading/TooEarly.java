package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.process.Scope;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// A step that cannot be undone waits for every step that can still fail. Otherwise the process fails, and what it did stays,
/// only because somebody forgot to say which comes first.
record TooEarly(String file, Draft draft, Process process) {
    private static final String COLLECT = "collect what is given for each item there (`, collected as <Name>`)";

    /// `loop` is the step that does the `For each` in which `step` stands, and `order` has what stands beside it there.
    private record Failing(Step step, Option<Step> loop, Order order, List<String> early) {
        static Failing failing(Step step, Option<Step> loop, Order order, List<String> early) {
            return new Failing(step, loop, order, early);
        }

        boolean isBefore(Failing other) {
            return order == other.order && order.isBefore(step, other.step);
        }

        boolean isBesideInEach(String name) {
            return loop.isPresent() && order.find(name)
                                            .isPresent();
        }
    }

    static TooEarly tooEarly(String file, Draft draft, Process process) {
        return new TooEarly(file, draft, process);
    }

    Stream<Refusal> refusals() {
        var failing = failing(process.order(), Option.none(), Scope.scope(process)).toList();

        return failing.stream()
                      .flatMap(one -> one.early()
                                         .stream())
                      .distinct()
                      .map(early -> refusal(early,
                                            last(failing.stream().filter(one -> one.early()
                                                                                   .contains(early)).toList())));
    }

    private static Stream<Failing> failing(Order order, Option<Step> loop, Scope scope) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step.action() instanceof Action.ForEach inside
                                     ? failing(inside.steps(),
                                               Option.some(step),
                                               scope.inside(step, inside))
                                     : Stream.of(step)
                                             .filter(Step::canFailProcess)
                                             .map(one -> Failing.failing(one,
                                                                         loop,
                                                                         order,
                                                                         scope.tooEarly(one))));
    }

    /// Who waits for the last one waits for those before it too.
    private static List<Failing> last(List<Failing> all) {
        return all.stream()
                  .filter(one -> all.stream()
                                    .noneMatch(one::isBefore))
                  .toList();
    }

    private Refusal refusal(String early, List<Failing> failing) {
        return Refusal.refusal(Fault.TOO_EARLY,
                               file,
                               draft.line(early),
                               "step " + early
                              + " cannot be undone, and may be done before it is known whether " + failing.stream()
                                                                                                          .map(one -> "step " + one.step()
                                                                                                                                   .name() + (one.isBesideInEach(early)
                                                                                                                                              ? " fails for another item"
                                                                                                                                              : " fails"))
                                                                                                          .collect(Collectors.joining(", or "))
                              + "; " + failing.stream()
                                              .map(one -> advice(early, one))
                                              .distinct()
                                              .collect(Collectors.joining(", and ")));
    }

    private static boolean collectsNothing(Failing failing) {
        return failing.loop()
                      .filter(loop -> loop.gives()
                                          .isEmpty())
                      .isPresent();
    }

    private static String advice(String early, Failing failing) {
        if (failing.isBesideInEach(early)) {
            return collectsNothing(failing)
                   ? COLLECT + ", and do this one in a `For each` of its own that needs `<Name>`"
                   : "do it in a `For each` of its own, over what this one collects";
        }

        if (collectsNothing(failing)) {
            return COLLECT + ", and let this one wait with `- needs: <Name>`";
        }

        return Option.from(failing.loop().or(failing.step()).gives().stream().sorted().findFirst()).fold(() -> "let step " + failing.step()
                                                                                                                                    .name()
                                                                                                              + " give a fact that " + early
                                                                                                              + " needs",
                                                                                                         fact -> waiting(fact,
                                                                                                                         failing));
    }

    /// What is given only under a condition can be missing, and then only a call that says so can wait for it.
    private static String waiting(String fact, Failing failing) {
        return failing.loop()
                      .or(failing.step())
                      .when()
                      .isPresent()
               ? "let its call take " + fact + " and say `can do without: " + fact + "`"
               : "let it wait with `- needs: " + fact + "`";
    }
}
