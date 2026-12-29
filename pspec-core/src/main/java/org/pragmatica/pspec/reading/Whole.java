package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.Set;
import java.util.TreeSet;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Division;
import org.pragmatica.pspec.model.Division.Area;
import org.pragmatica.pspec.model.Division.Boundary;
import org.pragmatica.pspec.model.Division.Crossing;
import org.pragmatica.pspec.reading.Subsystem.Said;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// A system: its subsystems, or why one cannot be used, and the change drivers, who ask for changes of its processes.
record Whole(String file,
             List<Node> items,
             Map<String, Result<Opened>> subsystems,
             Option<Node> section,
             List<Said> drivers) {
    private static final List<String> SAID = List.of("decides", "is", "told by", "asks for");
    private static final List<String> POWERS = List.of("ours", "negotiable", "followed");
    private static final String ALREADY = " is already listed";

    /// A subsystem as its file says it.
    record Opened(Subsystem subsystem, boolean draft) {
        static Opened opened(Subsystem subsystem, boolean draft) {
            return new Opened(subsystem, draft);
        }
    }

    /// A part and the subsystem that lists it.
    private record Home(String subsystem, Member member) {
        static Home home(String subsystem, Member member) {
            return new Home(subsystem, member);
        }
    }

    static Whole whole(String file, Node root, Fields content, Fn1<Result<Opened>, String> open) {
        var items = root.all("SubsystemItem").toList();
        var subsystems = new LinkedHashMap<String, Result<Opened>>();

        items.stream().map(Node::name).distinct().forEach(name -> subsystems.put(name, open.apply(name)));

        return new Whole(file,
                         items,
                         subsystems,
                         root.first("ChangeDrivers"),
                         Said.all(root, "Driver", Member.fields(content, "changeDrivers")));
    }

    private Map<String, Subsystem> known() {
        var known = new LinkedHashMap<String, Subsystem>();

        subsystems.forEach((name, opened) -> opened.onSuccess(found -> known.put(name, found.subsystem())));

        return known;
    }

    /// Whether every file could be read. Until then nothing can be said of what is missing.
    private boolean isWhole() {
        return subsystems.values()
                         .stream()
                         .allMatch(opened -> opened.map(found -> found.subsystem()
                                                                      .isWhole())
                                                   .or(false));
    }

    private List<Home> homes() {
        return known().entrySet()
                    .stream()
                    .flatMap(entry -> entry.getValue()
                                           .known()
                                           .stream()
                                           .map(member -> Home.home(entry.getKey(),
                                                                    member)))
                    .toList();
    }

    private Option<String> homeOf(String part) {
        return Option.from(known().entrySet()
                                .stream()
                                .filter(entry -> entry.getValue()
                                                      .members()
                                                      .containsKey(part))
                                .map(Map.Entry::getKey)
                                .findFirst());
    }

    /// What is wrong between the files is said when each of them can be read.
    List<Refusal> refusals() {
        return Stream.of(Subsystem.repeated(items, Node::name).map(item -> refusal(Fault.PLACE,
                                                                                   item,
                                                                                   item.name() + ALREADY)),
                         items.stream().flatMap(this::unusable),
                         drivers.stream().flatMap(this::incomplete),
                         drivers.stream().flatMap(this::words),
                         Subsystem.repeated(drivers, Said::name).map(driver -> refusal(Fault.CHANGE_DRIVER,
                                                                                       driver.node(),
                                                                                       driver.name() + ALREADY)),
                         isWhole()
                         ? between()
                         : Stream.<Refusal> empty())
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    private Stream<Refusal> between() {
        return Stream.of(items.stream().flatMap(this::inTwo),
                         items.stream().flatMap(this::runsNoPart),
                         items.stream().flatMap(this::doesNotSay),
                         items.stream().flatMap(this::otherwise),
                         drivers.stream().flatMap(this::asksForNoPart),
                         section.stream().flatMap(this::nobodyAsks),
                         section.stream().flatMap(this::doesNotAsk))
                     .flatMap(refusals -> refusals);
    }

    // ---- subsystems
    private Stream<Refusal> unusable(Node item) {
        return subsystems.get(item.name())
                         .fold(why -> Stream.of(refusal(Fault.SPECIFICATION,
                                                        item,
                                                        "this subsystem is " + item.name() + ": " + why.message())),
                               opened -> opened.draft()
                                         ? Stream.of(refusal(Fault.NOT_FINAL,
                                                             item,
                                                             "this subsystem is " + item.name()
                                                            + ", which is still a draft"))
                                         : Stream.empty());
    }

    private Subsystem of(Node item) {
        return known().get(item.name());
    }

    private Stream<Refusal> inTwo(Node item) {
        return of(item).members()
                 .keySet()
                 .stream()
                 .flatMap(part -> homeOf(part).stream()
                                        .filter(first -> !first.equals(item.name()))
                                        .map(first -> refusal(Fault.PLACE,
                                                              item,
                                                              part
                                                             + " is a part of " + first
                                                             + " and of " + item.name()
                                                             + "; it can have one place only")));
    }

    private Stream<Refusal> runsNoPart(Node item) {
        return of(item).known()
                 .stream()
                 .flatMap(member -> member.runs()
                                          .stream()
                                          .sorted()
                                          .filter(name -> homeOf(name).isEmpty())
                                          .map(name -> refusal(Fault.PLACE,
                                                               item,
                                                               member.name()
                                                              + " runs " + name
                                                              + ", which is a part of no subsystem")));
    }

    private Stream<Refusal> doesNotSay(Node item) {
        return known().keySet()
                    .stream()
                    .flatMap(from -> shared(from,
                                            item.name()).stream()
                                           .filter(fact -> !of(item).saysThatItUses(fact, from))
                                           .map(fact -> refusal(Fault.PROMISE,
                                                                item,
                                                                item.name()
                                                               + " uses " + fact
                                                               + " of " + from
                                                               + " and does not say so; add `- " + fact
                                                               + ", from " + from
                                                               + "` under `## Uses` in its file")));
    }

    /// What one gives, and the other needs and does not give itself.
    private Set<String> shared(String from, String user) {
        var facts = new TreeSet<>(known().get(user).needs());

        facts.retainAll(known().get(from).gives());

        return from.equals(user)
               ? Set.of()
               : facts;
    }

    /// One name must mean one thing on both sides.
    private Stream<Refusal> otherwise(Node item) {
        return known().entrySet()
                    .stream()
                    .flatMap(entry -> shared(entry.getKey(),
                                             item.name()).stream()
                                            .flatMap(fact -> entry.getValue()
                                                                  .known()
                                                                  .stream()
                                                                  .filter(giver -> giver.gives()
                                                                                        .contains(fact))
                                                                  .flatMap(giver -> of(item).known()
                                                                                      .stream()
                                                                                      .filter(user -> user.uses()
                                                                                                          .contains(fact) && isOther(giver.types()
                                                                                                                                          .get(fact),
                                                                                                                                     user.types()
                                                                                                                                         .get(fact)))
                                                                                      .map(user -> refusal(Fault.DECLARED_OTHERWISE,
                                                                                                           item,
                                                                                                           fact
                                                                                                          + " is not the same in " + giver.name()
                                                                                                          + ", which gives it, and in " + user.name()
                                                                                                          + ", which uses it: there it is `" + giver.types()
                                                                                                                                                    .get(fact)
                                                                                                          + "`, here `" + user.types()
                                                                                                                              .get(fact)
                                                                                                          + "`")))));
    }

    /// Known on one side only, there is nothing to compare.
    private static boolean isOther(String one, String other) {
        return Stream.of(Option.option(one),
                         Option.option(other))
                     .allMatch(Option::isPresent) && !Objects.equals(one, other);
    }

    // ---- change drivers
    private Stream<Refusal> incomplete(Said driver) {
        var said = Keys.keys(driver.node().children(),
                             "DriverKey");
        var missing = SAID.stream().filter(key -> said.node(key)
                                                      .isEmpty()).toList();

        return missing.isEmpty()
               ? Stream.empty()
               : Stream.of(refusal(Fault.CHANGE_DRIVER,
                                   driver.node(),
                                   driver.name() + " does not say " + LineRules.quoted(missing)));
    }

    private static List<Fields> asks(Said driver) {
        return Member.fields(driver.fields(), "asksFor");
    }

    private Stream<Refusal> words(Said driver) {
        var is = driver.text("is")
                       .filter(word -> !POWERS.contains(word))
                       .map(word -> unknownWord(driver, "is", word, POWERS));
        var often = asks(driver).stream()
                        .flatMap(ask -> ask.text("howOften")
                                           .filter(word -> !Together.WORDS.contains(word))
                                           .map(word -> unknownWord(driver,
                                                                    "asks for " + ask.text("name").or(""),
                                                                    word,
                                                                    Together.WORDS))
                                           .stream());
        var twice = Subsystem.repeated(asks(driver),
                                       ask -> ask.text("name")
                                                 .or(""))
                             .map(ask -> refusal(Fault.CHANGE_DRIVER,
                                                 driver.node(),
                                                 driver.name()
                                                + " asks for " + ask.text("name")
                                                                    .or("")
                                                + " twice; say once how often"));
        var nothing = Keys.keys(driver.node().children(),
                                "DriverKey")
                          .node("asks for")
                          .filter(_ -> asks(driver).isEmpty())
                          .map(node -> refusal(Fault.CHANGE_DRIVER,
                                               node,
                                               "what does " + driver.name()
                                              + " ask for? Below this line stands `  - <process>: <how often>` for each process"));

        return Stream.of(is.stream(),
                         often,
                         twice,
                         nothing.stream())
                     .flatMap(refusals -> refusals);
    }

    private Refusal unknownWord(Said driver, String key, String word, List<String> known) {
        return refusal(Fault.WRONG_VALUE,
                       driver.node(),
                       driver.name()
                      + " " + key
                      + " `" + word
                      + "`; " + Likeness.closest(word, known).fold(() -> "write one of " + LineRules.quoted(known),
                                                                   name -> "did you mean `" + name + "`?"));
    }

    private Stream<Refusal> asksForNoPart(Said driver) {
        var parts = homes().stream()
                         .collect(Collectors.toMap(home -> home.member()
                                                               .name(),
                                                   Home::member,
                                                   (first, _) -> first));

        return asks(driver).stream()
                   .flatMap(ask -> ask.text("name")
                                      .stream())
                   .distinct()
                   .flatMap(name -> Option.option(parts.get(name)).fold(() -> Stream.of(refusal(Fault.PLACE,
                                                                                                driver.node(),
                                                                                                driver.name()
                                                                                               + " asks for " + name
                                                                                               + ", which is a part of no subsystem" + Likeness.closest(name,
                                                                                                                                                        parts.keySet()
                                                                                                                                                             .stream()
                                                                                                                                                             .sorted()
                                                                                                                                                             .toList())
                                                                                                                                               .map(other -> "; did you mean " + other
                                                                                                                                                            + "?")
                                                                                                                                               .or(""))),
                                                                        member -> member.isLife()
                                                                                  ? Stream.of(refusal(Fault.CHANGE_DRIVER,
                                                                                                      driver.node(),
                                                                                                      driver.name()
                                                                                                     + " asks for " + name
                                                                                                     + ", which has states and does nothing by itself; name the processes between its states"))
                                                                                  : Stream.empty()));
    }

    private Stream<Refusal> nobodyAsks(Node section) {
        var asked = asked();

        return homes().stream()
                    .map(Home::member)
                    .filter(member -> !member.isLife() && member.drivers()
                                                                .isEmpty() && !asked.containsKey(member.name()))
                    .map(member -> refusal(Fault.CHANGE_DRIVER,
                                           section,
                                           "nobody asks for changes of " + member.name() + "; who would, and how often?"));
    }

    /// A process names its change drivers, and this file says how often they ask for it.
    private Stream<Refusal> doesNotAsk(Node section) {
        var asked = asked();

        return homes().stream()
                    .map(Home::member)
                    .flatMap(member -> member.drivers()
                                             .stream()
                                             .sorted()
                                             .filter(name -> !asked.getOrDefault(member.name(),
                                                                                 Map.of())
                                                                   .containsKey(name))
                                             .map(name -> refusal(Fault.CHANGE_DRIVER,
                                                                  Option.from(drivers.stream()
                                                                                     .filter(driver -> driver.name()
                                                                                                             .equals(name))
                                                                                     .map(Said::node)
                                                                                     .findFirst()).or(section),
                                                                  member.name()
                                                                 + " names " + name
                                                                 + " as a change driver; how often does " + name
                                                                 + " ask for it?")));
    }

    /// For each process its change drivers, and how much each asks for.
    private Map<String, Map<String, Long>> asked() {
        var asked = new HashMap<String, Map<String, Long>>();

        drivers.forEach(driver -> asks(driver).forEach(ask -> asked.computeIfAbsent(ask.text("name").or(""),
                                                                                    _ -> new HashMap<>())
                                                                   .put(driver.name(),
                                                                        Together.inThreeYears(ask.text("howOften")
                                                                                                 .or("")))));

        return asked;
    }

    // ---- what follows
    /// Known when every file could be read.
    Option<Division> division() {
        return items.isEmpty() || !isWhole()
               ? Option.none()
               : Option.some(Division.division(known().keySet().stream().map(this::area).toList(),
                                               drivers.isEmpty()
                                               ? List.of()
                                               : Together.together(asked()).groups(processes(_ -> true)),
                                               boundaries()));
    }

    private List<String> processes(Fn1<Boolean, String> isIn) {
        return homes().stream()
                    .filter(home -> isIn.apply(home.subsystem()) && !home.member()
                                                                         .isLife())
                    .map(home -> home.member()
                                     .name())
                    .distinct()
                    .toList();
    }

    private Area area(String name) {
        return Area.area(name,
                         processes(name::equals),
                         known().get(name).known().stream().filter(Member::isLife).map(Member::name).toList(),
                         known().get(name)
                              .offers()
                              .stream()
                              .map(Said::name)
                              .filter(fact -> known().keySet()
                                                   .stream()
                                                   .noneMatch(user -> shared(name, user).contains(fact)))
                              .toList());
    }

    private List<Boundary> boundaries() {
        var names = List.copyOf(known().keySet());

        return IntStream.range(0,
                               names.size())
                        .boxed()
                        .flatMap(i -> names.stream()
                                           .skip(i + 1L)
                                           .map(other -> boundary(names.get(i),
                                                                  other)))
                        .filter(boundary -> !boundary.crossings()
                                                     .isEmpty())
                        .toList();
    }

    private Boundary boundary(String one, String other) {
        return Boundary.boundary(one,
                                 other,
                                 Stream.of(uses(one, other),
                                           uses(other, one),
                                           runs(one, other),
                                           runs(other, one),
                                           drivers.stream().flatMap(driver -> asks(driver, one, other)),
                                           changes(one, other))
                                       .<Crossing> flatMap(crossings -> crossings)
                                       .toList());
    }

    private Stream<Crossing> uses(String user, String from) {
        return shared(from, user).stream()
                     .map(fact -> {
                              var offer = Option.from(known().get(from)
                                                           .offers()
                                                           .stream()
                                                           .filter(said -> said.name()
                                                                               .equals(fact))
                                                           .findFirst());

                              return Crossing.Uses.uses(user,
                                                        fact,
                                                        known().get(from)
                                                             .known()
                                                             .stream()
                                                             .filter(member -> member.gives()
                                                                                     .contains(fact))
                                                             .map(Member::name)
                                                             .toList(),
                                                        offer.flatMap(said -> said.text("ends")),
                                                        offer.flatMap(said -> said.text("instead")));
                          });
    }

    private Stream<Crossing> runs(String from, String of) {
        return known().get(from)
                    .known()
                    .stream()
                    .flatMap(member -> member.runs()
                                             .stream()
                                             .sorted()
                                             .filter(known().get(of).members()::containsKey)
                                             .map(name -> Crossing.Runs.runs(member.name(),
                                                                             name)));
    }

    private Stream<Crossing> asks(Said driver, String one, String other) {
        var asked = asks(driver).stream().flatMap(ask -> ask.text("name")
                                                            .stream()).toList();
        var here = processes(one::equals).stream().filter(asked::contains).toList();
        var there = processes(other::equals).stream().filter(asked::contains).toList();

        return here.isEmpty() || there.isEmpty()
               ? Stream.empty()
               : Stream.of(Crossing.Asks.asks(driver.name(),
                                              driver.text("is").or(""),
                                              Stream.concat(here.stream(), there.stream()).toList()));
    }

    private Stream<Crossing> changes(String one, String other) {
        var both = changed(one);

        both.retainAll(changed(other));

        return both.stream()
                   .map(Crossing.Changes::changes);
    }

    private Set<String> changed(String name) {
        return known().get(name)
                    .known()
                    .stream()
                    .flatMap(member -> member.changes()
                                             .stream())
                    .collect(Collectors.toCollection(TreeSet::new));
    }

    private Refusal refusal(Fault fault, Node node, String text) {
        return Refusal.refusal(fault, file, node.line(), text);
    }
}
