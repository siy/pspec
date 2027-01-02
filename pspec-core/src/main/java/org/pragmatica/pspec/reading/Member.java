package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Text;


/// A process, or the life of a thing in states, as a part of a subsystem. `content` is what its file says, `types` has what it
/// declares, `outputs` what each specification gives that it runs, and `records` the call that notes unfinished work, if its file or
/// the guarantees file names one.
record Member(String name,
              Fields content,
              boolean draft,
              Map<String, String> types,
              Map<String, Option<String>> outputs,
              Option<String> records) {
    static Member member(String name,
                         Fields content,
                         boolean draft,
                         Map<String, String> types,
                         Map<String, Option<String>> outputs,
                         Option<String> records) {
        return new Member(name, content, draft, types, outputs, records);
    }

    static List<Fields> fields(Fields of, String key) {
        return of.items(key)
                 .stream()
                 .filter(Fields.class::isInstance)
                 .map(Fields.class::cast)
                 .toList();
    }

    static Stream<String> texts(Fields of, String key) {
        return of.items(key)
                 .stream()
                 .filter(Text.class::isInstance)
                 .map(Text.class::cast)
                 .map(Text::text);
    }

    private Fields inside(String key) {
        return content.get(key)
                      .filter(Fields.class::isInstance)
                      .map(Fields.class::cast)
                      .or(Fields.NONE);
    }

    /// The states of a thing are no process: nobody asks for them, but for the processes that lead from one to another.
    boolean isLife() {
        return ! content.items("states")
                        .isEmpty();
    }

    private Stream<String> does() {
        return fields(content, "steps").stream()
                     .flatMap(step -> Stream.concat(Stream.of(step),
                                                    fields(step, "steps").stream()))
                     .flatMap(step -> step.text("does")
                                          .stream());
    }

    /// The other specifications that it runs, or that lead from one of its states to another.
    Set<String> runs() {
        return Stream.concat(does().filter(Others::isSpecification),
                             fields(content, "transitions").stream()
                                   .flatMap(transition -> transition.text("name")
                                                                    .stream()))
                     .collect(Collectors.toSet());
    }

    /// What it calls as steps, and not to undo something.
    List<Fields> calls() {
        var done = does().collect(Collectors.toSet());

        return fields(content, "calls").stream()
                     .filter(call -> call.text("name")
                                         .filter(done::contains)
                                         .isPresent())
                     .toList();
    }

    static boolean isChange(Fields call) {
        return call.text("effect")
                   .filter("changes"::equals)
                   .isPresent();
    }

    /// Its output, and what comes from a change that it makes. What it only looks up is given by somebody else.
    Set<String> gives() {
        return Stream.concat(inside("output").text("fact").stream(),
                             calls().stream().filter(Member::isChange).flatMap(call -> call.text("gives")
                                                                                           .stream()))
                     .collect(Collectors.toSet());
    }

    /// The facts that it takes, looks up, or gets from a specification that it runs, and the items of lists among them.
    Set<String> uses() {
        var used = new HashSet<String>();

        texts(inside("input"), "facts").forEach(used::add);
        does().flatMap(name -> Option.option(outputs.get(name))
                                     .flatMap(output -> output)
                                     .stream()).forEach(used::add);
        calls().forEach(call -> {
            texts(call, "takes").map(Node::rootOf)
                 .forEach(used::add);
            call.text("gives")
                .filter(_ -> !isChange(call))
                .onPresent(used::add);
        });
        fields(content, "facts").stream()
              .filter(fact -> fact.text("name")
                                  .filter(used::contains)
                                  .isPresent())
              .flatMap(fact -> fact.text("of")
                                   .stream())
              .toList()
              .forEach(used::add);

        return used;
    }

    static boolean isOfAdapter(Fields call) {
        return call.text("of")
                   .filter("adapter"::equals)
                   .isPresent();
    }

    /// The adapters that it calls, each with what is called of it, also to undo something or to record it for a person.
    Map<String, Set<String>> adapters() {
        var named = fields(content, "calls").stream()
                          .filter(Member::isOfAdapter)
                          .flatMap(call -> call.text("name")
                                               .stream());

        return Stream.concat(named,
                             records.filter(name -> name.contains("."))
                                    .stream())
                    .collect(Collectors.groupingBy(Node::rootOf,
                                                   Collectors.mapping(name -> name.substring(name.indexOf('.') + 1),
                                                                      Collectors.toSet())));
    }

    /// The adapters through which it changes something.
    Set<String> changes() {
        return calls().stream()
                    .filter(Member::isChange)
                    .flatMap(call -> call.text("name")
                                         .stream())
                    .map(Node::rootOf)
                    .collect(Collectors.toSet());
    }

    /// The change drivers that its file names, for the whole of it or for a rule or a call.
    Set<String> drivers() {
        return Stream.of(Stream.of(inside("about")),
                         fields(content, "rules").stream(),
                         fields(content, "calls").stream())
                     .flatMap(some -> some)
                     .flatMap(some -> some.text("driver")
                                          .stream())
                     .collect(Collectors.toSet());
    }
}
