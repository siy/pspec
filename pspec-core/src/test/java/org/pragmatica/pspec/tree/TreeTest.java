package org.pragmatica.pspec.tree;

import org.junit.jupiter.api.Test;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.reading.Language;

import static org.assertj.core.api.Assertions.assertThat;

class TreeTest {
    private static final Language LANGUAGE = Language.language().unwrap();

    /// Adapter calls: `save` can be undone, `send` and `post` cannot, `look` changes nothing.
    private static final String CONTRACT = """
        ## Trigger
        - gives: Order, Orders
        %s
        ## Contract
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
        - takes: Order
        - gives: Sent
        - can fail with: NotSent
        - effect: changes something
        - inverse: cannot be undone
        #### post
        - takes: Order
        - gives: Sent
        - can fail with: NotPosted
        - effect: changes something
        - inverse: cannot be undone
        #### look
        - takes: Order
        - gives: Seen
        - can fail with: NotSeen
        - effect: none
        """;

    @Test
    void tree_doesNotCountAStepAsDone_whenItsFallbackMayHaveRun() {
        var tree = tree("""
            ### saveOrder
            - does: Shop.save
            ### sendOrder
            - does: Shop.send
            - needs: Saved
            - if it fails: try postOrder
            ### postOrder
            - runs when: as fallback
            - does: Shop.post
            ### lookAtOrder
            - does: Shop.look
            - needs: Sent
            """);

        assertThat(tree).containsIgnoringWhitespaces("when it fails, if send order or post order is already done, nothing is undone; otherwise undo save order");
    }

    @Test
    void tree_leavesOutTheStepThatFailed_whenItsFallbackFailsToo() {
        var tree = tree("""
            ### saveOrder
            - does: Shop.save
            ### sendOrder
            - does: Shop.send
            - needs: Saved
            - if it fails: try postOrder
            ### postOrder
            - runs when: as fallback
            - does: Shop.post
            """);

        assertThat(tree).contains("✗ NotPosted").contains("when it fails, undo save order\n");
    }

    @Test
    void tree_marksDrafts() {
        assertThat(tree("### saveOrder\n- does: Shop.save\n")).startsWith("Probe  (draft)\n");
    }

    @Test
    void tree_fails_whenAnOpenQuestionHidesTheOrder() {
        assertThat(tree("### saveOrder\n- does: Shop.unknown\n")).isEqualTo(TreeError.NO_ORDER.message());
    }

    @Test
    void tree_fails_whenStepsWaitForEachOther() {
        assertThat(tree("### saveOrder\n- does: Shop.save\n- needs: Seen\n### lookAtOrder\n- does: Shop.look\n- needs: Saved\n")).isEqualTo(TreeError.NO_ORDER.message());
    }

    @Test
    void tree_undoesEveryOtherItem_whenOneFails() {
        assertThat(tree("### For each Order of Orders, collected as AllSaved\n#### saveOrder\n- does: Shop.save\n")).containsIgnoringWhitespaces("when it fails, undo for each order from the last (save order if done)");
    }

    private static String tree(String steps) {
        var text = "---\nps: 1.0-pre.1\nkind: use case\nstate: draft\norigin: authored\n---\n# Probe\n\n" + CONTRACT.formatted("## Steps\n" + steps);

        return LANGUAGE.read("probe.ps.md", text, _ -> Option.none()).flatMap(Tree::tree).fold(Cause::message, tree -> tree);
    }
}
