package org.pragmatica.pspec.tree;

import java.util.List;
import java.util.Set;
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
import org.pragmatica.pspec.process.Undo;
import org.pragmatica.pspec.tree.Canvas.Item;

import static org.pragmatica.pspec.tree.Words.words;


/// Draws a process as a tree: the steps in order, how each can fail, and what is undone then.
record ProcessTree(Canvas canvas, Process process, Order order, Set<String> output) {
    static ProcessTree processTree(Canvas canvas, Process process, Order order, Set<String> output) {
        return new ProcessTree(canvas, process, order, output);
    }

    static Result<String> draw(Spec spec) {
        return spec.process()
                   .toResult(TreeError.NO_ORDER)
                   .filter(TreeError.CHANGE_AROUND_LOOP, ProcessTree::canShowUndo)
                   .map(process -> draw(spec, process));
    }

    private static boolean canShowUndo(Process process) {
        return process.order()
                      .steps()
                      .stream()
                      .allMatch(step -> canShowUndo(step,
                                                    process.order()));
    }

    private static boolean canShowUndo(Step step, Order order) {
        if (! (step.action() instanceof Action.ForEach(_, Order items))) {
            return true;
        }

        var changesInside = items.steps().stream().anyMatch(item -> item.change()
                                                                        .isPresent());
        var canFail = items.steps().stream().anyMatch(Step::canFailProcess);
        var changedAround = order.steps()
                                 .stream()
                                 .anyMatch(other -> other.change()
                                                         .isPresent() && !order.isBefore(step, other));

        return ! changesInside
               && !(canFail && changedAround);
    }

    private static String draw(Spec spec, Process process) {
        var canvas = Canvas.canvas(spec.title() + (spec.draft()
                                                   ? "  (draft)"
                                                   : ""));
        var tree = processTree(canvas, process, process.order(), process.output());

        canvas.items(Stream.of(tree.request(process.request()),
                               tree.flow(Flow.flow(process.order(),
                                                   process.output())),
                               tree.result())
                           .flatMap(List::stream)
                           .toList(),
                     "");

        return canvas.text();
    }

    private List<Item> request(Request request) {
        if (request.fields().isEmpty()) {
            return List.of();
        }

        var items = request.items()
                           .stream()
                           .map(nested -> text("each " + words(nested.item()) + ": " + words(nested.fields(),
                                                                                             ", ")))
                           .toList();

        return List.of((prefix, last) -> headed(prefix,
                                                last,
                                                "check the input: " + words(request.fields(), ", "),
                                                request.failure().stream().toList(),
                                                items));
    }

    private List<Item> result() {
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
                              waits)
                          .filter(note -> !note.isEmpty())
                          .toList();
        var below = Stream.of(step.checks().stream().map(this::check).toList(),
                              inside(step),
                              undo(step),
                              instead(step))
                          .flatMap(List::stream)
                          .toList();

        return headed(prefix,
                      last,
                      words(step.name()) + (notes.isEmpty()
                                            ? ""
                                            : "  (" + String.join("; ", notes) + ")"),
                      step.failures(),
                      below);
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
        return step.action() instanceof Action.ForEach(_, Order items)
               ? processTree(canvas, process, items, Set.of()).flow(Flow.flow(items, Set.of()))
               : List.of();
    }

    private List<Item> instead(Step step) {
        return step.instead()
                   .flatMap(order::find)
                   .map(next -> (Item)(prefix, last) -> instead(next, prefix, last))
                   .stream()
                   .toList();
    }

    private int instead(Step next, String prefix, boolean last) {
        return headed(prefix,
                      last,
                      "if that fails, instead:",
                      List.of(),
                      List.of((inner, end) -> step(next, "", inner, end)));
    }

    private List<Item> undo(Step step) {
        return step.canFailProcess()
               ? undoText(Undo.undo(step,
                                    order,
                                    process.calls())).map(text -> text("when it fails, " + text))
                         .stream()
                         .toList()
               : List.of();
    }

    private static Option<String> undoText(Undo undo) {
        return switch (undo) {
            case Undo.Fixed.NOTHING_TO_UNDO -> Option.none();
            case Undo.Fixed.RECORDED_FOR_A_PERSON -> Option.some("nothing is undone; what was done is recorded for a person");
            case Undo.Reversed(List<Undo.Reversal> reversals, List<String> unlessDone) -> Option.some(reversed(reversals,
                                                                                                               unlessDone)).filter(text -> !text.isEmpty());
        };
    }

    private static String reversed(List<Undo.Reversal> reversals, List<String> unlessDone) {
        var names = reversals.stream().map(ProcessTree::reversal).toList();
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

    private static String reversal(Undo.Reversal reversal) {
        if (!reversal.stated()) {
            return words(reversal.name()) + " (no way to undo it is stated)";
        }

        return words(reversal.name()) + (reversal.certain()
                                         ? ""
                                         : " if done") + (reversal.unlessDone()
                                                                  .isEmpty()
                                                          ? ""
                                                          : " unless " + words(reversal.unlessDone(), " or ")
                                                           + " is done") + (reversal.mayFail()
                                                                                    .isEmpty()
                                                                            ? ""
                                                                            : " (may fail: " + String.join(", ",
                                                                                                           reversal.mayFail())
                                                                             + ")");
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
