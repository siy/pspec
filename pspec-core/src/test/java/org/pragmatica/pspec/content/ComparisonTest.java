package org.pragmatica.pspec.content;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.MethodSource;
import org.junit.jupiter.params.provider.ValueSource;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.reading.Language;

import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

class ComparisonTest {
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String INVOICE = text("issue-invoice.ps.md");
    private static final String BIKE = text("rent-bike.ps.md");
    private static final String TICKET = text("buy-ticket.ps.md");

    @ParameterizedTest
    @ValueSource(strings = {"buy-ticket.ps.md", "issue-invoice.ps.md", "reimburse-expense-claim.ps.md", "rent-bike.ps.md", "chrono.ps.md", "Shop.guarantees.ps.md"})
    void comparison_isEmpty_whenBlocksStandInAnotherOrder(String file) {
        var original = text(file);
        var reordered = reordered(original);

        assertThat(reordered).isNotEqualTo(original);
        assertThat(differences(original, reordered)).isEmpty();
    }

    static Stream<List<String>> sameMeaning() {
        return Stream.of(List.of(INVOICE, "origin: authored", "origin: rewritten"),
                         List.of(INVOICE, "A seller issues a VAT invoice to a buyer.", "Words for people."),
                         List.of(INVOICE, "- from: Ruritanian VAT Act, art. 7", "- from: elsewhere"),
                         List.of(INVOICE, "  - consumer: a private person", "  - consumer: a human being"),
                         List.of(INVOICE, "- VatNumberLimit: 15 000.00 RUR", "- VatNumberLimit: 15000 RUR"),
                         List.of(INVOICE, "`net * rate`", "`(net)  *  rate`"),
                         List.of(INVOICE, "- takes: BuyerCountry, VatNumber\n", "- takes: VatNumber,\n  BuyerCountry\n"),
                         List.of(INVOICE, "- gives: VatNumberStatus\n- can fail with: RegistryUnavailable", "- can fail with: RegistryUnavailable\n- gives: VatNumberStatus"),
                         List.of(BIKE, "| 1 | basic      | 50.00 EUR |\n| 2 | gold       | 0.00 EUR  |", "| 1 | gold | 0 EUR |\n| 2 | basic | 50.0 EUR |"),
                         List.of(BIKE, "- if it fails: the process fails\n", ""),
                         List.of(TICKET, "- inverse: void", "- inverse: PaymentProvider.void"));
    }

    @ParameterizedTest
    @MethodSource("sameMeaning")
    void comparison_isEmpty_whenOnlyTheWordingDiffers(List<String> change) {
        assertThat(change.get(0)).contains(change.get(1));
        assertThat(differences(change.get(0), change.get(0).replace(change.get(1), change.get(2)))).isEmpty();
    }

    @Test
    void comparison_showsBothSides_ofAChangedFormula() {
        assertThat(differences(INVOICE, INVOICE.replace("`net * rate`, rounded half up to 0.01", "`gross * rate`, rounded half even to 0.01")))
            .containsExactly("rules / LineAmounts / formulas / vat / value\n  - net * rate\n  + gross * rate",
                             "rules / LineAmounts / formulas / vat / rounding\n  - half up to 0.01\n  + half even to 0.01");
    }

    /// An example that the changed table would contradict.
    private static String without(String text, String example) {
        assertThat(text).containsOnlyOnce(example);

        return text.replace(example, "");
    }

    @Test
    void comparison_showsTheRow_ofAChangedTable() {
        var bike = without(BIKE, "\n| gold       | 0.00 EUR  |");

        assertThat(differences(bike, bike.replaceFirst("gold       \\| 0.00 EUR", "gold       | 5.00 EUR")))
            .containsExactly("rules / DepositAmount / versions / valid the beginning to further notice / rows\n  - MemberTier gold -> Deposit 0.00 EUR\n  + MemberTier gold -> Deposit 5.00 EUR");
    }

    @Test
    void comparison_reportsTheOrder_whenRowsOfAFirstMatchTableSwap() {
        var rule = "| 1 | business  | not Ruritania | any                  | valid           | 0%   | yes           |\n";
        var other = "| 2 | any       | any           | books                | any             | 5%   | no            |\n";

        var invoice = without(INVOICE, "\n| 2026-03-01  | business  | \"DE\"         | books                | valid           | 0%   | yes           |");

        assertThat(invoice).contains(rule + other);
        assertThat(differences(invoice, invoice.replace(rule + other, other + rule)))
            .singleElement().asString().startsWith("rules / VatRate / versions / valid 2026-01-01 to further notice / rows in order / order\n");
    }

    @Test
    void comparison_showsWhatFollows_whenAStepIsLeftOut() {
        assertThat(differences(TICKET, TICKET.replace("### awardLoyalty\n- does: LoyaltyProgram.award\n", "").replace("- needs: LoyaltyAward\n", "").replace("- LoyaltyUnavailable\n", "")))
            .contains("failures\n  - LoyaltyUnavailable", "steps\n  - awardLoyalty", "steps / issueTicket / needs\n  - LoyaltyAward")
            .anyMatch(text -> text.startsWith("derived / steps / issueTicket / whenTheProcessFailsHere / undo\n  - "));
    }

    @Test
    void comparison_reportsTheUndoOrder_whenParallelStepsSwap() {
        var original = twoHolds("holdRoom", "holdCar");

        assertThat(differences(original, twoHolds("holdCar", "holdRoom")))
            .containsExactly("derived / steps / pay / whenTheProcessFailsHere / undo / order\n  - holdCar\n  - holdRoom\n  + holdRoom\n  + holdCar");
    }

    @Test
    void comparison_isEmpty_whenSharedDeclarationsAreCopiedIntoTheSpecification() {
        var shared = "---\nps: 1.0-pre.1\nkind: guarantees\nstate: final\norigin: authored\n---\n# S\n\n## Facts\n- Id: value text\n- Unused: reference, what it is\n\n## Contract\n### Adapter Store\n#### find\n- takes: Id\n- can fail with: none\n- effect: none\n";
        var head = "---\nps: 1.0-pre.1\nkind: use case\nstate: final\norigin: authored\n%s---\n# P\n\n## Trigger\n- started by: request\n- gives: Id\n\n## Steps\n### find\n- does: Store.find\n%s";
        var apart = read(head.formatted("guarantees: S\n", ""), _ -> Option.some(shared));
        var together = read(head.formatted("", "\n## Facts\n- Id: value text\n\n" + shared.substring(shared.indexOf("## Contract")) + "\n"), _ -> Option.none());

        assertThat(Comparison.comparison(apart, together)).isEmpty();
    }

    private static String twoHolds(String first, String second) {
        var call = "#### %s\n- takes: Id\n- gives: %s\n- can fail with: none\n- effect: changes something\n- inverse: %s\n#### %s\n- takes: %s\n- can fail with: none\n- effect: changes something\n";

        return "---\nps: 1.0-pre.1\nkind: use case\nstate: final\norigin: authored\n---\n# Trip\n\n## Trigger\n- started by: request\n- gives: Id\n\n## Failures\n- NotPaid\n\n## Steps\n### %1$s\n- does: A.%1$s\n### %2$s\n- does: A.%2$s\n### pay\n- does: A.pay\n\n## Facts\n- Id: value text\n- Room: reference, what it is\n- Car: reference, what it is\n\n## Contract\n### Adapter A\n".formatted(first, second)
               + call.formatted("holdRoom", "Room", "freeRoom", "freeRoom", "Room") + call.formatted("holdCar", "Car", "freeCar", "freeCar", "Car")
               + "#### pay\n- takes: Room, Car\n- can fail with: NotPaid\n- effect: none\n";
    }

    private static List<String> differences(String first, String second) {
        return Comparison.comparison(read(first, ComparisonTest::beside), read(second, ComparisonTest::beside)).stream().map(Difference::message).toList();
    }

    private static Spec read(String text, org.pragmatica.lang.Functions.Fn1<Option<String>, String> sibling) {
        return LANGUAGE.read("test.ps.md", text, sibling).unwrap();
    }

    private static Option<String> beside(String name) {
        return Option.some(CORPUS.resolve(name)).filter(Files::exists).map(_ -> text(name));
    }

    private static String text(String name) {
        return Result.lift(() -> Files.readString(CORPUS.resolve(name))).unwrap();
    }

    /// Turns around the `###` blocks of the sections whose order says nothing.
    private static String reordered(String text) {
        return Stream.of(text.split("(?m)^(?=## )")).map(ComparisonTest::section).collect(Collectors.joining());
    }

    private static String section(String section) {
        if (!section.matches("(?s)## (Rules|Contract|Invariants|Entries)\\n.*")) {
            return section;
        }

        var blocks = new ArrayList<>(List.of(section.split("(?m)^(?=### )")));
        var head = blocks.removeFirst();

        Collections.reverse(blocks);
        return head + blocks.stream().map(block -> block.strip() + "\n\n").collect(Collectors.joining());
    }
}
