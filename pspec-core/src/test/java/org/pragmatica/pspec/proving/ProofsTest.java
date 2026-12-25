package org.pragmatica.pspec.proving;

import org.junit.jupiter.api.BeforeAll;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.Assumptions;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.reading.Language;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// What follows from the rules. These tests need Z3; where tests run for everybody they may not be left out.
class ProofsTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final Solver SOLVER = Solver.installed(Option.option(System.getenv("PSPEC_SOLVER")).or("z3"));
    private static final String PROBE = """
        ---
        ps: 1.0-pre.1
        kind: use case
        state: draft
        origin: authored
        ---
        # Probe
        ## Steps
        ### work
        - does: Work
        ## Facts
        - Answer: value %s
        ## Named values
        - Limit: 100.00 EUR
        - Par: exchange rate to EUR, 2
        %s## Rules
        ### Work
        - kind: formulas
        - gives: Answer
        - Answer: `%s`, %s
        ## Invariants
        ### Right
        - must hold: %s
        ### Wrong
        - must hold: %s
        """;

    @BeforeAll
    static void needsASolver() {
        Assumptions.assumeTrue(System.getenv("CI") != null || SOLVER.answer("(check-sat)").isSuccess(), "no solver is installed");
    }

    /// The same cases as in WorkingTest, where the tool works them out by itself. The solver has to come to the same end.
    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        amount in EUR; Price * Count - Other; exact; Price=9.99 EUR,Count=3,Other=0.50 EUR; 1.00 EUR; 29.47 EUR
        amount in EUR; Price * Share; rounded half up to 0.01; Price=0.50 EUR,Share=5%; 1.00 EUR; 0.03 EUR
        amount in EUR; Price * Share; rounded half even to 0.01; Price=0.50 EUR,Share=5%; 1.00 EUR; 0.02 EUR
        amount in EUR; Price * Share; rounded down to 0.01; Price=0.50 EUR,Share=5%; 1.00 EUR; 0.02 EUR
        amount in EUR; Price / 3; rounded up to 0.05; Price=1.00 EUR; 1.00 EUR; 0.35 EUR
        amount in EUR; Price - Other; rounded half up to 1; Price=1.00 EUR,Other=3.50 EUR; 1.00 EUR; -3.00 EUR
        amount in EUR; Price / 3 * 3; exact; Price=1.00 EUR; 2.00 EUR; 1.00 EUR
        amount in EUR; Foreign * Exchange; rounded half up to 0.01; Foreign=19.99,Exchange=4.3215; 1.00 EUR; 86.39 EUR
        amount in EUR; min(Price, Other, Limit); exact; Price=300.00 EUR,Other=200.00 EUR; 1.00 EUR; 100.00 EUR
        amount in EUR; max(Price, Other); exact; Price=1 300.00 EUR,Other=200.00 EUR; 1.00 EUR; 1300.00 EUR
        amount in EUR; Foreign * Par; exact; Foreign=1.25; 1.00 EUR; 2.50 EUR
        decimal number; Price / Other; exact; Price=3.00 EUR,Other=2.00 EUR; 1; 1.5
        decimal number; Price / Exchange; exact; Price=3.00 EUR,Exchange=2; 1; 1.5
        decimal number; (Weight + 1) * 2; exact; Weight=1.5; 1; 5
        rate; Share + 5%; exact; Share=2.5%; 1%; 7.5%
        whole number; days between Since and Due; exact; Since=2026-02-27,Due=2026-03-01; 1; 2
        whole number; days between Since and Due; exact; Since=2026-03-01,Due=2026-02-27; 1; -2
        whole number; days between Due and day of At in UTC; exact; Due=2026-03-01,At=2026-03-01T23:30:00Z; 1; 0
        date; Due + 2 weeks; exact; Due=2026-01-31; 2026-03-03; 2026-02-14
        date and time in UTC; At + 1 day; exact; At=2026-03-28T12:00:00Z; 2026-03-29T11:00:00Z; 2026-03-29T12:00:00Z
        yes or no; Price > Limit; exact; Price=100.00 EUR; yes; no
        yes or no; Price >= Limit; exact; Price=100.00 EUR; no; yes
        yes or no; weekday of Due = sunday; exact; Due=2026-03-01; no; yes
        yes or no; Share = 0.05; exact; Share=5%; no; yes
        """)
    void proofs_workOutTheSame(String type, String expression, String rounding, String values, String said, String gives) {
        var named = Stream.of(values.split(",(?=[A-Z])")).map(value -> "- " + value.replace("=", ": ") + "\n").collect(Collectors.joining());

        assertThat(findings("probe.ps.md", PROBE.formatted(type, named, expression, rounding, isAnswer(gives), isAnswer(said))))
            .contains("Right: proved")
            .contains("Wrong: can break\n    Answer is " + gives);
    }

    private static String isAnswer(String value) {
        if (value.equals("yes") || value.equals("no")) {
            return "Answer is " + value;
        }

        return "`Answer = " + (value.startsWith("-") ? value.replaceAll("-[\\d.]+", "0") + " - " + value.substring(1) : value) + "`";
    }

    @Test
    void proofs_followFromTheRules_ofCompleteSpecifications() throws IOException {
        assertThat(findings("issue-invoice.ps.md", corpus("issue-invoice.ps.md"))).contains("TotalsAddUp: proved for lists of up to 3 items", "ReverseChargeOnlyAbroad: proved for lists of up to 3 items", "DiscountWithinLine: rests on what is called");
        assertThat(findings("reimburse-expense-claim.ps.md", corpus("reimburse-expense-claim.ps.md"))).contains("ExcessAddsUp: proved for lists of up to 3 items", "ReimbursedWithinLimit: proved\n", "BigClaimReviewed: rests on what is called", "LineClaimedOnce: not known\n    not looked at: groups of items");
        assertThat(findings("rent-bike.ps.md", corpus("rent-bike.ps.md"))).isEqualTo("DepositNotNegative: proved");
    }

    /// Each change breaks what was proved before, and nothing else.
    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        rent-bike.ps.md;     | 0.00 EUR  |;                             | -5.00 EUR |;                         DepositNotNegative;      MemberTier is gold
        price-parcel.ps.md;  | 1 | at least FreeFrom |;                  | 1 | over FreeFrom |;                   LargeOrdersFree;         OrderValue is 50.00 EUR
        issue-invoice.ps.md; `net + vat`, exact;                         `net + vat`, rounded half up to 1;    TotalsAddUp;             InvoiceTotals: net is
        issue-invoice.ps.md; `net + vat`, exact;                         `net + net * rate`, exact;            TotalsAddUp;             InvoiceTotals: net is
        issue-invoice.ps.md; | 1 | business  | not Ruritania |;          | 1 | business  | any           |;    ReverseChargeOnlyAbroad; BuyerCountry is "RR"
        reimburse-expense-claim.ps.md; `min(amountInRur, allowed)`;      `max(amountInRur, allowed)`;          ReimbursedWithinLimit;   LineCap of item 1 is
        reimburse-expense-claim.ps.md; where excess is over 0.00 RUR;    where excess is over 1.00 RUR;        ExcessAddsUp;            ClaimTotals: excess is
        """)
    void proofs_nameTheCase_inWhichARuleBreaksAnInvariant(String file, String right, String wrong, String invariant, String about) throws IOException {
        var text = withoutExamples(corpus(file));

        assertThat(text).contains(right);
        assertThat(findings(file, text)).contains(invariant + ": proved");
        assertThat(findings(file, text.replace(right, wrong))).containsPattern(invariant + ": (can|may) break\n").contains("    " + about);
    }

    /// One item is enough here, and every record has a line.
    @Test
    void proofs_giveTheShortestCase() throws IOException {
        var invoice = withoutExamples(corpus("issue-invoice.ps.md")).replace("| 1 | business  | not Ruritania |", "| 1 | business  | any           |");

        assertThat(findings("issue-invoice.ps.md", invoice)).contains("    BuyerKind is business\n", "    BuyerCountry is \"RR\"", "    LineVatTreatment of item 1: rate is 0%, reverseCharge is yes\n").doesNotContain("item 2");
    }

    /// The case is real when nothing was left out.
    @Test
    void proofs_sayWhatWasLeftOut_whenACaseMayBeNone() throws IOException {
        var claim = withoutExamples(corpus("reimburse-expense-claim.ps.md")).replace("`min(amountInRur, allowed)`", "`max(amountInRur, allowed)`");

        assertThat(findings("reimburse-expense-claim.ps.md", claim)).contains("ReimbursedWithinLimit: may break\n    unless this rules it out: ").contains("LineClaimedOnce");
        assertThat(findings("rent-bike.ps.md", withoutExamples(corpus("rent-bike.ps.md")).replace("| 0.00 EUR  |", "| -5.00 EUR |"))).contains("DepositNotNegative: can break\n");
    }

    @Test
    void proofs_doNotKnowWhichOfSeveralRulesGivesAFact() throws IOException {
        var bike = withoutExamples(corpus("rent-bike.ps.md"));
        int at = bike.indexOf("### DepositAmount");
        var rule = bike.substring(at, bike.indexOf("\n## ", at));
        var text = bike.replace(rule, rule + "\n" + rule.replace("### DepositAmount", "### WinterDeposit") + "\n")
                       .replace("- does: DepositAmount\n", "- runs when: MemberTier is basic\n- does: DepositAmount\n\n### priceInWinter\n- runs when: MemberTier is gold\n- does: WinterDeposit\n");

        assertThat(findings("rent-bike.ps.md", text)).startsWith("DepositNotNegative: may break\n    unless this rules it out: Deposit, which several rules give");
    }

    /// From what cannot be, everything follows. That is no proof.
    @Test
    void proofs_sayThatInvariantsContradict() throws IOException {
        var text = corpus("chrono.ps.md").replace("### PickupInSeason", "### PickupEarly\n- must hold: `PickupDate < 2026-02-01`\n- else: problem PickupOutOfSeason\n\n### PickupInSeason");

        assertThat(findings("chrono.ps.md", text)).contains("NoSundayPickup: cannot hold together with the others\n    these cannot all hold: ").contains("PickupEarly");
    }

    @Test
    void proofs_sayThatAConditionNeverHolds() throws IOException {
        var text = corpus("rent-bike.ps.md").replace("- must hold: `Deposit >= 0.00 EUR`", "- when: `Deposit > 50.00 EUR`\n- must hold: `Deposit < 0.00 EUR`");

        assertThat(findings("rent-bike.ps.md", text)).isEqualTo("DepositNotNegative: its condition never holds");
    }

    @Test
    void proofs_sayThatAnInvariantNeverRefuses() throws IOException {
        var text = corpus("chrono.ps.md").replace("### PickupInSeason", "### PickupThisCentury\n- must hold: `PickupDate >= 2001-01-01`\n- else: problem PickupOutOfSeason\n\n### PickupInSeason");

        assertThat(findings("chrono.ps.md", text)).contains("PickupThisCentury: never refuses anything");
    }

    /// The largest is one of the items and none is above it, whatever kind of value it is.
    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        record of price amount in EUR; amount in EUR; max of Bids.price; Best = max of Bids.price; Best = min of Bids.price
        record of price amount in EUR; amount in EUR; max of Bids.price - min of Bids.price; Best >= 0.00 EUR; Best > 0.00 EUR
        record of on date; date; max of Bids.on; Best >= min of Bids.on; Best > min of Bids.on
        record of n whole number; whole number; max of Bids.n; Best * count of Bids >= sum of Bids.n; Best > sum of Bids.n
        value amount in EUR; amount in EUR; min of Bids; Best <= max of Bids; Best >= max of Bids
        """)
    void proofs_knowTheSmallestAndTheLargest(String bid, String best, String formula, String right, String wrong) {
        assertThat(findings("bids.ps.md", bids(bid, best, formula, right, wrong, "")))
            .contains("Right: proved for lists of up to 3 items")
            .contains("Wrong: can break\n    Best is ");
    }

    /// Where only the step sees to it that there is an item, an empty list is no case. A case with an item is one.
    @Test
    void proofs_doNotTakeAnEmptyListForACase() {
        var text = bids("record of price amount in EUR", "amount in EUR", "max of Bids.price", "Best >= min of Bids.price", "Best > min of Bids.price", "- runs when: `count of Bids > 0`\n");
        var onlyTheStep = text.replaceAll("(?s)### Some\n.*?(?=### Right)", "");

        assertThat(findings("bids.ps.md", onlyTheStep)).contains("Right: may break\n    unless this rules it out: an empty list has no `max of Bids.price`").contains("Wrong: can break");
    }

    /// `at least one` in the input is enough.
    @Test
    void proofs_knowThatTheInputHasAnItem() throws IOException {
        var offers = corpus("compare-offers.ps.md") + "\n## Invariants\n### InOrder\n- must hold: `Comparison.lowest <= max of Offers.price`\n";

        assertThat(findings("compare-offers.ps.md", offers)).isEqualTo("InOrder: proved for lists of up to 3 items");
    }

    private static String bids(String bid, String best, String formula, String right, String wrong, String step) {
        return """
            ---
            ps: 1.0-pre.1
            kind: use case
            state: draft
            origin: authored
            ---
            # Pick
            ## Input
            - fact: Bids
            ## Steps
            ### pick
            %6$s- does: Pick
            ## Facts
            - Bids: list of Bid
            - Bid: %1$s
            - Best: value %2$s
            ## Rules
            ### Pick
            - kind: formulas
            - gives: Best
            - Best: `%3$s`, exact
            ## Invariants
            ### Some
            - must hold: `count of Bids > 0`
            - else: problem NoBids
            ### Right
            - must hold: `%4$s`
            ### Wrong
            - must hold: `%5$s`
            """.formatted(bid, best, formula, right, wrong, step);
    }

    @Test
    void solver_saysHowToGetOne_whenThereIsNone() {
        assertThat(Solver.installed("no-such-solver").answer("(check-sat)").fold(org.pragmatica.lang.Cause::message, text -> text)).contains("`no-such-solver` cannot be run", "PSPEC_SOLVER");
    }

    private static String corpus(String file) throws IOException {
        return Files.readString(CORPUS.resolve(file));
    }

    private static String withoutExamples(String text) {
        return text.replaceAll("(?s)\n#### Examples\n.*?(?=\n##)", "\n");
    }

    private static String findings(String file, String text) {
        return LANGUAGE.read(file, text, name -> Option.some(CORPUS.resolve(name)).filter(Files::exists).map(path -> Result.lift(() -> Files.readString(path)).unwrap()))
                       .flatMap(spec -> Proofs.proofs(spec, SOLVER).findings())
                       .unwrap().stream().map(Finding::message).collect(Collectors.joining("\n"));
    }
}
