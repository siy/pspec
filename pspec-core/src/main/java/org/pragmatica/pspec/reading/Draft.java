package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Condition;
import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.model.Inverse;
import org.pragmatica.pspec.model.Request;
import org.pragmatica.pspec.model.Rule;


/// What a file says. Names are only names here; they may point at nothing.
record Draft(String title,
             Request request,
             Known known,
             Declared declared,
             Map<String, Rule> rules,
             List<Invariant> invariants,
             List<Part> steps,
             Result result,
             Listed failures,
             Inverse inverse) {
    /// `asked` holds the facts of the request and its trigger, `given` also the items of lists among them, `named` the
    /// named values, and `optional` what the input may leave out.
    record Known(Set<String> asked, Set<String> given, Set<String> named, Set<String> optional) {
        static Known known(Set<String> asked, Set<String> given, Set<String> named, Set<String> optional) {
            return new Known(asked, given, named, optional);
        }
    }

    /// A field of the output, and the fact or the part of one that it shows. `optional` says that it may be missing there.
    record Named(String field, String path, boolean optional, int line) {
        static Named named(String field, String path, boolean optional, int line) {
            return new Named(field, path, optional, line);
        }

        String name() {
            return Node.rootOf(path);
        }
    }

    record Result(Option<String> fact, List<Named> uses, int line) {
        static Result result(Option<String> fact, List<Named> uses, int line) {
            return new Result(fact, uses, line);
        }
    }

    record Listed(List<String> names, int line) {
        static Listed listed(List<String> names, int line) {
            return new Listed(names, line);
        }
    }

    sealed interface Part {
        String name();
        int line();
    }

    record One(String name,
               String does,
               Option<Condition> when,
               boolean fallback,
               List<String> needs,
               Option<String> instead,
               List<String> onlyFor,
               int line) implements Part {
        static One one(String name,
                       String does,
                       Option<Condition> when,
                       boolean fallback,
                       List<String> needs,
                       Option<String> instead,
                       List<String> onlyFor,
                       int line) {
            return new One(name, does, when, fallback, needs, instead, onlyFor, line);
        }
    }

    record Each(String name, String item, String list, Option<String> collected, List<One> steps, int line) implements Part {
        static Each each(String name, String item, String list, Option<String> collected, List<One> steps, int line) {
            return new Each(name, item, list, collected, steps, line);
        }
    }

    /// Where a step stands, also one inside a `For each`.
    int line(String step) {
        return steps().stream()
                    .flatMap(part -> switch (part) {
                                 case One one -> Stream.of(one);
                                 case Each each -> each.steps().stream();
                             })
                    .filter(one -> one.name()
                                      .equals(step))
                    .mapToInt(One::line)
                    .findFirst()
                    .orElse(1);
    }

    static Draft draft(Node root) {
        return new Draft(root.first("Title").map(title -> title.text()
                                                               .substring(1)
                                                               .strip()).or(""),
                         Drafting.request(root),
                         Drafting.known(root),
                         Declared.declared(root),
                         Rules.rules(root),
                         Invariants.invariants(root),
                         Drafting.steps(root),
                         Drafting.result(root),
                         Drafting.failures(root),
                         Drafting.inverse(root));
    }
}
