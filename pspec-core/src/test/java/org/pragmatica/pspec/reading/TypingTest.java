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

/// A value stands only where its type can. Every case is one change of a valid example.
class TypingTest {
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final Language LANGUAGE = Language.language().unwrap();

    @Test
    void read_looksAtAFormula_ofARuleThatDoesNotSayWhatItGives() throws IOException {
        var claim = Files.readString(CORPUS.resolve("reimburse-expense-claim.ps.md"));

        assertThat(claim).contains("- LineAmountInRur: `ExpenseLine.amount * ExchangeRate`");
        assertThat(messages("reimburse-expense-claim.ps.md", claim.replace("`ExpenseLine.amount * ExchangeRate`", "`ExpenseLine.amount * ExpenseLine.units`"))).contains("PS125 LineAmountInRur: this is decimal number, and LineAmountInRur is amount in RUR");
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        | 2 | gold       | 0.00 EUR  |;       | 2 | gold | 0.00 USD |;       PS122 `0.00 USD` is no amount in EUR; write it like `15.00 EUR`
        | 2 | gold       | 0.00 EUR  |;       | 2 | gold | 0.00 |;           PS122 `0.00` is no amount in EUR; write it like `15.00 EUR`
        | 2 | gold       | 0.00 EUR  |;       | 2 | gold | nothing |;        PS122 `nothing` is no amount in EUR; write it like `15.00 EUR`
        | 2 | gold       | 0.00 EUR  |;       | 2 | gold | any |;            PS122 `any` is a question; the column Deposit is an answer, and needs one value
        | 2 | gold       | 0.00 EUR  |;       | 2 | gold | |;                PS122 `Deposit` has an empty cell; `any` says that the value does not matter
        | 2 | gold       | 0.00 EUR  |;       | 2 | platinum | 0.00 EUR |;   PS122 `platinum` is none of the cases basic, gold
        | 2 | gold       | 0.00 EUR  |;       | 2 | not platinum | 0.00 EUR |; PS122 `platinum` is none of the cases basic, gold
        | 2 | gold       | 0.00 EUR  |;       | 2 | not over basic | 0.00 EUR |; PS122 `not over basic` cannot be asked; `not` takes a value
        | 2 | gold       | 0.00 EUR  |;       | 2 | not at least basic | 0.00 EUR |; PS122 `not at least basic` cannot be asked; `not` takes a value
        | 2 | gold       | 0.00 EUR  |;       | 2 | at least basic | 0.00 EUR |; PS122 `at least basic` asks for an order, which MemberTier does not have
        | 2 | gold       | 0.00 EUR  |;       | 2 | gold       | at least 0.00 EUR |; PS122 `at least 0.00 EUR` is a question
        | 2 | gold       | 0.00 EUR  |;       | 2 | over basic | 0.00 EUR |; PS122 `over basic` asks for an order, which MemberTier does not have
        | 2 | gold       | 0.00 EUR  |;       | 2 | gold | MemberId |;       PS122 `MemberId` is no amount in EUR; write it like `15.00 EUR`
        | 2 | gold       | 0.00 EUR  |;       | 2 | gold | Nobody |;         PS114 Nobody is used here and declared nowhere
        - MemberId: value text;               - MemberId: value txet;        PS123 `txet` is no type; the types are `text`,
        - MemberId: value text;               - MemberId: value amount;      PS123 `amount` is no type; the types are `text`,
        id RentalId, bike BikeId;             id RentalId, bike string;      PS123 `string` is no type; the types are `text`,
        - member: text,;                      - member: string,;             PS123 `string` is no type; the types are `text`,
        - member: text,;                      - member: whole number,;       PS122 `whole number` cannot become MemberId, which is text
        exactly 6 characters;                 exactly six characters;        PS122 `six characters` is no value
        smallest amount 0.01;                 smallest amount tiny;          PS122 `tiny` is no decimal number; write it like `1.50`
        - EUR: currency, smallest amount 0.01; - EUR: money;                 PS122 `money` is no value; text is written in quotes
        """)
    void read_refuses_aValueOfAnotherType(String right, String wrong, String message) throws IOException {
        assertRefused("rent-bike.ps.md", right, wrong, message);
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        issue-invoice.ps.md; | rate | reverseCharge |; | rat | reverseCharge |;  PS114 LineVatTreatment has no field for the column rat
        issue-invoice.ps.md; InvoiceLine.category | Vat; InvoiceLine.kind | Vat; PS114 InvoiceLine has no field for the column InvoiceLine.kind
        issue-invoice.ps.md; | 0%   | yes; | 0    | yes;                         PS122 `0` is no rate; write it like `5%`
        issue-invoice.ps.md; | 0%   | yes; | 0%   | true;                        PS122 `true` is no yes or no; write it like `yes`
        issue-invoice.ps.md; not Ruritania; not VatNumberLimit;                  PS122 `VatNumberLimit` is no text; write it like `"..."`, in quotes
        issue-invoice.ps.md; | 2025-12-20  |; | 20.12.2025  |;                   PS122 `20.12.2025` is no date; write it like `2026-03-01`
        rent-bike.ps.md;     - at most once per: MemberId, RentalRequestedAt; - at most once per: BikeId; PS124 Payments.hold happens at most once per BikeId, which is not there yet when step holdDeposit starts
        rent-bike.ps.md;     - at most once per: MemberId, RentalRequestedAt; - at most once per: StartedRental; PS124 Payments.hold happens at most once per StartedRental, which is not there yet when step holdDeposit starts
        """)
    void read_refuses_whatDoesNotFit(String file, String right, String wrong, String message) throws IOException {
        assertRefused(file, right, wrong, message);
    }

    @ParameterizedTest
    @CsvSource(delimiter = '^', quoteCharacter = '~', textBlock = """
        ("a", 1) ^ PS122 `("a", 1)` has 2 values, and an item of Parts has 3
        ("a", 1.5, yes) ^ PS122 `1.5` is no whole number; write it like `15`
        "a" ^ PS122 `"a"` is no list; write `empty`, or `(a, b), (c, d)`
        ("a", 1, yes), ("b", 2, no) ^ ~~
        empty ^ ~~
        """)
    void read_looksInsideLists(String cell, String message) {
        assertThat(messages("probe.ps.md", """
            ---
            ps: 1.0-pre.1
            kind: use case
            state: draft
            origin: authored
            ---
            # Probe
            ## Facts
            - Parts: list of Part
            - Part: record of name text, count whole number, last yes or no
            - Total: value whole number
            ## Rules
            ### CountParts
            - kind: first-match table
            - gives: Total

            | # | Parts | Total |
            |---|---|---|
            | 1 | %s | 1 |
            | 2 | any | 2 |
            """.formatted(cell))).isEqualTo(message.isEmpty() ? "" : "probe.ps.md:19: " + message);
    }

    @Test
    void read_takesTheValue_ofAFactOrANamedValue() throws IOException {
        var text = Files.readString(CORPUS.resolve("rent-bike.ps.md"));

        assertThat(messages("rent-bike.ps.md", text.replace("| 2 | gold       | 0.00 EUR  |", "| 2 | gold | Free |").replace("- EUR: currency", "- Free: 0.00 EUR\n- EUR: currency"))).isEmpty();
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        amount in EUR, configured; ~~
        exchange rate to EUR, configured; ~~
        zone, configured; ~~
        amount in EUR, configured 5.00 EUR; PS102 a configured value states its type only
        money, configured; PS123 `money` is no type
        """)
    void read_takesAConfiguredValue_withItsType(String value, String message) throws IOException {
        var said = messages("rent-bike.ps.md", Files.readString(CORPUS.resolve("rent-bike.ps.md")).replace("- EUR: currency", "- Cap: " + value + "\n- EUR: currency"));

        assertThat(said.isEmpty()).isEqualTo(message.isEmpty());
        assertThat(said).contains(message);
    }

    private static void assertRefused(String file, String right, String wrong, String message) throws IOException {
        var text = Files.readString(CORPUS.resolve(file));

        assertThat(text).contains(right);
        assertThat(messages(file, text.replaceFirst(java.util.regex.Pattern.quote(right), java.util.regex.Matcher.quoteReplacement(wrong)))).contains(": " + message);
    }

    /// The open questions of a draft count too.
    private static String messages(String file, String text) {
        return LANGUAGE.read(file, text, name -> Option.some(CORPUS.resolve(name)).filter(Files::exists).map(path -> Result.lift(() -> Files.readString(path)).unwrap()))
                       .fold(Cause::message, spec -> spec.questions().stream().map(Cause::message).filter(message -> !message.contains(" PS136 ")).collect(java.util.stream.Collectors.joining("\n")));
    }
}
