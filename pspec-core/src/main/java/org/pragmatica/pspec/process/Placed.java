package org.pragmatica.pspec.process;

import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Step;


/// A step, and the `For each` it stands in.
public record Placed(Step step, Option<Step> loop) {
    public static Placed placed(Step step, Option<Step> loop) {
        return new Placed(step, loop);
    }

    /// The steps of an order; a `For each` is not one of them, but its steps are.
    public static Stream<Placed> all(Order order) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step.action() instanceof Action.ForEach each
                                     ? each.steps()
                                           .steps()
                                           .stream()
                                           .map(inner -> placed(inner,
                                                                Option.some(step)))
                                     : Stream.of(placed(step,
                                                        Option.none())));
    }

    public Option<Action.ForEach> each() {
        return loop.flatMap(step -> step.action() instanceof Action.ForEach each
                                    ? Option.some(each)
                                    : Option.none());
    }
}
