package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.TreeSet;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Flag;
import org.pragmatica.pspec.content.Value.Text;
import org.pragmatica.pspec.reading.Results.Ask;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// The states of a thing, and the processes that lead from one to another. `parts` are those processes, or why one cannot
/// be used. `kinds` knows the types of what they give.
record Machine(String file, List<Node> states, List<Move> moves, Map<String, Result<Part>> parts, Kinds kinds) {
    private static final String DATE = "date";
    private static final String SOME_WAY = "some way leads there without a process that gives it";
    private static final String YES_OR_NO = "yes or no";

    /// A process seen from outside, with everything its file says.
    record Part(Opened opened, Fields content) {
        static Part part(Opened opened, Fields content) {
            return new Part(opened, content);
        }

        Option<String> gives() {
            return opened.call()
                         .gives();
        }

        private Fields inside(String key) {
            return content.get(key)
                          .filter(Fields.class::isInstance)
                          .map(Fields.class::cast)
                          .or(Fields.NONE);
        }

        /// What somebody must give it. When it starts, its trigger is there by itself.
        private Set<String> asks() {
            var asked = new TreeSet<>(opened.call().takes());

            asked.removeAll(opened.optional());
            inside("trigger").items("gives")
                  .stream()
                  .filter(Text.class::isInstance)
                  .map(Text.class::cast)
                  .map(Text::text)
                  .forEach(asked::remove);
            fields(inside("trigger"),
                   "aspects").stream()
                  .flatMap(aspect -> aspect.text("gives")
                                           .stream())
                  .forEach(asked::remove);

            return asked;
        }
    }

    /// One transition. `node` is where it stands, and `said` what it says.
    record Move(Node node, Fields said) {
        static Move move(Node node, Fields said) {
            return new Move(node, said);
        }

        String name() {
            return said.text("name")
                       .or("");
        }

        String from() {
            return said.text("from")
                       .or("");
        }

        String to() {
            return said.text("to")
                       .or("");
        }

        Option<Node> after() {
            return node.first("After");
        }

        private List<Fields> when() {
            return fields(said, "when");
        }

        private String way() {
            return name() + " " + from() + " " + after().map(Node::text)
                                                      .or("");
        }
    }

    private static List<Fields> fields(Fields of, String key) {
        return of.items(key)
                 .stream()
                 .filter(Fields.class::isInstance)
                 .map(Fields.class::cast)
                 .toList();
    }

    /// `content` is what `root` says, and `own` has the types that it declares itself.
    static Machine machine(String file, Node root, Fields content, Kinds own, Fn1<Result<Part>, String> open) {
        var nodes = root.all("Transition").toList();
        var said = fields(content, "transitions");
        var moves = IntStream.range(0, nodes.size()).mapToObj(i -> Move.move(nodes.get(i), said.get(i))).toList();
        var parts = new LinkedHashMap<String, Result<Part>>();

        moves.stream().map(Move::name).distinct().forEach(name -> parts.put(name, open.apply(name)));

        return new Machine(file,
                           root.all("States").flatMap(section -> section.children("Name")
                                                                        .stream()).toList(),
                           moves,
                           parts,
                           kinds(own,
                                 parts.values().stream().flatMap(Result::stream).toList()));
    }

    /// A name that goes in or out is the same in all of them, or it is refused.
    private static Kinds kinds(Kinds own, List<Part> parts) {
        var facts = parts.stream()
                         .flatMap(part -> Stream.concat(part.opened()
                                                            .types()
                                                            .entrySet()
                                                            .stream()
                                                            .map(type -> new Node.Pair(type.getKey(),
                                                                                       type.getValue())),
                                                        part.opened().output().stream()))
                         .toList();

        return Kinds.kinds(own.names().with(facts),
                           own.named());
    }

    boolean isThere() {
        return ! states.isEmpty();
    }

    List<Refusal> refusals() {
        var known = known();

        return Stream.of(names(),
                         unreached(known),
                         processes(),
                         otherwise(),
                         results(),
                         moves.stream()
                              .flatMap(move -> move.after()
                                                   .stream()
                                                   .flatMap(after -> timed(move, after, known))))
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    // ---- states
    private Stream<Refusal> names() {
        var seen = new HashSet<String>();
        var twice = states.stream()
                          .filter(state -> !seen.add(state.text()))
                          .map(state -> refusal(Fault.UNKNOWN_STATE,
                                                state,
                                                "there is already a state " + state.text()))
                          .toList();
        var names = states.stream().map(Node::text).distinct().toList();

        return Stream.concat(twice.stream(),
                             moves.stream()
                                  .flatMap(move -> Stream.of(move.from(),
                                                             move.to())
                                                         .distinct()
                                                         .filter(name -> !names.contains(name))
                                                         .map(name -> refusal(Fault.UNKNOWN_STATE,
                                                                              move.node(),
                                                                              name
                                                                             + " is no state; " + Likeness.closest(name,
                                                                                                                   names).fold(() -> "add it under `## States`",
                                                                                                                               other -> "did you mean " + other
                                                                                                                                       + "?")))));
    }

    /// Said only when every name is right, because a wrong one hides where a transition leads.
    private Stream<Refusal> unreached(Map<String, Set<String>> known) {
        return names().findAny()
                    .isPresent()
               ? Stream.empty()
               : states.stream()
                       .filter(state -> !known.containsKey(state.text()))
                       .map(state -> refusal(Fault.UNKNOWN_STATE,
                                             state,
                                             "no transition leads to " + state.text()
                                            + " from " + states.getFirst()
                                                               .text()
                                            + ", the state that comes first"));
    }

    /// The facts that are there in a state, whatever way led to it. A state that nothing leads to is left out.
    private Map<String, Set<String>> known() {
        var known = new HashMap<String, Set<String>>();

        states.stream().limit(1).forEach(first -> known.put(first.text(), Set.of()));
        for (boolean isDone = false; !isDone;) {
            isDone = true;
            for (var move : moves) {
                if (known.containsKey(move.from()) && isNew(move, known)) {
                    isDone = false;
                }
            }
        }

        return known;
    }

    private boolean isNew(Move move, Map<String, Set<String>> known) {
        var there = new HashSet<>(known.get(move.from()));

        part(move).flatMap(Part::gives).onPresent(there::add);
        Option.option(known.get(move.to())).onPresent(there::retainAll);

        return ! there.equals(known.put(move.to(), there));
    }

    // ---- processes
    private Option<Part> part(Move move) {
        return Option.option(parts.get(move.name())).flatMap(Result::option);
    }

    private Stream<Refusal> processes() {
        var seen = new HashSet<String>();

        return moves.stream()
                    .filter(move -> seen.add(move.name()))
                    .flatMap(move -> parts.get(move.name())
                                          .fold(why -> Stream.of(refusal(Fault.SPECIFICATION,
                                                                         move.node(),
                                                                         "this transition runs " + move.name()
                                                                        + ": " + why.message())),
                                                part -> part.opened()
                                                            .draft()
                                                        ? Stream.of(refusal(Fault.NOT_FINAL,
                                                                            move.node(),
                                                                            "this transition runs " + move.name()
                                                                           + ", which is still a draft"))
                                                        : Stream.empty()))
                    .toList()
                    .stream();
    }

    /// One name must mean one thing wherever it goes in or out.
    private Stream<Refusal> otherwise() {
        var firsts = moves.stream()
                          .collect(Collectors.toMap(Move::name,
                                                    move -> move,
                                                    (first, _) -> first,
                                                    LinkedHashMap::new))
                          .values()
                          .stream()
                          .toList();

        return firsts.stream()
                     .flatMap(move -> firsts.stream()
                                            .takeWhile(other -> other != move)
                                            .flatMap(other -> otherwise(move, other)));
    }

    private Stream<Refusal> otherwise(Move move, Move other) {
        return Option.all(part(move),
                          part(other))
                     .map((one, two) -> Stream.concat(one.opened().declaredOtherwise(two.opened().types()).stream(),
                                                      two.opened().declaredOtherwise(one.opened().types()).stream())
                                              .distinct()
                                              .map(fact -> refusal(Fault.DECLARED_OTHERWISE,
                                                                   move.node(),
                                                                   fact
                                                                  + " is not the same in " + move.name()
                                                                  + " and in " + other.name()
                                                                  + ": here it is `" + one.opened()
                                                                                          .types()
                                                                                          .get(fact)
                                                                  + "`, there `" + two.opened()
                                                                                      .types()
                                                                                      .get(fact)
                                                                  + "`")))
                     .map(refusals -> Stream.concat(refusals,
                                                    Stream.concat(builtOtherwise(move, other),
                                                                  builtOtherwise(other, move))))
                     .or(Stream.empty());
    }

    /// What `builder` puts together in its output, and `user` declares.
    private Stream<Refusal> builtOtherwise(Move builder, Move user) {
        return part(builder).flatMap(part -> part.opened()
                                                 .output())
                   .stream()
                   .flatMap(output -> part(user).stream()
                                          .flatMap(part -> Agreement.differences(part.opened().types(),
                                                                                 output,
                                                                                 "in " + user.name(),
                                                                                 "in " + builder.name())
                                                                    .stream())
                                          .map(difference -> refusal(Fault.DECLARED_OTHERWISE,
                                                                     user.node(),
                                                                     output.key()
                                                                    + " is not the same everywhere: " + difference)));
    }

    // ---- results
    private Stream<Refusal> results() {
        return moves.stream()
                    .collect(Collectors.groupingBy(Move::way,
                                                   LinkedHashMap::new,
                                                   Collectors.toList()))
                    .values()
                    .stream()
                    .flatMap(same -> part(same.getFirst()).stream()
                                         .flatMap(part -> results(same, part)));
    }

    private Stream<Refusal> results(List<Move> moves, Part part) {
        var wrong = moves.stream()
                         .flatMap(move -> move.when()
                                              .stream()
                                              .flatMap(test -> asked(move, test, part)))
                         .toList();

        if (!wrong.isEmpty()) {
            return wrong.stream();
        }

        if (moves.stream().flatMap(move -> move.when()
                                               .stream()).anyMatch(this::isRefused)) {
            return Stream.empty();
        }

        var asks = moves.stream().map(move -> move.when()
                                                  .stream()
                                                  .map(Ask::ask)
                                                  .toList()).toList();
        var results = Results.results(asks, this::answers);
        var first = moves.getFirst();

        return results.neverMet()
                      .map(never -> refusal(Fault.UNCLEAR_RESULT,
                                            moves.get(asks.indexOf(never)).node(),
                                            first.name() + " never ends like this, so this transition never happens"))
                      .orElse(() -> results.unclear()
                                           .map(why -> refusal(Fault.UNCLEAR_RESULT,
                                                               first.node(),
                                                               first.name() + " from " + first.from() + ": " + why)))
                      .stream();
    }

    /// A field that is not there, and a case that is none, have refusals of their own.
    private boolean isRefused(Fields test) {
        var ask = Ask.ask(test);
        var type = kinds.of(ask.path()).or("");
        boolean isPresence = ask.cases().equals(List.of(Results.MISSING));

        return ! isPresence
               && !type.equals(YES_OR_NO)
               && (!type.startsWith(Kinds.CHOICE_OF) || !Calculation.unknownCases(test, type).isEmpty());
    }

    /// What a condition asks must be a case of what the process gives.
    private Stream<Refusal> asked(Move move, Fields test, Part part) {
        var ask = Ask.ask(test);
        var gives = part.gives().or("");

        if (!test.text("op").or("").startsWith("is")) {
            return Stream.of(refusal(Fault.UNCLEAR_RESULT,
                                     move.node(),
                                     "a result is asked for by its cases, as in `X.outcome is good`, so that none is forgotten; "
                                    + "let a rule in " + move.name()
                                    + " work out a choice"));
        }

        if (!Node.rootOf(ask.path()).equals(gives)) {
            return Stream.of(refusal(Fault.UNCLEAR_RESULT,
                                     move.node(),
                                     "`when` asks for a result of " + move.name()
                                    + ", which gives " + (gives.isEmpty()
                                                          ? "nothing"
                                                          : gives)
                                    + " and not " + Node.rootOf(ask.path())));
        }

        return kinds.of(ask.path())
                    .isEmpty() && !kinds.isMissing(ask.path()) && !kinds.names()
                                                                        .isOptional(ask.path())
               ? Stream.of(refusal(Fault.UNCLEAR_RESULT, move.node(), "what " + ask.path() + " can be is not known"))
               : Stream.empty();
    }

    private List<String> answers(String path) {
        var type = kinds.of(path).or("");
        var there = type.startsWith(Kinds.CHOICE_OF)
                    ? Kinds.items(type.substring(Kinds.CHOICE_OF.length()))
                    : type.equals(YES_OR_NO)
                      ? List.of("yes", "no")
                      : List.of(Results.PRESENT);

        return kinds.names()
                    .isOptional(path)
               ? Stream.concat(there.stream(),
                               Stream.of(Results.MISSING))
                       .toList()
               : there;
    }

    // ---- processes that time starts
    /// What is known in a state can be told only when every process can be read.
    private Stream<Refusal> timed(Move move, Node after, Map<String, Set<String>> known) {
        var there = Option.option(known.get(move.from())).filter(_ -> parts.values()
                                                                           .stream()
                                                                           .allMatch(Result::isSuccess));

        return Stream.of(time(after),
                         there.stream().flatMap(facts -> unknown(move, after, facts)),
                         there.stream()
                              .flatMap(facts -> part(move).stream()
                                                    .flatMap(part -> unasked(move, part, after, facts))),
                         again(move, after))
                     .flatMap(refusals -> refusals);
    }

    /// Its type is known only when every name in it is.
    private Stream<Refusal> time(Node after) {
        var expressions = Expressions.expressions(kinds.names());
        var typed = Calculation.calculation(kinds, Map.of()).typed(expressions.moment(after));
        var zone = after.first("ZoneRef");
        var ofZone = zone.map(node -> kinds.names()
                                           .value(node.text()))
                         .filter(value -> value.text("text")
                                               .isEmpty())
                         .flatMap(value -> Calculation.calculation(kinds,
                                                                   Map.of())
                                                      .typed(value)
                                                      .type())
                         .filter(type -> !type.equals("zone"))
                         .map(type -> refusal(Fault.WRONG_OPERATION,
                                              after,
                                              "`" + after.text() + "`: the zone is " + type));

        return Stream.of(after.children("Path")
                              .stream()
                              .flatMap(path -> kinds.names()
                                                    .mayMiss(path.text())
                                                    .stream())
                              .limit(1)
                              .map(part -> refusal(Fault.CANNOT_START,
                                                   after,
                                                   "`" + after.text()
                                                  + "`: " + part.path()
                                                  + " may be missing, and then this never happens")),
                         typed.faults()
                              .stream()
                              .map(fault -> refusal(Fault.WRONG_OPERATION,
                                                    after,
                                                    "`" + after.text() + "`: " + fault)),
                         typed.type().stream().flatMap(type -> time(after,
                                                                    type,
                                                                    zone.isPresent())),
                         ofZone.stream())
                     .flatMap(refusals -> refusals);
    }

    private Stream<Refusal> time(Node after, String type, boolean hasZone) {
        if (type.equals(DATE)) {
            return hasZone
                   ? Stream.empty()
                   : Stream.of(refusal(Fault.ZONE,
                                       after,
                                       "`" + after.text()
                                      + "` in which zone? A day ends at another time in each; write `" + after.text()
                                      + " in <zone>`"));
        }

        if (Kinds.isInstant(type)) {
            return hasZone
                   ? Stream.of(refusal(Fault.ZONE,
                                       after,
                                       "`" + after.text() + "`: a date and time needs no zone here; leave it out"))
                   : Stream.empty();
        }

        return Stream.of(refusal(Fault.WRONG_OPERATION,
                                 after,
                                 "`" + after.text()
                                + "`: this is " + type
                                + "; `after` takes a date, or a date and time"));
    }

    private Stream<Refusal> unknown(Move move, Node after, Set<String> known) {
        return after.facts()
                    .stream()
                    .filter(fact -> !known.contains(fact) && !kinds.names()
                                                                   .named()
                                                                   .contains(fact))
                    .map(fact -> refusal(Fault.CANNOT_START,
                                         after,
                                         fact + " is not known in " + move.from() + "; " + SOME_WAY));
    }

    private Stream<Refusal> unasked(Move move, Part part, Node after, Set<String> known) {
        return part.asks()
                   .stream()
                   .filter(fact -> !known.contains(fact) && !after.facts()
                                                                  .contains(fact))
                   .map(fact -> refusal(Fault.CANNOT_START,
                                        move.node(),
                                        "time starts " + move.name()
                                       + " in " + move.from()
                                       + ", so nobody is there to give it " + fact
                                       + "; " + SOME_WAY));
    }

    /// The time has passed, so it would start again at once, and never stop.
    private Stream<Refusal> again(Move move, Node after) {
        boolean isSetAnew = part(move).flatMap(Part::gives).filter(after.facts()::contains).isPresent();

        return move.from()
                   .equals(move.to()) && part(move).isPresent() && !isSetAnew
               ? Stream.of(refusal(Fault.CANNOT_START,
                                   after,
                                   move.name()
                                  + " leaves the state as it is, and the time stays passed; it would start again and again"))
               : Stream.empty();
    }

    private Refusal refusal(Fault fault, Node node, String text) {
        return Refusal.refusal(fault, file, node.line(), text);
    }
}
