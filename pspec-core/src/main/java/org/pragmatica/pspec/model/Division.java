package org.pragmatica.pspec.model;

import java.util.List;

import org.pragmatica.lang.Option;


/// How a system divides, as it follows from its files: which processes belong together because the same people ask for
/// their changes, and what crosses from one part to another. `questions` say what may be missing.
public record Division(List<Area> areas, List<Group> groups, List<Boundary> boundaries, List<String> questions) {
    public static Division division(List<Area> areas,
                                    List<Group> groups,
                                    List<Boundary> boundaries,
                                    List<String> questions) {
        return new Division(areas, groups, boundaries, questions);
    }

    /// A part with its processes, the things whose states it keeps, and what it offers and nobody uses. Above the systems
    /// it has `parts` of its own, because the processes of two systems have nothing to do with each other.
    public record Area(String name, List<String> processes, List<String> lives, List<String> unused, List<Area> parts) {
        public static Area area(String name,
                                List<String> processes,
                                List<String> lives,
                                List<String> unused,
                                List<Area> parts) {
            return new Area(name, processes, lives, unused, parts);
        }
    }

    /// Processes that have at least two thirds of their change drivers in common, directly or through others.
    public record Group(List<String> processes) {
        public static Group group(List<String> processes) {
            return new Group(processes);
        }
    }

    public record Boundary(String one, String other, List<Crossing> crossings) {
        public static Boundary boundary(String one, String other, List<Crossing> crossings) {
            return new Boundary(one, other, crossings);
        }
    }

    public sealed interface Crossing {
        /// A change driver that asks for something on both sides.
        record Asks(String driver, String is, List<String> processes) implements Crossing {
            public static Asks asks(String driver, String is, List<String> processes) {
                return new Asks(driver, is, processes);
            }
        }

        /// A fact that `user` uses and `from`, processes of the other side, give. `ends` is the day on which they stop.
        record Uses(String user, String fact, List<String> from, Option<String> ends, Option<String> instead) implements Crossing {
            public static Uses uses(String user,
                                    String fact,
                                    List<String> from,
                                    Option<String> ends,
                                    Option<String> instead) {
                return new Uses(user, fact, from, ends, instead);
            }
        }

        /// A process of one side that a process of the other runs.
        record Runs(String process, String other) implements Crossing {
            public static Runs runs(String process, String other) {
                return new Runs(process, other);
            }
        }

        /// What `user` calls of the other side through `adapter`, and the processes there that answer, if they are known.
        record Calls(String user, String adapter, List<String> calls, List<String> processes) implements Crossing {
            public static Calls calls(String user, String adapter, List<String> calls, List<String> processes) {
                return new Calls(user, adapter, calls, processes);
            }
        }

        /// Something outside that both sides change.
        record Changes(String adapter) implements Crossing {
            public static Changes changes(String adapter) {
                return new Changes(adapter);
            }
        }
    }
}
