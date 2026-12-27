package org.pragmatica.pspec.reading;

import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;

import java.util.stream.Collectors;

import static org.assertj.core.api.Assertions.assertThat;

/// Whoever compares a fact that may be missing asks first whether it is there.
class AskFirstTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String PROBE = """
        ---
        ps: 1.0-pre.1
        kind: use case
        state: final
        origin: authored
        ---
        # Probe
        ## Input
        - id: text, required else IdMissing becomes Id
        - amount: whole number, optional else AmountMalformed becomes Amount
        - kind: choice, optional else KindUnknown becomes Kind
        - tier: choice, required else TierMissing becomes Tier
        ## On invalid input
        - fails with: InvalidInput
        - problems reported: all of them
        ## Output
        - fact: Done
        - id: Id
        ## Failures
        - InvalidInput: carries problems
        ## Steps
        ### weigh
        - runs when: Tier is gold
        - does: Desk.weigh
        ### use
        - does: Desk.use
        ## Facts
        - Id: value text
        - Amount: value whole number
        - Kind: choice of gift, order
        - Tier: choice of basic, gold
        - Weight: value whole number
        ## Contract
        ### Adapter Desk
        #### weigh
        - takes: Id
        - gives: Weight
        - can fail with: none
        - effect: none
        #### use
        - takes: Id
        - can fail with: none
        - effect: changes the desk
        - inverse: cannot be undone
        ## Invariants
        ### Last
        - must hold: `Id != "x"`
        """;

    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        '' ~ ''
        Amount is present ~ ''
        Amount is missing ~ ''
        `Amount > 3` ~ step use asks about Amount, which may be missing; say `runs when: Amount is present and ...`
        Amount is present and `Amount > 3` ~ ''
        `Amount > 3` and Amount is present ~ ''
        Amount is not missing and `Amount > 3` ~ ''
        Amount is missing and `Amount > 3` ~ step use asks about Amount
        Kind is present and `Amount > 3` ~ step use asks about Amount
        Kind is gift ~ step use asks about Kind
        Kind is not gift ~ step use asks about Kind
        Kind is present and Kind is gift ~ ''
        Tier is gold ~ ''
        `Id != "Amount"` ~ ''
        `Weight > 3` ~ step use asks about Weight
        Weight is present and `Weight > 3` ~ ''
        Tier is gold and `Weight > 3` ~ ''
        Tier is basic and `Weight > 3` ~ step use asks about Weight
        """)
    void read_aConditionAsksFirst(String condition, String message) {
        assertSaid(condition.isEmpty() ? PROBE : changed("- does: Desk.use", "- runs when: " + condition + "\n- does: Desk.use"), message);
    }

    /// `|` stands for a line break.
    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        - must hold: `Amount <= 5` ~ Last compares Amount, which may be missing; say `- when: Amount is present`
        - when: Amount is present|- must hold: `Amount <= 5` ~ ''
        - must hold: Amount is present and `Amount <= 5` ~ ''
        - when: Amount is missing|- must hold: Kind is missing ~ ''
        - when: `Amount > 3`|- must hold: Tier is gold ~ Last compares Amount
        - when: Kind is gift|- must hold: Tier is gold ~ Last compares Kind
        - when: Kind is present and Kind is gift|- must hold: Tier is gold ~ ''
        - must hold: `Amount <= 5`|- else: problem TooMuch ~ Last compares Amount
        - when: Amount is present|- must hold: `Amount <= 5`|- else: problem TooMuch ~ ''
        - must hold: `Weight <= 5` ~ Last compares Weight
        - when: Tier is gold|- must hold: `Weight <= 5` ~ ''
        """)
    void read_anInvariantAsksFirst(String invariant, String message) {
        assertSaid(changed("- must hold: `Id != \"x\"`", invariant.replace("|", "\n")), message);
    }

    /// An invariant that a step needs is asked only when that step runs.
    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        Tier is gold ~ ''
        Tier is basic ~ Last compares Weight
        """)
    void read_anInvariantIsAskedWhenItsStepRuns(String condition, String message) {
        var text = changed("- must hold: `Id != \"x\"`", "- must hold: `Weight <= 5`\n- else: fails with TooHeavy")
                       .replace("- does: Desk.use", "- runs when: " + condition + "\n- does: Desk.use\n- needs: Last")
                       .replace("carries problems\n", "carries problems\n- TooHeavy\n");

        assertSaid(text, message);
    }

    /// Only an invariant that the step needs makes sure that a step has given the fact.
    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        '' ~ step use asks about Weight
        """)
    void read_sayingThatAFactIsThereDoesNotMakeItSo(String nothing, String message) {
        assertSaid(changed("- must hold: `Id != \"x\"`", "- must hold: Weight is present").replace("- does: Desk.use", "- runs when: `Weight > 3`\n- does: Desk.use"), message);
    }

    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        '' ~ Id ~ ''
        '' ~ Id, Amount ~ Desk.use happens at most once per Amount, which may be missing when step use runs; name facts that are always there
        Amount is present ~ Id, Amount ~ ''
        Tier is gold ~ Id, Weight ~ ''
        """)
    void read_whatKeepsACallFromHappeningTwiceIsAlwaysThere(String condition, String facts, String message) {
        var text = changed("- inverse: cannot be undone", "- inverse: cannot be undone\n- at most once per: " + facts)
                       .replace("- does: Desk.use", (condition.isEmpty() ? "" : "- runs when: " + condition + "\n") + "- does: Desk.use" + (facts.contains("Weight") ? "\n- needs: Weight" : ""));

        assertSaid(text, message);
    }

    private static String changed(String right, String wrong) {
        assertThat(PROBE).contains(right);
        return PROBE.replace(right, wrong);
    }

    private static void assertSaid(String text, String message) {
        var said = LANGUAGE.read("probe.ps.md", text, _ -> Option.none())
                           .fold(Cause::message, spec -> spec.questions().stream().map(Cause::message).collect(Collectors.joining("\n")));

        if (message.isEmpty()) {
            assertThat(said).doesNotContain("PS133").doesNotContain("PS0").doesNotContain("PS2").doesNotContain("PS114").doesNotContain("PS12");
        } else {
            assertThat(said).containsOnlyOnce("PS133").contains(message);
        }
    }
}
