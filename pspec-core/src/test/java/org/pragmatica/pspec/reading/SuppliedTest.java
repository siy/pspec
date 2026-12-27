package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// A fact that a step uses is there whenever the step runs. What cannot be known is not said.
class SuppliedTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String PROBE = """
        ---
        ps: 1.0-pre.1
        kind: use case
        state: draft
        origin: authored
        ---
        # Probe
        ## Input
        - note: text, optional becomes Note
        - tier: choice, required becomes Tier
        - paid: yes or no, required becomes Paid
        - count: whole number, required becomes Count
        - country: text, required becomes Country
        - lines: list, required becomes Lines
        ## Output
        - fact: Done
        %1$s
        ## Steps
        %2$s
        ## Facts
        - Note: value text
        - Tier: choice of basic, silver, gold
        - Paid: value yes or no
        - Count: value whole number
        - Country: value text
        - Line: value text
        - Lines: list of Line
        - Fee: reference, what it is
        - Mark: reference, what it is
        - Marks: list of Mark
        - Seen: reference, what it is
        ## Contract
        ### Adapter Desk
        #### fee
        - takes: Count
        - gives: Fee
        - can fail with: NoFee
        - effect: none
        #### mark
        - takes: Count
        - gives: Mark
        - can fail with: none
        - effect: none
        #### use
        - takes: Fee
        - can fail with: none
        - effect: none
        #### note
        - takes: Note
        - can fail with: none
        - effect: none
        #### ship
        - takes: Fee, Note
        - can do without: Fee, Note
        - can fail with: none
        - effect: none
        #### look
        - takes: Count
        - can fail with: none
        - effect: none
        ## Invariants
        ### FeeIsThere
        - must hold: Fee is present
        ### FeeWhenPaid
        - when: Paid is yes and Fee is present and Mark is present
        - must hold: `Fee != Mark`
        ### FeeDiffers
        - when: Fee is present and Mark is present
        - must hold: `Fee != Mark`
        """;

    /// Steps are separated by `/`: a name, what it does, and its keys, separated by commas.
    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        a fee / b use;                                                                          ''
        a fee, runs when: Tier is gold / b use;                                                 step b uses Fee, which no step gives when Tier is basic
        a fee, runs when: Tier is not gold / b use;                                             step b uses Fee, which no step gives when Tier is gold
        a fee, runs when: Tier is basic or silver / c fee, runs when: Tier is gold / b use;     ''
        a fee, runs when: Tier is basic / c fee, runs when: Tier is gold / b use;               step b uses Fee, which no step gives when Tier is silver
        a fee, runs when: Tier is basic / c fee, runs when: Tier is not basic / b use;          ''
        a fee, runs when: Tier is gold / b use, runs when: Tier is gold;                        ''
        a fee, runs when: Tier is gold / b use, runs when: Tier is silver;                      step b uses Fee, which no step gives whenever it runs
        a fee, runs when: Tier is gold / b use, runs when: Tier is silver or gold;              step b uses Fee, which no step gives when Tier is silver
        a fee, runs when: Paid is yes / b use;                                                  step b uses Fee, which no step gives when Paid is no
        a fee, runs when: Paid is yes / c fee, runs when: Paid is no / b use;                   ''
        a fee, runs when: Note is present / b use;                                              step b uses Fee, which no step gives when Note is missing
        a fee, runs when: Note is present / c fee, runs when: Note is missing / b use;          ''
        a fee, runs when: `Count > 3` / b use;                                                  step b uses Fee, which no step gives when `Count > 3` does not hold
        a fee, runs when: `Count > 3` / b use, runs when: `Count > 3`;                          ''
        a fee, runs when: `Count > 3` / b use, runs when: `Count > 5`;                          ''
        a fee, runs when: Tier is gold / b use, runs when: Paid is yes;                         ''
        a fee, runs when: Tier is gold and Paid is yes / b use;                                 step b uses Fee, which no step gives when Paid is no
        a fee, runs when: Tier is gold and Paid is yes / b use, runs when: Tier is gold;        ''
        a fee, runs when: Tier is gold / b use, runs when: Tier is gold and Paid is yes;        ''
        a fee, runs when: Tier is gold / b use, runs when: Tier is basic and Paid is yes;       step b uses Fee, which no step gives whenever it runs
        a fee, runs when: Tier is gold / b use, runs when: Fee is present;                      ''
        a fee, runs when: Tier is gold / b look, runs when: Fee is missing;                     ''
        a fee, runs when: Tier is gold / b use, runs when: Fee is missing;                      step b uses Fee, which no step gives whenever it runs
        a fee, runs when: Tier is gold / b look, needs: Fee;                                    step b uses Fee, which no step gives when Tier is basic
        a fee, runs when: Tier is gold / b look, needs: FeeIsThere;                             ''
        a fee, runs when: Tier is gold / m mark / b look, needs: FeeWhenPaid;                   ''
        a fee, runs when: Tier is gold / m mark / b look, needs: FeeDiffers;                    ''
        a fee, if it fails: try c / c fee, runs when: as fallback / b use;                      ''
        a fee, if it fails: try c / c look, runs when: as fallback / b use;                     step b uses Fee, which no step gives when step a fails
        a look, if it fails: try c / c fee, runs when: as fallback / b use;                     step b uses Fee, which no step gives when step a does not fail
        a fee, if it fails: try c / c use, runs when: as fallback;                              step c uses Fee, which no step gives whenever it runs
        a fee, runs when: Tier is gold, if it fails: try c / c fee, runs when: as fallback / b use; step b uses Fee, which no step gives when Tier is basic
        m mark, runs when: Tier is gold / a fee, runs when: Mark is present / b use;            step b uses Fee, which no step gives when Tier is basic
        m mark, runs when: Tier is gold / a fee, runs when: Mark is present / c fee, runs when: Mark is missing / b use; ''
        a fee, runs when: Tier is gold / b use / d use;                                         step b uses Fee, which no step gives when Tier is basic
        b note;                                                                                 step b uses Note, which the input may leave out
        b note, runs when: Note is present;                                                     ''
        b note, runs when: Tier is gold;                                                        ''
        b note, runs when: Note is missing;                                                     step b uses Note, which the input may leave out
        a fee, runs when: Tier is gold / b ship;                                                ''
        """)
    void read_asks_whenAFactIsNotAlwaysThere(String steps, String message) {
        assertThat(missing("", steps(steps, "###"))).isEqualTo(message);
    }

    @Test
    void read_looks_insideForEach() {
        assertThat(missing("", steps("a fee, runs when: Tier is gold", "###") + each("b use"))).isEqualTo("step b uses Fee, which no step gives when Tier is basic");
        assertThat(missing("", each("a fee, runs when: Tier is gold / b use"))).isEqualTo("step b uses Fee, which no step gives when Tier is basic");
        assertThat(missing("", each("a fee, runs when: Tier is gold / b use, runs when: Tier is gold"))).isEmpty();
        assertThat(missing("", steps("a fee, runs when: Tier is gold", "###") + each("b use, runs when: Tier is gold"))).isEmpty();
    }

    @Test
    void read_looks_atTheOutput() {
        assertThat(missing("- fee: Fee", steps("a fee, runs when: Tier is gold", "###"))).isEqualTo("the output uses Fee, which no step gives when Tier is basic");
        assertThat(missing("- fee: Fee", steps("a fee", "###"))).isEmpty();
        assertThat(missing("- note: Note", steps("a fee", "###"))).isEqualTo("the output uses Note, which the input may leave out");
        assertThat(missing("- note: Note, optional", steps("a fee", "###"))).isEmpty();
        assertThat(missing("- fee: Fee, optional", steps("a fee, runs when: Tier is gold", "###"))).isEmpty();
    }

    @Test
    void read_refuses_optional_whenTheOutputAlwaysHasIt() {
        assertThat(missing("- fee: Fee, optional", steps("a fee", "###"))).isEqualTo("the output says that Fee may be missing, and it is always there; leave `optional` out");
        assertThat(missing("- tier: Tier, optional", steps("a fee", "###"))).isEqualTo("the output says that Tier may be missing, and it is always there; leave `optional` out");
    }

    @Test
    void read_refuses_whenTheOutputItselfMayBeMissing() throws IOException {
        var text = Files.readString(Path.of("..", "language", "corpus", "price-parcel.ps.md"));
        var parcel = Files.readString(Path.of("..", "language", "corpus", "send-parcel.ps.md")).replaceFirst("(?s)- fact: SentParcel\n.*?\n\n", "- fact: %s\n\n");

        assertThat(messages(text)).isEmpty();
        assertThat(messages(text.replace("## Output\n- fact: Postage", "## Output\n- fact: Postge"))).contains("PS111 the output is Postge, which nothing gives; let a step give it, or say under it which fields it has");
        assertThat(messages(parcel.formatted("Label"))).isEmpty();
        assertThat(messages(parcel.formatted("NoteCard"))).contains("PS133 the output is NoteCard, which no step gives when DriverNote is missing; the caller must always get it");
        assertThat(messages(parcel.formatted("DriverNote"))).contains("PS133 the output is DriverNote, which the input may leave out; the caller must always get it");
    }

    private static String messages(String text) {
        return LANGUAGE.read("parcel.ps.md", text, _ -> Option.none()).fold(Cause::message, _ -> "");
    }

    @Test
    void read_accepts_anOptionalInputThatAnInvariantDemands() {
        var demanded = PROBE + "### NoteGiven\n- must hold: Note is present\n- else: problem NoteMissing\n";

        assertThat(missing(demanded, "", steps("b note", "###"))).isEmpty();
        assertThat(missing(demanded.replace("- must hold: Note is present", "- when: Paid is yes\n- must hold: Note is present"), "", steps("b note", "###"))).startsWith("step b uses Note");
    }

    @Test
    void read_refuses_aCallThatCanDoWithoutWhatItDoesNotTake() {
        var text = PROBE.formatted("", steps("a fee / b use", "###"));

        assertThat(LANGUAGE.read("probe.ps.md", text.replace("- can do without: Fee, Note", "- can do without: Fee, Mark"), _ -> Option.none()).map(spec -> spec.questions().stream().map(Cause::message).toList()).unwrap())
            .anyMatch(message -> message.contains("PS126 Desk.ship can do without Mark, which it does not take"));
    }

    /// The gap that this was written for.
    @Test
    void read_refuses_anInvoiceWithoutAStatusForNoVatNumber() throws IOException {
        var invoice = Files.readString(Path.of("..", "language", "corpus", "issue-invoice.ps.md"));
        var gone = invoice.replaceFirst("### assumeNoVatNumber\\n- runs when: VatNumber is missing\\n- does: NoVatNumber\\n\\n", "");

        assertThat(gone).isNotEqualTo(invoice);
        assertThat(invoiceMessages(invoice)).isEmpty();
        assertThat(invoiceMessages(gone)).contains("uses VatNumberStatus, which no step gives when VatNumber is missing").containsOnlyOnce("PS133");
    }

    private static String invoiceMessages(String text) {
        return LANGUAGE.read("issue-invoice.ps.md", text, name -> Option.option(sibling(name))).fold(Cause::message, _ -> "");
    }

    private static String sibling(String name) {
        try {
            return Files.readString(Path.of("..", "language", "corpus", name));
        } catch (IOException missing) {
            return null;
        }
    }

    private static String each(String steps) {
        return "### For each Line of Lines, collected as Marks\n#### m2\n- does: Desk.mark\n" + steps(steps, "####");
    }

    private static String steps(String steps, String heading) {
        return Stream.of(steps.split(" / ")).map(step -> step(step.strip(), heading)).collect(Collectors.joining());
    }

    private static String step(String step, String heading) {
        var keys = step.split(", ");
        var name = keys[0].split(" ");

        return heading + " " + name[0] + "\n" + Stream.of(keys).skip(1).filter(key -> key.startsWith("runs")).map(key -> "- " + key + "\n").collect(Collectors.joining())
               + "- does: Desk." + name[1] + "\n" + Stream.of(keys).skip(1).filter(key -> !key.startsWith("runs")).map(key -> "- " + key + "\n").collect(Collectors.joining());
    }

    /// A step that cannot be put in order would hide what is asked here.
    private static String missing(String output, String steps) {
        return missing(PROBE, output, steps);
    }

    private static String missing(String probe, String output, String steps) {
        var said = LANGUAGE.read("probe.ps.md", probe.formatted(output, steps), _ -> Option.none())
                           .fold(cause -> List.of("NOT READ " + cause.message()), spec -> spec.questions().stream().map(Cause::message).toList());

        assertThat(said).noneMatch(message -> message.contains(" PS2") || message.startsWith("NOT READ"));
        return said.stream().filter(message -> message.contains("PS133")).map(message -> message.replaceFirst("^.* PS133 ", "").replaceFirst("; let .*", "")).collect(Collectors.joining("\n"));
    }
}
