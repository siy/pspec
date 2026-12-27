package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;

import java.util.Arrays;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// Each case names the steps: `send` cannot be undone and gives `Sent`, `hold` can be undone and gives `Hold`, `look` changes
/// nothing and gives `Seen`. One that ends in `!` never fails. In brackets stands what it needs, and `if` makes it conditional. What may stay is
/// always told to a person here.
class TooEarlyTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String CALLS = """
        - send: Sent, cannot be undone
        - post: Posted, cannot be undone
        - hold: Hold, back
        - look: Seen,
        """;

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        send / hold;                  send cannot be undone, and may be done before it is known whether step hold fails; let it wait with `- needs: Hold`
        send! / look;                 send cannot be undone, and may be done before it is known whether step look fails; let it wait with `- needs: Seen`
        send / hold / look;           whether step hold fails, or step look fails; let it wait with `- needs: Hold`, and let it wait with `- needs: Seen`
        send / hold / look [Hold];    whether step look fails; let it wait with `- needs: Seen`
        send / hold if;               step hold fails; let its call take Hold and say `can do without: Hold`
        send! / post;                 send cannot be undone, and may be done before it is known whether step post fails; let it wait with `- needs: Posted`
        send / hold!;                 ''
        send [Hold] / hold;           ''
        send / hold [Sent];           ''
        send if / hold else;          ''
        send / post;                  ''
        """)
    void read_letsNothingBeDoneForGood_beforeWhatCanStillFail(String steps, String message) {
        var said = messages(file(steps));

        if (message.isEmpty()) {
            assertThat(said).isEmpty();
        } else {
            assertThat(said).containsOnlyOnce("PS137").contains(message);
        }
    }

    /// `hold` and `send` for each item, in one `For each` or in two.
    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        hold / send [Hold];               step hold fails for another item; do it in a `For each` of its own, over what this one collects
        send / hold;                      step hold fails for another item
        send / hold [Sent];               ''
        hold / next / send [Holds];       ''
        hold / next / send;               step hold fails; let it wait with `- needs: Holds`
        """)
    void read_letsNothingBeDoneForGood_beforeWhatCanStillFailForAnotherItem(String steps, String message) {
        var said = messages(eachFile(steps));

        if (message.isEmpty()) {
            assertThat(said).isEmpty();
        } else {
            assertThat(said).containsOnlyOnce("PS137").contains(message);
        }
    }

    /// Then there is nothing to wait for yet.
    @Test
    void read_saysWhatToCollect_whenAForEachCollectsNothing() {
        var advice = "collect what is given for each item there (`, collected as <Name>`), and ";

        assertThat(messages(collectingNothing("hold / next / send"))).contains("step hold fails; " + advice + "let this one wait with `- needs: <Name>`");
        assertThat(messages(collectingNothing("hold / send [Hold]"))).contains("step hold fails for another item; " + advice + "do this one in a `For each` of its own that needs `<Name>`");
    }

    private static String collectingNothing(String steps) {
        return eachFile(steps).replaceAll(", collected as \\w+", "");
    }

    private static String messages(String text) {
        return LANGUAGE.read("case.ps.md", text, _ -> Option.none()).fold(Cause::message, _ -> "");
    }

    private record Part(String name, boolean fails, String needs, String when) {
        static Part part(String text) {
            var needs = text.contains("[") ? text.replaceFirst(".*\\[(.*)].*", "$1") : "";
            var when = text.endsWith(" if") ? "x" : text.endsWith(" else") ? "y" : "";
            var name = text.split("[! ]")[0];

            return new Part(name, !text.contains("!"), needs, when);
        }

        String gives() {
            return line().split(": ")[1].split(",")[0];
        }

        private String line() {
            return CALLS.lines().filter(line -> line.startsWith("- " + name + ":")).findFirst().orElseThrow();
        }

        String call(String item) {
            var changes = !line().endsWith(",");

            return "#### %s\n- takes: %s\n- gives: %s\n- can fail with: %s\n- effect: %s\n".formatted(name, item, gives(), fails ? "No" + gives() : "none", changes ? "changes the store" : "none")
                   + (changes ? "- inverse: " + line().split(", ")[1] + "\n" : "");
        }

        String step(String level) {
            return level + " " + name + "\n- does: Store." + name + "\n"
                   + (needs.isEmpty() ? "" : "- needs: " + needs + "\n")
                   + (when.isEmpty() ? "" : "- runs when: Kind is " + when + "\n");
        }
    }

    private static Stream<Part> parts(String steps) {
        return Arrays.stream(steps.split(" / ")).filter(step -> !step.equals("next")).map(Part::part);
    }

    private static String file(String steps) {
        return head(steps, "- Kind: choice of x, y\n", "- fact: Kind\n", "Kind", parts(steps).map(part -> part.step("###")).collect(Collectors.joining()));
    }

    private static String eachFile(String steps) {
        var loops = Arrays.stream(steps.split(" / next / ")).map(loop -> {
            var given = parts(loop).map(Part::gives).toList();

            return "### For each Item of Items, collected as " + given.getFirst() + "s\n" + parts(loop).map(part -> part.step("####")).collect(Collectors.joining());
        }).collect(Collectors.joining());

        return head(steps, "- Items: list of Item\n- Item: reference, what it is\n- Holds: list of Hold\n- Sents: list of Sent\n", "- fact: Items\n", "Item", loops);
    }

    private static String head(String steps, String facts, String input, String item, String written) {
        var fails = parts(steps).filter(Part::fails).map(part -> "- No" + part.gives() + "\n").collect(Collectors.joining());

        return "---\nps: 1.0-pre.1\nkind: use case\nstate: final\norigin: authored\n---\n# Case\n\n## Input\n" + input
               + (fails.isEmpty() ? "" : "\n## Failures\n" + fails)
               + "\n## Steps\n" + written
               + "\n## Facts\n" + facts + parts(steps).map(part -> "- " + part.gives() + ": reference, what it is\n").collect(Collectors.joining())
               + "\n## Contract\n- reconciliation: Log.record\n### Adapter Log\n#### record\n- takes: Unfinished\n- can fail with: none\n- effect: changes something\n### Adapter Store\n" + parts(steps).map(part -> part.call(item)).collect(Collectors.joining())
               + (steps.contains("hold") ? "#### back\n- takes: Hold\n- can fail with: none\n- effect: changes something\n" : "");
    }
}
