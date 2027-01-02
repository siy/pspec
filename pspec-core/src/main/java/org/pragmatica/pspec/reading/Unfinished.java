package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.Map;
import java.util.TreeSet;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.reading.Subsystem.Said;


/// What a system begins and nothing finishes, as far as its files show it. Each is a question to the people who know the
/// business, and no mistake: a process may be missing, or there is a good reason.
record Unfinished(List<Member> processes, Adapters adapters) {
    static Unfinished unfinished(List<Member> processes, Adapters adapters) {
        return new Unfinished(processes, adapters);
    }

    private record Done(String process, Fields call) {
        static Done done(String process, Fields call) {
            return new Done(process, call);
        }

        String name() {
            return text("name");
        }

        String text(String key) {
            return call.text(key).or("");
        }

        boolean isChange() {
            return Member.isChange(call);
        }

        boolean canBeUndone() {
            return call.get("inverse")
                       .filter(inverse -> inverse instanceof Fields fields && fields.get("impossible")
                                                                                    .isEmpty())
                       .isPresent();
        }
    }

    List<String> questions() {
        return Stream.of(nobodyBehind(),
                         adapters.allKeeps().stream().flatMap(this::store),
                         done().stream().filter(Done::isChange).filter(Done::canBeUndone).filter(this::neverEnds).map(Unfinished::endless))
                     .flatMap(questions -> questions)
                     .distinct()
                     .toList();
    }

    private List<Done> done() {
        return processes.stream()
                        .flatMap(process -> process.calls()
                                                   .stream()
                                                   .filter(Member::isOfAdapter)
                                                   .map(call -> Done.done(process.name(),
                                                                          call)))
                        .toList();
    }

    private Stream<String> nobodyBehind() {
        var called = adapters.called().keySet();

        return called.isEmpty() || adapters.saysWhoIsBehind()
               ? Stream.empty()
               : Stream.of("who is behind " + String.join(", ", called) + "? No file says it, under `## Keeps` or `## Uses`");
    }

    /// What is put into a store is there for somebody.
    private Stream<String> store(Said kept) {
        var names = Adapters.stored(kept);
        var here = done().stream()
                       .filter(done -> names.contains(Node.rootOf(done.name())))
                       .collect(Collectors.partitioningBy(Done::isChange));
        var fills = processes(here, true);
        var reads = processes(here, false);

        if (!fills.isEmpty() && reads.isEmpty() && kept.text("readBy").isEmpty()) {
            return Stream.of(kept.name() + ": filled by " + String.join(", ", fills) + ", and nobody reads it; who works with it?");
        }

        return fills.isEmpty() && !reads.isEmpty()
               ? Stream.of(kept.name() + ": read by " + String.join(", ", reads) + ", and nobody fills it; where does it come from?")
               : Stream.empty();
    }

    private static TreeSet<String> processes(Map<Boolean, List<Done>> done, boolean changes) {
        return done.get(changes)
                   .stream()
                   .map(Done::process)
                   .collect(Collectors.toCollection(TreeSet::new));
    }

    /// Another call ends it when it takes what this one gave, or changes the same thing.
    private boolean neverEnds(Done begun) {
        return done().stream()
                   .filter(other -> !other.name()
                                          .equals(begun.name()) && Node.rootOf(other.name())
                                                                       .equals(Node.rootOf(begun.name())))
                   .noneMatch(other -> other.text("changes")
                                            .equals(begun.text("changes")) || Member.texts(other.call(),
                                                                                           "takes")
                                                                                    .map(Node::rootOf)
                                                                                    .anyMatch(begun.text("gives")::equals));
    }

    private static String endless(Done begun) {
        return begun.process() + " changes " + begun.text("changes") + " with " + begun.name()
             + ", which can be undone, and no process ends it; when does it end?";
    }
}
