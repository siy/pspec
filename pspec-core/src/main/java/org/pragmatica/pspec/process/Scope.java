package org.pragmatica.pspec.process;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.function.UnaryOperator;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Step;


/// Everything that is undone together when one step ends the process. When a step runs another specification and has
/// nothing to try instead, a failure inside it ends the outer process too, so its steps stand here in its place, among
/// the outer ones. A specification that has finished is undone as one, by its own inverse.
///
/// The steps of a `For each` stand behind it, once for all items. When one of them fails they stand there twice: for
/// the item that fails, whose finished steps are known, and for the others, which may have come to any point.
///
/// `level` says what the steps and facts of the innermost specification or `For each` are called here, and `declared`
/// has the calls of that specification. `items` has the names of the steps of each `For each`. `own` is added to the
/// name of a step of another specification that runs for one item.
public record Scope(Order order,
                    Map<String, Call> calls,
                    Level level,
                    Map<String, Call> declared,
                    Map<String, List<Repeat>> repeats,
                    Map<String, UnaryOperator<String>> items,
                    String own) {
    private static final String OF = " of ";
    /// In the name of a step of another specification that runs for the item that fails.
    static final String OF_THIS = OF + "this ";

    /// No name in a specification has this in it.
    static final String MARK = "@";

    public static Scope scope(Order order, Map<String, Call> calls) {
        return new Scope(order, calls, Level.PLAIN, calls, Map.of(), Map.of(), "").withLoops(order);
    }

    public static Scope scope(Process process) {
        return scope(process.order(), process.calls());
    }

    /// `step` is one of the innermost specification or `For each`.
    public Undo undo(Step step) {
        return find(step).map(failed -> Undo.undo(failed, order, calls, repeats))
                   .or(Undo.Fixed.NOTHING_TO_UNDO);
    }

    /// The steps that cannot be undone and may be done when `step` fails, although they could have waited for it. Inside a
    /// `For each` a step may be done for one item when another one fails. If it must come first for each item, nothing helps.
    public List<String> tooEarly(Step step) {
        return find(step).stream()
                   .flatMap(failed -> Undo.tooEarly(failed, order)
                                          .stream()
                                          .filter(early -> !comesFirstForItsItem(early, failed)))
                   .map(early -> early.name()
                                      .split(MARK, 2) [0]
                                      .split(OF, 2) [0])
                   .distinct()
                   .toList();
    }

    private boolean comesFirstForItsItem(Step early, Step failed) {
        return order.steps()
                    .stream()
                    .anyMatch(mine -> mine.name()
                                          .startsWith(early.name() + MARK) && order.isBefore(mine, failed));
    }

    /// The scope of the steps inside `step`, which runs `process`.
    public Scope inside(Step step, Process process) {
        return step.instead()
                   .isPresent()
               ? scope(process)
               : opened(step, process);
    }

    /// The same, also when another step is tried after `step`.
    Scope opened(Step step, Process process) {
        return find(step).map(outer -> opened(outer, step, process))
                   .or(scope(process));
    }

    /// What a step of the innermost specification is called here.
    String nameOf(Placed placed) {
        return placed.loop()
                     .map(loop -> items.get(level.names().apply(loop.name())))
                     .or(level.names())
                     .apply(placed.step().name());
    }

    /// The scope of the steps inside `step`, which does `each`.
    public Scope inside(Step step, Action.ForEach each) {
        return find(step).map(loop -> forOneItem(loop, each))
                   .or(scope(each.steps(),
                             declared));
    }

    /// Whether `process` can fail and leave a change in place that cannot be undone, so that a person must finish it.
    public static boolean mayNeedAPerson(Process process) {
        return endings(process).map(Ending::undo)
                      .anyMatch(Scope::needsAPerson);
    }

    /// `step` ends the process, and `undo` is what is undone then. When it fails inside another specification, `step` is the
    /// one that runs it.
    public record Ending(Step step, Undo undo) {
        public static Ending ending(Step step, Undo undo) {
            return new Ending(step, undo);
        }
    }

    /// Every way in which the process can fail, also inside a `For each` or another specification.
    public static Stream<Ending> endings(Process process) {
        return scope(process).endings(process.order());
    }

    private Stream<Ending> endings(Order steps) {
        return steps.steps()
                    .stream()
                    .flatMap(step -> Stream.concat(Stream.of(step)
                                                         .filter(Step::canFailProcess)
                                                         .map(one -> Ending.ending(one,
                                                                                   undo(one))),
                                                   endingsInside(step)));
    }

    private Stream<Ending> endingsInside(Step step) {
        return switch (step.action()) {
            case Action.ForEach each -> inside(step, each).endings(each.steps());
            case Action.Runs(_, Process inner) when step.canFailProcess() -> inside(step, inner).endings(inner.order()).map(ending -> Ending.ending(step,
                                                                                                                                                    ending.undo()));
            case Action.Runs _, Action.Calls _, Action.Applies _ -> Stream.empty();
        };
    }

    private static boolean needsAPerson(Undo undo) {
        return switch (undo) {
            case Undo.Fixed fixed -> fixed == Undo.Fixed.RECORDED_FOR_A_PERSON;
            case Undo.Reversed(_, List<String> unlessDone) -> !unlessDone.isEmpty();
        };
    }

    Option<Step> find(Step step) {
        return order.find(level.names().apply(step.name()));
    }

    List<Repeat> repeatsOf(Step step) {
        return repeats.getOrDefault(step.name(), List.of());
    }

    // ---- the steps of a repetition
    private Scope withLoops(Order steps) {
        return steps.steps()
                    .stream()
                    .reduce(this,
                            (scope, step) -> step.action() instanceof Action.ForEach each
                                             ? scope.withItems(step, each)
                                             : scope,
                            (one, _) -> one);
    }

    private Scope withItems(Step step, Action.ForEach each) {
        return find(step).map(loop -> forAllItems(loop, each))
                   .or(this);
    }

    private Scope forAllItems(Step loop, Action.ForEach each) {
        var taken = taken(order.steps());
        UnaryOperator<String> names = name -> free(name + own, "each " + each.item(), taken);
        var all = new HashMap<>(items);

        all.put(loop.name(), names);
        var copied = copied(loop,
                            each,
                            level(loop, each, names, ""),
                            Repeat.repeat(loop.name(), each.item(), false));

        return new Scope(copied.order, copied.calls, level, declared, copied.repeats, Map.copyOf(all), own);
    }

    private Scope forOneItem(Step loop, Action.ForEach each) {
        var others = items.get(loop.name());
        var mine = level(loop,
                         each,
                         name -> others.apply(name) + MARK + each.item(),
                         MARK);
        var copied = copied(loop,
                            each,
                            mine,
                            Repeat.repeat(loop.name(), each.item(), true));

        return new Scope(copied.order, copied.calls, mine, declared, copied.repeats, items, OF_THIS + each.item());
    }

    /// Each item has its own facts. The item itself is one of them, but a change that uses it up takes it out of the list.
    private Level level(Step loop, Action.ForEach each, UnaryOperator<String> names, String mark) {
        var inside = each.steps().steps().stream().flatMap(step -> step.gives()
                                                                       .stream()).collect(Collectors.toSet());
        var key = MARK + loop.name() + mark;

        return Level.level(names,
                           fact -> inside.contains(fact) || fact.equals(each.item())
                                   ? fact + key
                                   : level.facts()
                                          .apply(fact),
                           fact -> inside.contains(fact)
                                   ? fact + key
                                   : level.replaced()
                                          .apply(fact.equals(each.item())
                                                 ? each.list()
                                                 : fact),
                           call -> call + key);
    }

    private Scope copied(Step loop, Action.ForEach each, Level to, Repeat repeat) {
        var steps = each.steps()
                        .steps()
                        .stream()
                        .map(step -> collected(to.renamed(step,
                                                          loop.when()),
                                               loop,
                                               to.facts().apply(each.element())))
                        .toList();
        var names = steps.stream().map(Step::name).collect(Collectors.toSet());
        var before = new HashMap<String, Set<String>>();
        var path = new HashMap<>(repeats);

        order.before()
             .forEach((name, earlier) -> before.put(name,
                                                    earlier.contains(loop.name())
                                                    ? Level.both(earlier, names)
                                                    : earlier));
        each.steps()
            .steps()
            .forEach(step -> before.put(to.names().apply(step.name()),
                                        Level.both(Level.all(each.steps().before().get(step.name()),
                                                             to.names()),
                                                   order.before().get(loop.name()))));
        steps.forEach(step -> path.put(step.name(), with(repeatsOf(loop), repeat)));

        return new Scope(new Order(behind(loop, steps), Map.copyOf(before)),
                         callsWith(calls, declared, to),
                         level,
                         declared,
                         Map.copyOf(path),
                         items,
                         own);
    }

    /// The step that gives what is collected also gives the list.
    private static Step collected(Step step, Step loop, String element) {
        return step.gives()
                   .contains(element)
               ? Step.step(step.name(),
                           step.action(),
                           step.uses(),
                           Level.both(step.gives(), loop.gives()),
                           step.failures(),
                           step.when(),
                           step.fallback(),
                           step.instead(),
                           step.onlyFor(),
                           step.checks())
               : step;
    }

    private static <T> List<T> with(List<T> some, T last) {
        return Stream.concat(some.stream(),
                             Stream.of(last))
                     .toList();
    }

    /// All behind the `For each`, or each behind the same step for the other items, so that both keep their position.
    private List<Step> behind(Step loop, List<Step> steps) {
        var others = order.steps().stream().filter(step -> isDirectlyIn(loop, step)).toList();
        var all = new ArrayList<>(order.steps());

        if (others.isEmpty()) {
            all.addAll(all.indexOf(loop) + 1, steps);
        } else {
            IntStream.range(0, steps.size()).forEach(i -> all.add(all.indexOf(others.get(i)) + 1,
                                                                  steps.get(i)));
        }

        return List.copyOf(all);
    }

    private boolean isDirectlyIn(Step loop, Step step) {
        return ! repeatsOf(step).isEmpty() && repeatsOf(step).getLast()
                                                       .loop()
                                                       .equals(loop.name());
    }

    // ---- putting the steps of a specification in the place of the step that runs it
    private Scope opened(Step outer, Step step, Process process) {
        var around = order.steps()
                          .stream()
                          .filter(other -> other != outer && !Undo.isReplacedBy(other, outer, order))
                          .toList();
        var taken = taken(around);
        var shared = step.call().map(Scope::crossing).or(Set.of());
        var key = MARK + outer.name();
        var inner = Level.level(name -> free(name + own, step.name(), taken),
                                fact -> shared.contains(fact)
                                        ? level.facts()
                                               .apply(fact)
                                        : fact + key,
                                fact -> shared.contains(fact)
                                        ? level.replaced()
                                               .apply(fact)
                                        : fact + key,
                                call -> call + key);
        var inside = process.order().steps().stream().map(one -> inner.renamed(one, outer.when())).toList();
        var path = new HashMap<>(repeats);

        inside.forEach(one -> path.put(one.name(), repeatsOf(outer)));

        return new Scope(new Order(inPlaceOf(outer, inside, around),
                                   before(outer, inside, around, inner, process.order())),
                         callsWith(calls, process.calls(), inner),
                         inner,
                         process.calls(),
                         Map.copyOf(path),
                         items,
                         own).withLoops(process.order());
    }

    /// The facts that both specifications mean by their names.
    private static Set<String> crossing(Call call) {
        return Stream.concat(call.takes().stream(),
                             call.gives().stream())
                     .collect(Collectors.toSet());
    }

    private static Set<String> taken(List<Step> steps) {
        return steps.stream()
                    .flatMap(step -> Stream.concat(Stream.of(step.name()),
                                                   step.transaction().stream()))
                    .collect(Collectors.toSet());
    }

    private static String free(String name, String of, Set<String> taken) {
        return taken.contains(name)
               ? free(name + OF + of, of, taken)
               : name;
    }

    private List<Step> inPlaceOf(Step outer, List<Step> inside, List<Step> around) {
        return order.steps()
                    .stream()
                    .flatMap(step -> step == outer
                                     ? inside.stream()
                                     : Stream.of(step))
                    .filter(step -> inside.contains(step) || around.contains(step))
                    .toList();
    }

    private Map<String, Set<String>> before(Step outer,
                                            List<Step> inside,
                                            List<Step> around,
                                            Level inner,
                                            Order steps) {
        var before = new HashMap<String, Set<String>>();
        var insideNames = inside.stream().map(Step::name).collect(Collectors.toSet());

        around.forEach(step -> before.put(step.name(),
                                          order.isBefore(outer, step)
                                          ? Level.both(order.before().get(step.name()),
                                                       insideNames)
                                          : order.before()
                                                 .get(step.name())));
        steps.steps()
             .forEach(step -> before.put(inner.names().apply(step.name()),
                                         Level.both(Level.all(steps.before().get(step.name()),
                                                              inner.names()),
                                                    order.before().get(outer.name()))));

        return Map.copyOf(before);
    }

    private static Map<String, Call> callsWith(Map<String, Call> around, Map<String, Call> declared, Level level) {
        var all = new HashMap<>(around);

        declared.forEach((name, call) -> all.put(level.calls().apply(name),
                                                 level.renamed(call)));

        return Map.copyOf(all);
    }
}
