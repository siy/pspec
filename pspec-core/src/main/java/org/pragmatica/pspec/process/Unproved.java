package org.pragmatica.pspec.process;

import java.util.List;
import java.util.stream.Stream;

import org.pragmatica.pspec.model.Action;


/// What is accepted although the proofs in `semantics/` do not say that the undo shown for it is right.
public interface Unproved {
    static List<String> notes(Process process) {
        return notesIn(process).distinct()
                      .toList();
    }

    private static Stream<String> notesIn(Process process) {
        return Placed.all(process.order()).flatMap(placed -> placed.step()
                                                                   .opened()
                                                                   .stream()
                                                                   .flatMap(inner -> Stream.concat(note(placed, inner),
                                                                                                   notesIn(inner))));
    }

    private static Stream<String> note(Placed placed, Process inner) {
        return placed.loop()
                     .isPresent() && repeats(inner)
               ? Stream.of("not proved: step " + placed.step()
                                                       .name()
                          + " runs for each item a specification that has a `For each` itself, directly or further inside; "
                          + "check by hand what is undone when it fails")
               : Stream.empty();
    }

    private static boolean repeats(Process process) {
        return process.order()
                      .steps()
                      .stream()
                      .anyMatch(step -> step.action() instanceof Action.ForEach || step.opened()
                                                                                       .filter(Unproved::repeats)
                                                                                       .isPresent());
    }
}
