package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.Set;
import java.util.TreeMap;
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


/// A level above the process: `own` are the processes that it lists itself, `subsystems` the levels below it, or why one cannot
/// be used, and the change drivers ask for changes of all those processes.
record Whole(String file,
             String name,
             String kind,
             Subsystem own,
             List<Node> items,
             Map<String, Result<Opened>> subsystems,
             Option<Node> section,
             Node title,
             List<Said> keeps,
             List<Said> drivers) {
    private static final List<String> SAID = List.of("decides", "is", "told by", "asks for");
    private static final List<String> POWERS = List.of("ours", "negotiable", "followed");
    private static final String ALREADY = " is already listed";

    /// A level as its file says it. Names mean something within one system only, so what `isApart`, a system or a group with
    /// systems in it, is not compared with what stands beside it. `areas` are its own parts.
    record Opened(Subsystem subsystem, boolean draft, boolean isApart, List<Area> areas, Adapters adapters, Map<String, Asking> asking, List<String> questions) {
        static Opened opened(Subsystem subsystem, boolean draft, boolean isApart, List<Area> areas, Adapters adapters, Map<String, Asking> asking, List<String> questions) {
            return new Opened(subsystem, draft, isApart, areas, adapters, asking, questions);
        }
    }

    /// What a change driver of a level below asks for, and what can be done about it.
    record Asking(String is, List<String> processes) {
        static Asking asking(String is, List<String> processes) {
            return new Asking(is, processes);
        }
    }

    /// A part and the subsystem that lists it.
    private record Home(String subsystem, Member member) {
        static Home home(String subsystem, Member member) {
            return new Home(subsystem, member);
        }
    }

    static Whole whole(String file, Node root, Fields content, Subsystem own, Fn1<Result<Opened>, String> open) {
        var items = Subsystem.listed(root, true);
        var subsystems = new LinkedHashMap<String, Result<Opened>>();

        items.stream().map(Node::text).distinct().forEach(name -> subsystems.put(name, open.apply(name)));

        return new Whole(file,
                         file.replaceFirst("^.*[/\\\\]", "").replaceFirst("\\..*$", ""),
                         content.text("kind").or(""),
                         own,
                         items,
                         subsystems,
                         root.first("ChangeDrivers"),
                         root.first("Title").or(root),
                         Said.all(root, "Kept", Member.fields(content, "keeps")),
                         Said.all(root, "Driver", Member.fields(content, "changeDrivers")));
    }

    /// What can be compared: the levels below that belong to this system, and the processes that stand here directly.
    private Map<String, Subsystem> known() {
        var known = new LinkedHashMap<String, Subsystem>();

        if (!own.parts().isEmpty()) {
            known.put(name, own);
        }

        subsystems.forEach((part, opened) -> opened.option()
                                                   .filter(found -> !found.isApart())
                                                   .onPresent(found -> known.put(part, found.subsystem())));

        return known;
    }

    boolean isApart() {
        return kind.equals("system") || subsystems.values()
                         .stream()
                         .flatMap(Result::stream)
                         .anyMatch(Opened::isApart);
    }

    private Map<String, Opened> opened() {
        var all = new LinkedHashMap<String, Opened>();

        subsystems.forEach((part, opened) -> opened.onSuccess(found -> all.put(part, found)));

        return all;
    }

    private Map<String, Opened> systems() {
        var systems = new LinkedHashMap<>(opened());

        systems.values()
               .removeIf(found -> !found.isApart());

        return systems;
    }

    Adapters adapters() {
        var everything = everything();
        var own = new HashMap<String, Set<String>>();
        var systems = new LinkedHashMap<String, Adapters>();
        var near = new LinkedHashMap<String, Adapters>();

        everything.known()
                  .forEach(member -> member.adapters()
                                           .forEach((adapter, calls) -> own.computeIfAbsent(adapter,
                                                                                            _ -> new TreeSet<>())
                                                                           .addAll(calls)));
        opened().forEach((part, found) -> {
            if (found.isApart()) {
                systems.put(part, found.adapters());
            } else {
                near.put(part, found.adapters());
            }
        });

        return new Adapters(file,
                            title,
                            isApart(),
                            everything.members()
                                      .keySet(),
                            own,
                            keeps,
                            near,
                            everything.offers(),
                            everything.uses(),
                            systems,
                            Stream.concat(items.stream(),
                                          this.own.parts().stream()).toList());
    }

    /// What may be missing in each system from here down.
    List<String> questions() {
        if (!isApart() || !isWhole()) {
            return List.of();
        }

        var below = opened().entrySet()
                          .stream()
                          .flatMap(part -> part.getValue()
                                               .questions()
                                               .stream()
                                               .map(question -> part.getKey() + ": " + question));

        return Stream.of(Unfinished.unfinished(everything().known(),
                                               adapters()).questions().stream(),
                         sameName(),
                         below)
                     .flatMap(questions -> questions)
                     .toList();
    }

    /// One name in two systems may be one change driver or two.
    private Stream<String> sameName() {
        var homes = new TreeMap<String, Map<String, String>>();

        systems().forEach((part, found) -> found.asking()
                                                .forEach((path, _) -> homes.computeIfAbsent(path.substring(path.indexOf('.') + 1),
                                                                                            _ -> new LinkedHashMap<>())
                                                                           .putIfAbsent(part, path)));

        return homes.entrySet()
                    .stream()
                    .filter(home -> home.getValue()
                                        .size() > 1 && drivers.stream()
                                                              .noneMatch(driver -> Member.texts(driver.fields(),
                                                                                                "knownAs")
                                                                                         .toList()
                                                                                         .containsAll(home.getValue()
                                                                                                          .values())))
                    .map(home -> home.getKey() + " asks for changes in " + String.join(" and in ", home.getValue().keySet())
                                + "; is that the same one? If so, say it here, with `- known as: " + String.join(", ", home.getValue().values()) + "`");
    }

    /// Who asks for what, here and below, under `<Level>.<ChangeDriver>`.
    Map<String, Asking> asking() {
        var asking = new LinkedHashMap<String, Asking>();

        drivers.forEach(driver -> asking.put(name + "." + driver.name(),
                                             Asking.asking(driver.text("is").or(""),
                                                           asks(driver).stream()
                                                               .flatMap(ask -> ask.text("name")
                                                                                  .stream())
                                                               .toList())));
        opened().values()
              .forEach(found -> found.asking()
                                     .forEach(asking::putIfAbsent));

        return asking;
    }

    /// All processes from here down that belong to one system. A level that cannot be used stands for what is not known.
    Subsystem everything() {
        var below = new LinkedHashMap<String, Result<Member>>();

        subsystems.forEach((part, opened) -> opened.onFailure(why -> below.put(part, why.result()))
                                                   .onSuccess(found -> below.putAll(found.isApart()
                                                                                    ? Map.of()
                                                                                    : found.subsystem()
                                                                                           .members())));

        return own.with(below);
    }

    /// Whether every file could be read. Until then nothing can be said of what is missing.
    private boolean isWhole() {
        return own.isWhole() && subsystems.values()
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
        return Stream.of(Subsystem.repeated(items, Node::text).map(item -> refusal(Fault.PLACE,
                                                                                   item,
                                                                                   item.text() + ALREADY)),
                         items.stream().flatMap(this::unusable),
                         drivers.stream().flatMap(this::incomplete),
                         drivers.stream().flatMap(this::words),
                         Subsystem.repeated(drivers, Said::name).map(driver -> refusal(Fault.CHANGE_DRIVER,
                                                                                       driver.node(),
                                                                                       driver.name() + ALREADY)),
                         adapters().refusals(isWhole()).stream(),
                         isWhole()
                         ? between()
                         : Stream.<Refusal> empty())
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    /// Only a system has every process that another one can run.
    private Stream<Refusal> between() {
        var near = items.stream().filter(item -> known().containsKey(item.text())).toList();

        return Stream.of(near.stream().flatMap(this::inTwo),
                         kind.equals("system")
                         ? Stream.concat(near.stream(),
                                         own.parts().stream().limit(1)).flatMap(this::runsNoPart)
                         : Stream.<Refusal> empty(),
                         near.stream().flatMap(this::doesNotSay),
                         near.stream().flatMap(this::otherwise),
                         drivers.stream().flatMap(this::knownAsNobody),
                         drivers.stream().flatMap(this::asksForNoPart),
                         section.stream().flatMap(this::nobodyAsks),
                         section.stream().flatMap(this::doesNotAsk))
                     .flatMap(refusals -> refusals);
    }

    // ---- subsystems
    private Stream<Refusal> unusable(Node item) {
        return subsystems.get(item.text())
                         .fold(why -> Stream.of(refusal(Fault.SPECIFICATION,
                                                        item,
                                                        "this part is " + item.text() + ": " + why.message())),
                               opened -> opened.draft()
                                         ? Stream.of(refusal(Fault.NOT_FINAL,
                                                             item,
                                                             "this part is " + item.text()
                                                            + ", which is still a draft"))
                                         : Stream.empty());
    }

    /// A process that stands here directly is a part of this file.
    private Subsystem of(Node item) {
        return Option.option(known().get(item.text()))
                     .or(own);
    }

    private Stream<Refusal> inTwo(Node item) {
        return of(item).members()
                 .keySet()
                 .stream()
                 .flatMap(part -> homeOf(part).stream()
                                        .filter(first -> !first.equals(item.text()))
                                        .map(first -> refusal(Fault.PLACE,
                                                              item,
                                                              part
                                                             + " is a part of " + first
                                                             + " and of " + item.text()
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
                                                              + ", which is listed nowhere")));
    }

    private Stream<Refusal> doesNotSay(Node item) {
        return known().keySet()
                    .stream()
                    .flatMap(from -> shared(from,
                                            item.text()).stream()
                                           .filter(fact -> !of(item).saysThatItUses(fact, from))
                                           .map(fact -> refusal(Fault.PROMISE,
                                                                item,
                                                                item.text()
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
                                             item.text()).stream()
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
    private Stream<Refusal> knownAsNobody(Said driver) {
        var known = asking();

        return Member.texts(driver.fields(), "knownAs")
                     .filter(other -> !known.containsKey(other) || other.equals(name + "." + driver.name()))
                     .map(other -> refusal(Fault.CHANGE_DRIVER,
                                           driver.node(),
                                           driver.name() + " is known as " + other + ", and there is no such change driver below; write `<System>.<ChangeDriver>`" + Likeness.closest(other,
                                                                                                                                                                              known.keySet()
                                                                                                                                                                                   .stream()
                                                                                                                                                                                   .toList())
                                                                                                                                                                     .map(name -> "; did you mean " + name + "?")
                                                                                                                                                                     .or("")));
    }

    private Stream<Refusal> incomplete(Said driver) {
        var said = Keys.keys(driver.node().children(),
                             "DriverKey");
        var missing = SAID.stream().filter(key -> said.node(key)
                                                      .isEmpty()).toList();

        // whoever has other names below says all this there
        return missing.isEmpty() || said.node("known as").isPresent()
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
                                                                                               + ", which is listed nowhere" + Likeness.closest(name,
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
        return kind.equals("subsystem") || items.isEmpty() && own.parts()
                                                                 .isEmpty() && own.offers()
                                                                                  .isEmpty() || !isWhole()
               ? Option.none()
               : Option.some(Division.division(areas(),
                                               drivers.isEmpty()
                                               ? List.of()
                                               : Together.together(asked()).groups(processes(_ -> true)),
                                               Stream.concat(boundaries().stream(),
                                                             betweenSystems().stream())
                                                     .toList(),
                                               questions()));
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

    List<Area> areas() {
        return Stream.concat(known().keySet().stream().map(this::area),
                             subsystems.entrySet()
                                       .stream()
                                       .flatMap(entry -> entry.getValue()
                                                              .stream()
                                                              .filter(Opened::isApart)
                                                              .map(found -> system(entry.getKey(),
                                                                                   found.areas()))))
                     .toList();
    }

    /// A small system has its processes directly, and not one part of the same name.
    private static Area system(String name, List<Area> areas) {
        return areas.size() == 1 && areas.getFirst()
                                         .name()
                                         .equals(name)
               ? areas.getFirst()
               : Area.area(name,
                           List.of(),
                           List.of(),
                           List.of(),
                           areas);
    }

    private Area area(String name) {
        return Area.area(name,
                         processes(name::equals),
                         known().get(name).known().stream().filter(Member::isLife).map(Member::name).toList(),
                         known().get(name)
                              .offers()
                              .stream()
                              .map(Said::name)
                              .filter(_ -> !isApart() || !name.equals(this.name))
                              .filter(fact -> known().keySet()
                                                   .stream()
                                                   .noneMatch(user -> shared(name, user).contains(fact)))
                              .toList(),
                         List.of());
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

    /// Between two systems there are calls, and change drivers that are known to be the same.
    private List<Boundary> betweenSystems() {
        var systems = systems();
        var names = List.copyOf(systems.keySet());

        return IntStream.range(0,
                               names.size())
                        .boxed()
                        .flatMap(i -> names.stream()
                                           .skip(i + 1L)
                                           .map(other -> Boundary.boundary(names.get(i),
                                                                           other,
                                                                           Stream.of(calls(systems, names.get(i), other),
                                                                                     calls(systems, other, names.get(i)),
                                                                                     drivers.stream()
                                                                                            .flatMap(driver -> asksInBoth(driver,
                                                                                                                          systems.get(names.get(i)),
                                                                                                                          systems.get(other))))
                                                                                 .<Crossing> flatMap(crossings -> crossings)
                                                                                 .toList())))
                        .filter(boundary -> !boundary.crossings()
                                                     .isEmpty())
                        .toList();
    }

    private static Stream<Crossing> calls(Map<String, Opened> systems, String user, String of) {
        return systems.get(user)
                      .adapters()
                      .from(of)
                      .entrySet()
                      .stream()
                      .map(used -> Crossing.Calls.calls(user,
                                                        used.getKey(),
                                                        List.copyOf(used.getValue()),
                                                        systems.get(of)
                                                               .adapters()
                                                               .offer(used.getKey())
                                                               .stream()
                                                               .flatMap(offer -> Member.fields(offer.fields(),
                                                                                               "answers").stream())
                                                               .filter(answer -> answer.text("call")
                                                                                       .filter(used.getValue()::contains)
                                                                                       .isPresent())
                                                               .flatMap(answer -> answer.text("process")
                                                                                        .stream())
                                                               .distinct()
                                                               .toList()));
    }

    private static Stream<Crossing> asksInBoth(Said driver, Opened one, Opened other) {
        var names = Member.texts(driver.fields(), "knownAs").toList();
        var here = names.stream().filter(one.asking()::containsKey).map(one.asking()::get).toList();
        var there = names.stream().filter(other.asking()::containsKey).map(other.asking()::get).toList();

        return here.isEmpty() || there.isEmpty()
               ? Stream.empty()
               : Stream.of(Crossing.Asks.asks(driver.name(),
                                              here.getFirst().is(),
                                              Stream.concat(here.stream(),
                                                            there.stream())
                                                    .flatMap(asking -> asking.processes()
                                                                             .stream())
                                                    .toList()));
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
