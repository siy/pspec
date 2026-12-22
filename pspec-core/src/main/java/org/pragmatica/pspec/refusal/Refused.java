package org.pragmatica.pspec.refusal;

import java.util.Comparator;
import java.util.List;
import java.util.stream.Collectors;

import org.pragmatica.lang.Cause;


/// Every reason why a specification was refused, in the order of the file.
public record Refused(List<Refusal> refusals, String message) implements Cause {
    public static Refused refused(List<Refusal> refusals) {
        var ordered = inFileOrder(refusals);

        return new Refused(ordered,
                           ordered.stream().map(Refusal::message).collect(Collectors.joining("\n")));
    }

    public static List<Refusal> inFileOrder(List<Refusal> refusals) {
        return refusals.stream()
                       .distinct()
                       .sorted(Comparator.comparingInt(Refusal::line))
                       .toList();
    }
}
