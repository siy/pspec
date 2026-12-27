package org.pragmatica.pspec.tree;

import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Invariant;
import org.pragmatica.pspec.model.Request;
import org.pragmatica.pspec.model.Rule;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.process.Flow;
import org.pragmatica.pspec.process.Order;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.process.Scope;
import org.pragmatica.pspec.process.Undo;
import org.pragmatica.pspec.tree.Canvas.Item;

import static org.pragmatica.pspec.tree.Words.words;


/// Draws a process as a tree: the steps in order, how each can fail, and what is undone then.
record ProcessTree(Canvas canvas, Scope scope, Order order) {
    static ProcessTree processTree(Canvas canvas, Scope scope, Order order) {
        return new ProcessTree(canvas, scope, order);
    }

    static Result<String> draw(Spec spec) {
        return spec.process()
                   .toResult(TreeError.NO_ORDER)
                   .map(process -> draw(spec, process));
    }

    private static String draw(Spec spec, Process process) {
        var canvas = Canvas.canvas(spec.title() + (spec.draft()
                                                   ? "  (draft)"
                                                   : ""));
        var tree = processTree(canvas, Scope.scope(process), process.order());

        canvas.items(Stream.of(tree.request(process.request(),
                                            List.of()),
                               tree.flow(Flow.flow(process.order(),
                                                   process.output())),
                               tree.result(process))
                           .flatMap(List::stream)
                           .toList(),
                     "");

        return canvas.text();
    }

    /// `more` goes below the line, or stands alone when nothing is asked for by name.
    private List<Item> request(Request request, List<Item> more) {
        if (request.fields().isEmpty()) {
            return more;
        }

        var items = Stream.concat(request.items()
                                         .stream()
                                         .map(nested -> text("each " + words(nested.item())
                                                            + ": " + words(nested.fields(),
                                                                           ", "))),
                                  more.stream())
                          .toList();

        return List.of((prefix, last) -> headed(prefix,
                                                last,
                                                "check the input: " + words(request.fields(), ", "),
                                                request.failure().stream().toList(),
                                                items));
    }

    private List<Item> result(Process process) {
        return process.result()
                      .map(fact -> text("result: " + words(fact)))
                      .stream()
                      .toList();
    }

    // ---- the flow
    private List<Item> flow(Flow flow) {
        return switch (flow) {
            case Flow.Single(Step step) -> List.of((prefix, last) -> step(step, "", prefix, last));
            case Flow.Sequence(List<Flow> parts) -> parts.stream().flatMap(part -> flow(part).stream()).toList();
            case Flow.OneOf(List<Flow> branches) -> List.of((prefix, last) -> headed(prefix,
                                                                                     last,
                                                                                     "one of these:",
                                                                                     List.of(),
                                                                                     branches(branches)));
            case Flow.Parallel(List<Flow> branches, List<String> gives) -> List.of((prefix, last) -> parallel(branches,
                                                                                                              gives,
                                                                                                              prefix,
                                                                                                              last));
            case Flow.Loose(List<Flow.Waiting> steps, List<String> gives) -> List.of((prefix, last) -> loose(steps,
                                                                                                             gives,
                                                                                                             prefix,
                                                                                                             last));
        };
    }

    private int parallel(List<Flow> branches, List<String> gives, String prefix, boolean last) {
        canvas.line(prefix, last, "at the same time:", List.of());

        return canvas.join(canvas.items(branches(branches), below(prefix, last)), words(gives, ", "), prefix, last);
    }

    private int loose(List<Flow.Waiting> steps, List<String> gives, String prefix, boolean last) {
        canvas.line(prefix, last, "each as soon as it can:", List.of());
        var ends = canvas.items(steps.stream().map(this::waiting).toList(),
                                below(prefix, last));

        return canvas.join(IntStream.range(0,
                                           steps.size())
                                    .filter(i -> steps.get(i)
                                                      .last())
                                    .mapToObj(ends::get)
                                    .toList(),
                           words(gives, ", "),
                           prefix,
                           last);
    }

    private Item waiting(Flow.Waiting waiting) {
        var names = waiting.waitsFor().stream().map(Step::name).toList();

        return (prefix, last) -> step(waiting.step(),
                                      names.isEmpty()
                                      ? ""
                                      : "waits for: " + words(names, ", "),
                                      prefix,
                                      last);
    }

    private List<Item> branches(List<Flow> branches) {
        return branches.stream()
                       .map(this::branch)
                       .toList();
    }

    private Item branch(Flow flow) {
        var items = flow(flow);

        return items.size() == 1
               ? items.getFirst()
               : (prefix, last) -> inOrder(items, prefix, last);
    }

    private int inOrder(List<Item> items, String prefix, boolean last) {
        canvas.line(prefix, last, "in this order:", List.of());

        return canvas.items(items,
                            below(prefix, last))
                     .getLast();
    }

    // ---- one step
    private int step(Step step, String waits, String prefix, boolean last) {
        var notes = Stream.of(step.when().map(when -> "if " + words(when)).or(""),
                              rule(step),
                              step.isIrreversible()
                              ? "cannot be undone"
                              : "",
                              step.opened().flatMap(_ -> step.call()).map(call -> "see " + call.name()).or(""),
                              waits)
                          .filter(note -> !note.isEmpty())
                          .toList();
        var below = Stream.of(step.checks().stream().map(this::check).toList(),
                              inside(step),
                              step.opened().isPresent()
                              ? List.<Item> of()
                              : undo(step),
                              instead(step))
                          .flatMap(List::stream)
                          .toList();

        return headed(prefix,
                      last,
                      heading(step) + (notes.isEmpty()
                                       ? ""
                                       : "  (" + String.join("; ", notes) + ")"),
                      step.opened().isPresent()
                      ? List.of()
                      : step.failures(),
                      below);
    }

    /// The steps of a `For each` stand below it, so one that collects nothing needs no more of a name here.
    private static String heading(Step step) {
        return step.action() instanceof Action.ForEach each && each.element()
                                                                   .isEmpty()
               ? "for each " + words(each.item())
               : words(step.name());
    }

    private static String rule(Step step) {
        return step.action() instanceof Action.Applies(Rule rule)
               ? rule.cases()
                     .or("by rule " + words(rule.name()))
               : "";
    }

    private Item check(Invariant invariant) {
        return (prefix, last) -> canvas.line(prefix,
                                             last,
                                             "only if: " + words(invariant.name()),
                                             invariant.failure().stream().toList());
    }

    private List<Item> inside(Step step) {
        return switch (step.action()) {
            case Action.ForEach each -> processTree(canvas, scope.inside(step, each), each.steps()).flow(Flow.flow(each.steps(),
                                                                                                                   Set.of()));
            case Action.Runs(_, Process inner) -> opened(step, inner);
            case Action.Calls _, Action.Applies _ -> List.of();
        };
    }

    /// Another specification, from its input to its last step. What it can fail with stands where it fails.
    private List<Item> opened(Step step, Process inner) {
        var tree = processTree(canvas, scope.inside(step, inner), inner.order());

        return Stream.concat(request(inner.request(),
                                     undo(step)).stream(),
                             tree.flow(Flow.flow(inner.order(),
                                                 inner.output())).stream())
                     .toList();
    }

    private List<Item> instead(Step step) {
        return step.instead()
                   .flatMap(order::find)
                   .map(next -> (Item)(prefix, last) -> instead(step, next, prefix, last))
                   .stream()
                   .toList();
    }

    private int instead(Step step, Step next, String prefix, boolean last) {
        return headed(prefix,
                      last,
                      step.onlyFor()
                          .isEmpty()
                      ? "if that fails, instead:"
                      : "if it fails with " + String.join(" or ", step.onlyFor()) + ", instead:",
                      List.of(),
                      List.of((inner, end) -> step(next, "", inner, end)));
    }

    private List<Item> undo(Step step) {
        return step.canFailBeforeItStarts()
               ? undoText(scope.undo(step)).map(text -> text(fails(step) + ", " + text))
                         .stream()
                         .toList()
               : List.of();
    }

    /// A failure with a fallback ends nothing, so nothing is undone then.
    private static String fails(Step step) {
        return step.instead()
                   .isPresent() && !step.ending()
                                        .isEmpty()
               ? "when it fails with " + String.join(" or ", step.ending())
               : "when it fails";
    }

    private static Option<String> undoText(Undo undo) {
        return switch (undo) {
            case Undo.Fixed.NOTHING_TO_UNDO -> Option.none();
            case Undo.Fixed.RECORDED_FOR_A_PERSON -> Option.some("nothing is undone; what was done is recorded for a person");
            case Undo.Reversed(List<Undo.Part> parts, List<String> unlessDone) -> Option.some(reversed(parts, unlessDone)).filter(text -> !text.isEmpty());
        };
    }

    private static String reversed(List<Undo.Part> parts, List<String> unlessDone) {
        var names = parts.stream().map(ProcessTree::part).toList();
        var undo = names.isEmpty()
                   ? ""
                   : "undo " + (names.size() > 1
                                ? "in this order: "
                                : "") + String.join(", ", names);

        return unlessDone.isEmpty()
               ? undo
               : "if " + words(unlessDone, " or ")
                + " is already done, nothing is undone" + (undo.isEmpty()
                                                           ? ""
                                                           : "; otherwise " + undo);
    }

    private static String part(Undo.Part part) {
        return switch (part) {
            case Undo.ForEach(String item, List<Undo.Part> parts) -> "for each " + words(item) + " from the last (" + parts.stream().map(ProcessTree::part).collect(Collectors.joining(", ")) + ")";
            case Undo.Reversal reversal -> reversal(reversal);
        };
    }

    private static String reversal(Undo.Reversal reversal) {
        if (!reversal.stated()) {
            return words(reversal.name()) + " (no way to undo it is stated)";
        }

        return words(reversal.name()) + (reversal.certain()
                                         ? ""
                                         : " if done") + unless(reversal.unlessDone()) + stays(reversal.unlessNotUndone()) + (reversal.mayFail()
                                                                                                                                      .isEmpty()
                                                                                                                              ? ""
                                                                                                                              : " (may fail: " + String.join(", ",
                                                                                                                                                             reversal.mayFail())
                                                                                                                               + ")");
    }

    private static String stays(List<List<String>> ways) {
        return ways.isEmpty()
               ? ""
               : ways.stream()
                     .map(ProcessTree::staysAfter)
                     .collect(Collectors.joining(" or ",
                                                 " (not when ",
                                                 ")"));
    }

    private static String staysAfter(List<String> way) {
        var before = way.subList(0, way.size() - 1);

        return (before.isEmpty()
                ? ""
                : words(before, " and ") + isDone(before.size()) + " and ")
             + "undoing " + words(way.getLast())
             + " fails";
    }

    private static String unless(List<List<String>> ways) {
        return ways.isEmpty()
               ? ""
               : ways.stream()
                     .map(steps -> words(steps, " and ") + isDone(steps.size()))
                     .collect(Collectors.joining(" or ", " unless ", ""));
    }

    private static String isDone(int steps) {
        return switch (steps) {
            case 1 -> " is done";
            case 2 -> " are both done";
            default -> " are all done";
        };
    }

    // ---- pieces
    private Item text(String text) {
        return (prefix, last) -> canvas.line(prefix, last, text, List.of());
    }

    private int headed(String prefix, boolean last, String text, List<String> failures, List<Item> items) {
        int row = canvas.line(prefix, last, text, failures);

        canvas.items(items, below(prefix, last));

        return row;
    }

    private static String below(String prefix, boolean last) {
        return prefix + (last
                         ? "   "
                         : "│  ");
    }
}
