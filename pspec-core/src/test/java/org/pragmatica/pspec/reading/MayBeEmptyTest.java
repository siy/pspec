package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

import static org.assertj.core.api.Assertions.assertThat;

/// Every case is a change of `compare-offers.md`; `|` stands for a line break.
class MayBeEmptyTest {
    private static final Path OFFERS = Path.of("..", "language", "corpus", "compare-offers.md");
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String REFUSED = "PS139 `min of Offers.price` has no value when Offers is empty";

    @Test
    void read_refuses_whenNobodySaysThatThereIsAnItem() throws IOException {
        assertThat(said(offers())).isEmpty();
        assertThat(said(maybeNone())).contains(REFUSED).contains("PS139 `max of Offers.arrivesOn` has no value when Offers is empty");
    }

    @ParameterizedTest
    @ValueSource(strings = {"count of Offers > 0", "count of Offers >= 1", "count of Offers.price != 0", "0 < count of Offers", "count of Offers = 2"})
    void read_accepts_whenAnInvariantSaysSo(String holds) throws IOException {
        assertThat(said(maybeNone(), holds, "")).doesNotContain("PS139");
    }

    @ParameterizedTest
    @ValueSource(strings = {"count of Offers >= 0", "count of Offers < 5", "5 - count of Offers > 0", "count of Carriers.name >= 0"})
    void read_refuses_whenAnInvariantSaysSomethingElse(String holds) throws IOException {
        assertThat(said(maybeNone(), holds, "")).contains(REFUSED);
    }

    /// One that fails counts only before the step that asks for it.
    @Test
    void read_wantsTheFailureBeforeTheStep() throws IOException {
        var failing = maybeNone().replace("- NoAnswer\n\n", "- NoAnswer\n- NoOffers\n\n");

        assertThat(said(failing, "count of Offers > 0", "- else: fails with NoOffers\n")).contains(REFUSED);
        assertThat(said(failing.replace("- does: CompareOffers\n", "- does: CompareOffers\n- needs: Some\n"), "count of Offers > 0", "- else: fails with NoOffers\n")).isEmpty();
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        - does: CompareOffers; - runs when: `count of Offers > 0`|- does: CompareOffers;      false
        - does: CompareOffers; - runs when: `count of Carriers > 0`|- does: CompareOffers;    true
        """)
    void read_looksAtTheConditionOfTheStep(String right, String other, boolean isRefused) throws IOException {
        assertThat(said(maybeNone().replace(right, other.replace('|', '\n'))).contains("PS139")).isEqualTo(isRefused);
    }

    /// Then some carriers give nothing, and perhaps none does.
    @Test
    void read_refuses_whenTheStepThatGivesTheItemsMayNotRun() throws IOException {
        assertThat(said(offers().replace("- does: CarrierDesk.ask\n", "- does: CarrierDesk.ask\n- runs when: `Carrier.name != \"none\"`\n"))).contains(REFUSED);
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        min of Offers;        name the field, such as `min of Offers.price`
        any of Offers.price;  takes yes or no, and this is amount in EUR
        """)
    void read_saysWhichFieldCouldBeMeant(String expression, String message) throws IOException {
        assertThat(said(offers().replace("min of Offers.price", expression))).contains("PS125").contains(message);
    }

    private static String offers() throws IOException {
        return Files.readString(OFFERS);
    }

    private static String maybeNone() throws IOException {
        return offers().replace(", at least one else", " else");
    }

    private static String said(String text, String holds, String otherwise) {
        return said(text.replace("## Steps\n", "## Invariants\n### Some\n- must hold: `" + holds + "`\n" + otherwise + "\n## Steps\n"));
    }

    private static String said(String text) {
        return LANGUAGE.read("case.md", text, _ -> Option.none()).fold(Cause::message, _ -> "");
    }
}
