package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.tree.Tree;

import java.util.HashMap;
import java.util.Map;

import static org.assertj.core.api.Assertions.assertThat;

/// A step that runs another specification. `outer.ps.md` saves an order and then runs `pay-order.ps.md`.
class OtherSpecificationTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String HEAD = "---\nps: 1.0-pre.1\nkind: use case\nstate: final\norigin: authored\n---\n# %s\n\n";

    private static final String OUTER = HEAD.formatted("Outer") + """
        ## Trigger
        - gives: Order
        ## Failures
        - NotSaved
        - NotPaid
        - NotSent
        ## Steps
        ### save
        - does: Shop.save
        ### pay
        - does: pay-order
        - needs: Saved
        ### send
        - does: Shop.send
        ## Facts
        - Order: value text
        - Saved: reference, what it is
        - Sent: reference, what it is
        ## Contract
        - reconciliation: Log.record
        ### Adapter Shop
        #### save
        - takes: Order
        - gives: Saved
        - can fail with: NotSaved
        - effect: changes something
        - inverse: remove
        #### remove
        - takes: Saved
        - can fail with: none
        - effect: changes something
        #### send
        - takes: Paid
        - gives: Sent
        - can fail with: NotSent
        - effect: changes something
        - inverse: cannot be undone
        ### Adapter Log
        #### record
        - takes: Unfinished
        - can fail with: none
        - effect: changes something
        """;

    private static final String INNER = HEAD.formatted("Pay order") + """
        ## Input
        - fact: Order
        ## Output
        - fact: Paid
        - money: Taken
        ## Failures
        - NotPaid
        ## Steps
        ### save
        - does: Bank.hold
        ### take
        - does: Bank.take
        ## Undo
        - inverse: repay-order
        ## Facts
        - Order: value text
        - Held: reference, what it is
        - Taken: reference, what it is
        ## Contract
        ### Adapter Bank
        #### hold
        - takes: Order
        - gives: Held
        - can fail with: NotPaid
        - effect: changes something
        - inverse: release
        #### release
        - takes: Held
        - can fail with: none
        - effect: changes something
        #### take
        - takes: Held
        - gives: Taken
        - can fail with: NotPaid
        - effect: changes something
        - inverse: give
        #### give
        - takes: Taken
        - can fail with: none
        - effect: changes something
        """;

    private static final String REPAY = HEAD.formatted("Repay order") + """
        ## Input
        - fact: Order
        ## Failures
        - NotRepaid
        ## Steps
        ### repay
        - does: Bank.repay
        ## Undo
        - inverse: pay-order
        ## Facts
        - Order: value text
        ## Contract
        ### Adapter Bank
        #### repay
        - takes: Order
        - can fail with: NotRepaid
        - effect: changes something
        - inverse: cannot be undone
        """;

    @Test
    void tree_opensTheOtherSpecification_andUndoesAcrossBoth() {
        assertThat(tree(OUTER, INNER)).isEqualTo("""
            Outer
            ├─ save                      ✗ NotSaved
            ├─ pay  (see pay-order)
            │  ├─ save                   ✗ NotPaid
            │  │  └─ when it fails, undo save
            │  └─ take                   ✗ NotPaid
            │     └─ when it fails, undo in this order: save of pay, save
            └─ send  (cannot be undone)  ✗ NotSent
               └─ when it fails, undo in this order: pay (may fail: NotRepaid), save
            """);
    }

    @Test
    void tree_undoesOnlyWhatIsInside_whenSomethingElseIsTried() {
        var outer = OUTER.replace("- needs: Saved\n", "- needs: Saved\n- if it fails: try owe\n### owe\n- runs when: as fallback\n- does: Shop.owe\n- needs: Saved\n")
                         .replace("#### send\n", "#### owe\n- takes: Order\n- gives: Paid\n- can fail with: NotPaid\n- effect: none\n#### send\n");

        assertThat(tree(outer, INNER)).contains("""
            ├─ pay  (see pay-order)
            │  ├─ save                   ✗ NotPaid
            │  ├─ take                   ✗ NotPaid
            │  │  └─ when it fails, undo save
            │  └─ if that fails, instead:
            │     └─ owe                 ✗ NotPaid
            │        └─ when it fails, undo save
            """);
    }

    @Test
    void tree_isCertain_whenBothRunUnderOneCondition() {
        var outer = OUTER.replace("- Sent: reference, what it is\n", "- Sent: reference, what it is\n- Way: choice of card, cash\n").replace("gives: Order\n", "gives: Order, Way\n")
                         .replace("- does: Shop.save\n", "- runs when: Way is card\n- does: Shop.save\n").replace("- does: pay-order\n", "- runs when: Way is card\n- does: pay-order\n")
                         .replace("- does: Shop.send\n", "- runs when: Way is card\n- does: Shop.send\n");

        assertThat(tree(outer, INNER)).contains("undo in this order: save of pay, save\n");
    }

    @Test
    void tree_saysWhatIsUndone_whenTheOtherOneRefusesItsInput() {
        var inner = INNER.replace("- fact: Order\n", "- order: text, required else OrderMissing becomes Order\n\n## On invalid input\n- fails with: InvalidInput\n- problems reported: all of them\n").replace("## Failures\n", "## Failures\n- InvalidInput\n");

        assertThat(tree(OUTER.replace("## Failures\n", "## Failures\n- InvalidInput\n"), inner)).contains("""
            │  ├─ check the input: order  ✗ InvalidInput
            │  │  └─ when it fails, undo save
            │  ├─ save                    ✗ NotPaid
            """);
    }

    @Test
    void read_refuses_whenTheFileIsMissing() {
        assertThat(check(OUTER, Map.of())).isEqualTo("outer.ps.md:18: PS208 step pay runs pay-order: there is no file pay-order.ps.md beside this one\nouter.ps.md:41: PS114 Paid is used here and declared nowhere; it may be the output of a specification that cannot be read: pay-order");
    }

    @Test
    void read_refuses_andSaysWhy_whenTheOtherOneIsRefused() {
        assertThat(check(OUTER, INNER.replace("- NotPaid\n", "- NotPaid\n- Never\n"))).isEqualTo("outer.ps.md:18: PS208 step pay runs pay-order: it cannot be used before it is right: pay-order.ps.md:14: PS110 Failures lists Never, which never reaches the caller");
    }

    @Test
    void read_refuses_whenItHasNoSteps() {
        assertThat(check(OUTER, HEAD.formatted("Empty") + "## Facts\n- Order: value text\n")).contains("PS208 step pay runs pay-order: it cannot be used before it is right: pay-order.ps.md:3: PS136 nothing says what the process does");
    }

    @Test
    void read_refuses_whenItRunsItself() {
        var inner = INNER.replace("## Undo", "### again\n- does: outer-one\n\n## Undo");

        assertThat(check("outer-one.ps.md", OUTER, Map.of("pay-order.ps.md", inner, "outer-one.ps.md", OUTER))).contains("that specification runs itself: outer-one runs pay-order runs outer-one");
    }

    @Test
    void read_refuses_whenItIsADraft() {
        assertThat(check(OUTER, INNER.replace("state: final", "state: draft"))).isEqualTo("outer.ps.md:18: PS115 step pay runs pay-order, which is still a draft");
    }

    @Test
    void read_refuses_whenAFactIsDeclaredOtherwise() {
        assertThat(check(OUTER, INNER.replace("Order: value text", "Order: value whole number"))).isEqualTo("outer.ps.md:18: PS118 step pay runs pay-order, and Order is not the same there: here it is `value text`, there `value whole number`");
    }

    @Test
    void read_refuses_whenAFactInsideAFactIsDeclaredOtherwise() {
        var outer = OUTER.replace("Order: value text", "Order: record of id OrderId\n- OrderId: value text");
        var inner = INNER.replace("Order: value text", "Order: record of id OrderId\n- OrderId: value whole number");

        assertThat(check(outer, inner)).contains("PS118").contains("OrderId is not the same there").doesNotContain("and Order is");
    }

    @Test
    void read_refuses_whenAFactItTakesIsGivenByNothing() {
        var inner = INNER.replace("- fact: Order\n", "- fact: Order\n- fact: Card\n").replace("- Order: value text\n", "- Order: value text\n- Card: value text\n");

        assertThat(check(OUTER, inner)).contains("PS203 step pay uses Card, which nothing gives");
    }

    @Test
    void read_refuses_whenSomethingIsTriedAfterAChangeThatCannotBeUndone() {
        var outer = OUTER.replace("- needs: Saved\n", "- needs: Saved\n- if it fails: try owe\n### owe\n- runs when: as fallback\n- does: Shop.owe\n")
                         .replace("#### send\n", "#### owe\n- takes: Order\n- gives: Paid\n- can fail with: NotPaid\n- effect: none\n#### send\n");

        assertThat(check(outer, INNER)).isEmpty();
        assertThat(check(outer.replace("try owe\n", "try owe, only for NotPaid\n"), INNER)).contains("PS116 step pay tries owe only for NotPaid, and runs another specification");
        assertThat(check(outer, telling(INNER.replace("- inverse: release\n", "- inverse: cannot be undone\n")))).contains("PS116 step pay runs pay-order, which can fail after a change that cannot be undone");
    }

    /// `owe` goes on as if `pay` had never run, so the order must be there again.
    @Test
    void read_refuses_whenSomethingIsTriedAfterAFactWasUsedUp() {
        var outer = OUTER.replace("- needs: Saved\n", "- needs: Saved\n- if it fails: try owe\n### owe\n- runs when: as fallback\n- does: Shop.owe\n")
                         .replace("#### send\n", "#### owe\n- takes: Order\n- gives: Paid\n- can fail with: NotPaid\n- effect: none\n#### send\n");
        var usesUp = INNER.replace("- inverse: release\n", "- inverse: release\n- replaces: Order\n");
        var restores = usesUp.replace("- takes: Held\n- can fail with: none\n- effect: changes something\n", "- takes: Held\n- can fail with: none\n- effect: changes something\n- restores: Order\n");
        var message = "PS116 step pay runs pay-order, which can fail after it used up Order, and undoing that may not bring it back";

        assertThat(check(outer, usesUp)).contains(message);
        assertThat(check(outer, restores)).isEmpty();
        assertThat(check(outer, telling(restores.replace("#### release\n- takes: Held\n- can fail with: none\n", "#### release\n- takes: Held\n- can fail with: NotReleased\n")))).contains(message);
    }

    @Test
    void read_refuses_whenAFactIsUsedUpOnlySometimes() {
        var inner = INNER.replace("- inverse: release\n", "- inverse: release\n- replaces: Order\n");

        assertThat(check(OUTER, inner)).isEmpty();

        var sometimes = INNER.replace("#### take\n", "#### close\n- takes: Order\n- can fail with: none\n- effect: changes something\n- inverse: cannot be undone\n- replaces: Order\n#### take\n")
                             .replace("### take\n- does", "### close\n- runs when: `Order = \"x\"`\n- does: Bank.close\n- needs: Taken\n### take\n- does");

        assertThat(check(OUTER, sometimes)).doesNotContain("PS133").contains("PS117 step pay runs pay-order, which replaces Order on some ways through and not on others");
    }

    @Test
    void read_refuses_whenTheInverseHasNoFile() {
        assertThat(check(OUTER, Map.of("pay-order.ps.md", INNER))).isEqualTo("outer.ps.md:18: PS205 pay-order is undone by repay-order, and there is no readable file repay-order.ps.md beside this one");
    }

    @Test
    void read_accepts_twoThatUndoEachOther() {
        assertThat(check(OUTER, INNER)).isEmpty();
        assertThat(check("repay-order.ps.md", REPAY, Map.of("pay-order.ps.md", INNER, "repay-order.ps.md", REPAY))).isEmpty();
    }

    /// Somebody hears of what stays.
    private static String telling(String text) {
        return text.replace("## Contract\n", "## Contract\n- reconciliation: Log.record\n### Adapter Log\n#### record\n- takes: Unfinished\n- can fail with: none\n- effect: changes something\n");
    }

    private static String check(String outer, String inner) {
        return check(outer, Map.of("pay-order.ps.md", inner, "repay-order.ps.md", REPAY));
    }

    private static String check(String outer, Map<String, String> files) {
        return check("outer.ps.md", outer, files);
    }

    private static String check(String name, String text, Map<String, String> files) {
        return LANGUAGE.read(name, text, file -> Option.option(files.get(file))).fold(Cause::message, _ -> "");
    }

    private static String tree(String outer, String inner) {
        var files = new HashMap<>(Map.of("pay-order.ps.md", inner, "repay-order.ps.md", REPAY));

        return LANGUAGE.read("outer.ps.md", outer, file -> Option.option(files.get(file))).flatMap(Tree::tree).fold(Cause::message, tree -> tree);
    }
}
