package org.pragmatica.pspec.tree;

import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.pspec.model.Division;
import org.pragmatica.pspec.model.Division.Area;
import org.pragmatica.pspec.model.Division.Boundary;
import org.pragmatica.pspec.model.Division.Crossing;
import org.pragmatica.pspec.model.Division.Group;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.tree.Canvas.Item;

import static org.pragmatica.pspec.tree.Words.words;


/// Draws a system: which processes belong together in each subsystem, and what crosses between two of them.
record SystemTree(Canvas canvas, Division division) {
    static SystemTree systemTree(Canvas canvas, Division division) {
        return new SystemTree(canvas, division);
    }

    static String draw(Spec spec, Division division) {
        var canvas = Canvas.canvas(spec.title() + (spec.draft()
                                                   ? "  (draft)"
                                                   : ""));
        var tree = systemTree(canvas, division);

        canvas.items(Stream.concat(division.areas().stream().map(tree::area),
                                   division.boundaries().stream().map(tree::boundary))
                           .toList(),
                     "");

        return canvas.text();
    }

    private Item area(Area area) {
        var groups = division.groups()
                             .stream()
                             .filter(group -> group.processes()
                                                   .stream()
                                                   .anyMatch(area.processes()::contains))
                             .toList();
        var processes = groups.isEmpty()
                        ? area.processes().stream().map(Words::process)
                        : groups.stream().map(group -> group(group, area));

        return canvas.headed(words(area.name()) + (groups.size() > 1
                                                   ? "  (" + groups.size() + " groups)"
                                                   : ""),
                             Stream.concat(Stream.of(processes,
                                                     area.lives().stream().map(life -> "states of " + Words.process(life)),
                                                     area.unused()
                                                         .stream()
                                                         .map(fact -> "offers " + words(fact) + ", which nobody uses"))
                                                 .flatMap(lines -> lines)
                                                 .map(line -> canvas.headed(line,
                                                                            List.of())),
                                           area.parts().stream().map(this::area))
                                   .toList());
    }

    /// A group may go beyond the subsystem.
    private String group(Group group, Area area) {
        var here = group.processes().stream().filter(area.processes()::contains).toList();
        var elsewhere = group.processes().stream().filter(name -> !here.contains(name)).toList();

        return processes(here) + (elsewhere.isEmpty()
                                  ? ""
                                  : "  (belongs together with " + processes(elsewhere) + ")");
    }

    private static String processes(List<String> names) {
        return names.stream()
                    .map(Words::process)
                    .collect(Collectors.joining(", "));
    }

    private Item boundary(Boundary boundary) {
        return canvas.headed("between " + words(boundary.one()) + " and " + words(boundary.other()),
                             boundary.crossings()
                                     .stream()
                                     .map(crossing -> canvas.headed(crossing(crossing),
                                                                    List.of()))
                                     .toList());
    }

    private static String crossing(Crossing crossing) {
        return switch (crossing) {
            case Crossing.Uses uses -> words(uses.user()) + " uses " + words(uses.fact()) + ", from " + processes(uses.from()) + uses.ends().map(day -> "  (ends " + day + uses.instead()
                                                                                                                                                                               .map(name -> ", then " + words(name))
                                                                                                                                                                               .or("")
                                                                                                                                                       + ")").or("");
            case Crossing.Runs(String process, String other) -> Words.process(process) + " runs " + Words.process(other);
            case Crossing.Asks(String driver, String is, List<String> processes) -> words(driver) + "  (" + is + ")  asks for " + processes(processes);
            case Crossing.Calls(String user, String adapter, List<String> calls, List<String> processes) -> words(user) + " calls " + words(adapter) + ": " + calls.stream()
                                                                                                                                                       .map(Words::words)
                                                                                                                                                       .collect(Collectors.joining(", ")) + (processes.isEmpty()
                                                                                                                                                                                             ? ""
                                                                                                                                                                                             : ", answered by " + processes(processes));
            case Crossing.Changes(String adapter) -> "both change " + words(adapter);
        };
    }
}
