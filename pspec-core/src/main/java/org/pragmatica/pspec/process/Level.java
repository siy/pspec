package org.pragmatica.pspec.process;

import java.util.Set;
import java.util.function.UnaryOperator;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Step;


/// What the names of one specification, or of the steps of one `For each`, are called among all steps that are undone
/// together. `replaced` is for facts that a change uses up or puts back: there an item stands for the list it is in.
record Level(UnaryOperator<String> names,
             UnaryOperator<String> facts,
             UnaryOperator<String> replaced,
             UnaryOperator<String> calls) {
    static final Level PLAIN = new Level(UnaryOperator.identity(),
                                         UnaryOperator.identity(),
                                         UnaryOperator.identity(),
                                         UnaryOperator.identity());

    static Level level(UnaryOperator<String> names,
                       UnaryOperator<String> facts,
                       UnaryOperator<String> replaced,
                       UnaryOperator<String> calls) {
        return new Level(names, facts, replaced, calls);
    }

    /// `around` is the condition under which all steps of this level run. What the step does is left as it is written
    /// for a specification that it runs in turn, which is opened by its own names.
    Step renamed(Step step, Option<Condition> around) {
        return Step.step(names.apply(step.name()),
                         step.call().map(call -> (Action) Action.Calls.calls(renamed(call))).or(step.action()),
                         all(step.uses(), facts),
                         all(step.gives(), facts),
                         step.failures(),
                         conditions(step, around),
                         step.fallback(),
                         step.instead().map(names::apply),
                         step.onlyFor(),
                         step.checks());
    }

    private Option<Condition> conditions(Step step, Option<Condition> around) {
        var own = step.when().map(when -> when.renamed(facts));

        return own.map(when -> around.map(when::and)
                                     .or(when))
                  .orElse(around);
    }

    Call renamed(Call call) {
        return Call.call(calls.apply(call.name()),
                         all(call.takes(), facts),
                         call.gives().map(facts::apply),
                         call.failures(),
                         call.changes(),
                         renamed(call.inverse()),
                         all(call.replaces(), replaced),
                         all(call.restores(), replaced));
    }

    private Inverse renamed(Inverse inverse) {
        return switch (inverse) {
            case Inverse.By(String call) -> Inverse.By.by(calls.apply(call));
            case Inverse.OfTransaction(String transaction, String call) -> Inverse.OfTransaction.ofTransaction(names.apply(transaction),
                                                                                                               calls.apply(call));
            case Inverse.Absent absent -> absent;
        };
    }

    static Set<String> all(Set<String> some, UnaryOperator<String> name) {
        return some.stream()
                   .map(name)
                   .collect(Collectors.toUnmodifiableSet());
    }

    static Set<String> both(Set<String> some, Set<String> others) {
        return Stream.concat(some.stream(),
                             others.stream())
                     .collect(Collectors.toUnmodifiableSet());
    }
}
