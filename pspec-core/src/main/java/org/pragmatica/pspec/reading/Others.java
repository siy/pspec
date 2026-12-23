package org.pragmatica.pspec.reading;

import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Call;
import org.pragmatica.pspec.model.Inverse;


/// The other specifications that one names: those its steps run, and those that undo something. `opened` says for each
/// of the first what it is or why it cannot be used, and `outputs` what each gives, if its file can be read at all;
/// `undoing` has the others, seen from outside.
record Others(Map<String, Result<Opened>> opened, Map<String, Option<String>> outputs, Map<String, Call> undoing) {
    private static final String WORDS = "-";

    /// `open` reads another specification with everything it runs in turn, `outline` only what it says itself. An
    /// inverse is not opened: two specifications may well undo each other.
    static Others others(Draft draft,
                         Map<String, Call> calls,
                         Fn1<Result<Opened>, String> open,
                         Fn1<Option<Outline>, String> outline) {
        var opened = runs(draft).distinct().collect(Collectors.toMap(name -> name, open::apply));
        var usable = opened.values().stream().flatMap(Result::stream).toList();
        var undoing = new HashMap<String, Call>();

        usable.forEach(one -> inverseOf(one.call()).flatMap(name -> Option.option(one.process().calls().get(name)))
                                       .onPresent(call -> undoing.put(call.name(),
                                                                      call)));
        Stream.concat(usable.stream().map(Opened::call),
                      calls.values().stream())
              .flatMap(call -> inverseOf(call).stream())
              .filter(Others::isSpecification)
              .distinct()
              .forEach(name -> undoing(name,
                                       outline,
                                       Set.of()).onPresent(call -> undoing.put(name, call)));
        var outputs = new HashMap<String, Option<String>>();

        opened.keySet()
              .forEach(name -> outline.apply(name)
                                      .onPresent(found -> outputs.put(name,
                                                                      found.draft().result().fact())));

        return new Others(opened, Map.copyOf(outputs), Map.copyOf(undoing));
    }

    /// The lists whose items each of them uses up one after another.
    Map<String, Set<String>> oneByOne() {
        return opened.values()
                     .stream()
                     .flatMap(Result::stream)
                     .collect(Collectors.toMap(one -> one.call()
                                                         .name(),
                                               Opened::oneByOne));
    }

    static boolean isSpecification(String name) {
        return name.contains(WORDS);
    }

    /// What a specification says about itself, without the files it names.
    record Outline(Draft draft, Map<String, Call> calls) {
        static Outline outline(Draft draft, Map<String, Call> calls) {
            return new Outline(draft, calls);
        }
    }

    /// Those of which not even the output is known.
    List<String> unreadable() {
        return opened.keySet()
                     .stream()
                     .filter(name -> !outputs.containsKey(name))
                     .sorted()
                     .toList();
    }

    private static Stream<String> runs(Draft draft) {
        return does(draft).filter(Others::isSpecification);
    }

    private static Stream<String> does(Draft draft) {
        return draft.steps()
                    .stream()
                    .flatMap(part -> switch (part) {
                                 case Draft.One one -> Stream.of(one);
                                 case Draft.Each each -> each.steps().stream();
                             })
                    .map(Draft.One::does);
    }

    private static Option<String> inverseOf(Call call) {
        return switch (call.inverse()) {
            case Inverse.By(String name) -> Option.some(name);
            case Inverse.OfTransaction(_, String name) -> Option.some(name);
            case Inverse.Absent _ -> Option.none();
        };
    }

    private static Option<Call> undoing(String name, Fn1<Option<Outline>, String> outline, Set<String> open) {
        return open.contains(name)
               ? Option.none()
               : outline.apply(name)
                        .map(found -> Call.call(name,
                                                found.draft().known().asked(),
                                                found.draft().result().fact(),
                                                found.draft().failures().names(),
                                                true,
                                                Inverse.Absent.UNSTATED,
                                                Set.of(),
                                                putBack(found,
                                                        outline,
                                                        with(open, name))));
    }

    /// The facts that its steps put back in place. An item that is put back is one of its list.
    private static Set<String> putBack(Outline found, Fn1<Option<Outline>, String> outline, Set<String> open) {
        return found.draft()
                    .steps()
                    .stream()
                    .flatMap(part -> switch (part) {
                                 case Draft.One one -> restored(one, found, outline, open);
                                 case Draft.Each each -> each.steps().stream().flatMap(one -> restored(one,
                                                                                                       found,
                                                                                                       outline,
                                                                                                       open)).map(fact -> fact.equals(each.item())
                                                                                                                          ? each.list()
                                                                                                                          : fact);
                             })
                    .collect(Collectors.toSet());
    }

    private static Stream<String> restored(Draft.One one,
                                           Outline found,
                                           Fn1<Option<Outline>, String> outline,
                                           Set<String> open) {
        var call = isSpecification(one.does())
                   ? undoing(one.does(), outline, open)
                   : Option.option(found.calls().get(one.does()));

        return call.stream()
                   .flatMap(done -> done.restores()
                                        .stream());
    }

    private static Set<String> with(Set<String> open, String name) {
        return Stream.concat(open.stream(),
                             Stream.of(name))
                     .collect(Collectors.toSet());
    }
}
