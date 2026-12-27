package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

import static org.assertj.core.api.Assertions.assertThat;

/// Every case is one or two changes of an example; `|` stands for a line break.
class ReconciledTest {
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String NAMED = "- reconciliation: ReconciliationLog.record\n";

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        book-trip.ps.md;    when step issueTicket fails, undoing takePayment may fail
        book-group.ps.md;   when step confirmSeat fails, undoing takePayment may fail
        take-place.ps.md;   when step confirmPlace fails, undoing acceptOffer may fail
        cancel-class.ps.md; when step refundCredit fails, undoing refundCredit for another item may fail
        buy-ticket.ps.md;   ''
        reimburse-expense-claim.ps.md; when step
        """)
    void read_wantsSomebodyToBeTold_whenSomethingMayStay(String file, String message) throws IOException {
        var text = Files.readString(CORPUS.resolve(file));

        assertThat(text).contains(NAMED);
        assertThat(messages(text)).isEmpty();
        assertThat(messages(text.replace(NAMED, ""))).contains(message);
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        - reconciliation: ReconciliationLog.record; - reconciliation: ReconciliationLog.write; the reconciliation is ReconciliationLog.write, which is no call of this specification
        - takes: Unfinished; - takes: FlightId; the reconciliation is ReconciliationLog.record, which does not take `Unfinished`
        - takes: Unfinished|- can fail with: none; - takes: Unfinished|- can fail with: NotWritten; the reconciliation is ReconciliationLog.record, which can fail, and then nobody hears of it
        """)
    void read_refusesACallThatTellsNobody(String right, String wrong, String message) throws IOException {
        var text = Files.readString(CORPUS.resolve("book-group.ps.md"));

        assertThat(text).contains(right.replace('|', '\n'));
        assertThat(messages(text.replace(right.replace('|', '\n'), wrong.replace('|', '\n')))).containsOnlyOnce("PS138").contains(message);
    }

    /// One that cannot be undone and fails nowhere behind it leaves nothing for a person.
    @Test
    void read_asksNothing_whenNothingCanStay() throws IOException {
        assertThat(messages(Files.readString(CORPUS.resolve("lend-book.ps.md")))).isEmpty();
    }

    @Test
    void read_takesTheCallThatTheGuaranteesFileNames() throws IOException {
        var trip = Files.readString(CORPUS.resolve("book-trip.ps.md")).replace(NAMED, "");
        var start = trip.indexOf("### Adapter ReconciliationLog\n");
        var log = trip.substring(start, trip.length());
        var shared = Files.readString(CORPUS.resolve("Travel.guarantees.ps.md")).replace("## Contract\n", "## Contract\n" + NAMED).replace("## Entries\n", log + "## Entries\n");
        var said = LANGUAGE.read("book-trip.ps.md", trip.replace(log, ""), name -> name.startsWith("Travel") ? Option.some(shared) : sibling(name));

        assertThat(said.fold(Cause::message, _ -> "")).isEmpty();
    }

    private static Option<String> sibling(String name) {
        return Result.lift(() -> Files.readString(CORPUS.resolve(name))).option();
    }

    private static String messages(String text) {
        return LANGUAGE.read("case.ps.md", text, ReconciledTest::sibling).fold(Cause::message, _ -> "");
    }
}
