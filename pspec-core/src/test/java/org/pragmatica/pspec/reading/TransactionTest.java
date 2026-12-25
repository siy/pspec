package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.tree.Tree;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import static org.assertj.core.api.Assertions.assertThat;

/// Every case is one change of `transaction.ps.md`; `|` stands for a line break.
class TransactionTest {
    private static final Path FILE = Path.of("..", "language", "corpus", "transaction.ps.md");
    private static final Language LANGUAGE = Language.language().unwrap();

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        - does: Store.putB|; - runs when: Kind is big|- does: Store.putB|;             PS121 step b belongs to the transaction Both, as step a does; so both need the same `runs when`
        - does: Store.putB|; - runs when: as fallback|- does: Store.putB|;            PS121 step b belongs to the transaction Both, so it cannot be a fallback or have one
        - of: Store.putA, Store.putB; - of: Store.putA, Store.putB, Store.mark;        PS126 Store.mark names an `inverse` of its own, and the transaction it belongs to is undone as one
        - of: Store.putA, Store.putB; - of: Store.putA, Store.putB, Store.putA;        PS121 Store.putA is named in a transaction already
        - of: Store.putA, Store.putB; - of: Store.putA, Store.putB, Store.putC;        PS114 the transaction has Store.putC, which no adapter of this file has
        - of: Store.putA, Store.putB; - of: Store.putA, Store.putB, Store.unmark;      PS121 step a belongs to the transaction Both, which also has Store.unmark; no step does that
        ### b|- does: Store.putB|- needs: A|; ### b|- does: Store.putB|- needs: Mark|; PS207 these steps wait for each other, so none can start: b, m; what the transaction Both gives is there only when all its calls are done
        - restores: A|; '';                                                            PS120 step m uses up A, and the transaction Both can only be undone as a whole; let the inverse restore A
        """)
    void read_refuses(String right, String wrong, String message) throws IOException {
        var text = Files.readString(FILE);

        assertThat(text).contains(lines(right));
        assertThat(messages(text.replaceFirst(Pattern.quote(lines(right)), Matcher.quoteReplacement(lines(wrong))))).contains(message);
    }

    @Test
    void read_refuses_whenOnlyOneOfTheFactsComesBack() throws IOException {
        var text = Files.readString(FILE.resolveSibling("transaction-used-up.ps.md"));

        assertThat(messages(text)).isEmpty();
        assertThat(messages(text.replace("- restores: A, B\n", "- restores: A\n"))).contains("PS120 step seal uses up B, and the transaction Both can only be undone as a whole; let the inverse restore B")
                                                                                 .doesNotContain("uses up A");
        assertThat(messages(text.replace("- restores: A, B\n", "- restores: A, B, Id\n"))).contains("PS126").contains("which restores Id; but it was never used up");
    }

    /// `m` uses only what `a` gives, and still waits for `b`.
    @Test
    void tree_waitsForAllOfATransaction() throws IOException {
        var text = Files.readString(FILE).replace("- needs: B\n", "").replace("### b\n- does: Store.putB\n- needs: A\n", "### b\n- does: Store.putB\n");

        assertThat(LANGUAGE.read("transaction.ps.md", text, _ -> Option.none()).flatMap(Tree::tree).fold(Cause::message, tree -> tree)).isEqualTo("""
            Store
            ├─ at the same time:
            │  ├─ a ─┐  ✗ NoA
            │  └─ b ─┤  ✗ NoB
            │        └─ gives a
            ├─ m        ✗ NoM
            │  └─ when it fails, undo both
            └─ result: mark
            """);
    }

    /// `b` waits for `x`. So when `x` fails, the transaction is not done, although `a` may be.
    @Test
    void tree_saysNothingOfATransaction_whenOneOfItsCallsWaitsForWhatFails() throws IOException {
        var text = Files.readString(FILE)
                        .replace("#### putB\n- takes: Id\n", "#### look\n- takes: Id\n- gives: X\n- can fail with: NoX\n- effect: none\n#### putB\n- takes: Id, X\n")
                        .replace("### b\n", "### x\n- does: Store.look\n### b\n")
                        .replace("- NoA\n", "- NoA\n- NoX\n")
                        .replace("- A: reference, the first half is in the store\n", "- A: reference, the first half is in the store\n- X: reference, what it is\n");

        assertThat(LANGUAGE.read("transaction.ps.md", text, _ -> Option.none()).flatMap(Tree::tree).fold(Cause::message, tree -> tree)).contains("✗ NoX")
                                                                                                                                    .containsOnlyOnce("undo both");
    }

    private static String lines(String text) {
        return text.replace('|', '\n');
    }

    private static String messages(String text) {
        return LANGUAGE.read("transaction.ps.md", text, _ -> Option.none()).fold(Cause::message, _ -> "");
    }
}
