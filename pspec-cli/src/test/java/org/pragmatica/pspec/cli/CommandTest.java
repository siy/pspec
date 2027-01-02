package org.pragmatica.pspec.cli;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.pragmatica.pspec.proving.Solver;
import org.pragmatica.pspec.reading.Language;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

import static org.assertj.core.api.Assertions.assertThat;

class CommandTest {
    private static final String CORPUS = "../language/corpus/";
    private static final Command COMMAND = Command.command(Language.language().unwrap(), Solver.installed("no-such-solver"));

    @Test
    void run_drawsTheTree() throws IOException {
        var outcome = COMMAND.run(List.of("tree", CORPUS + "buy-ticket.ps.md"));

        assertThat(outcome).isEqualTo(Command.Outcome.outcome(0, Files.readString(Path.of(CORPUS + "buy-ticket.tree")), ""));
    }

    @Test
    void run_reportsEveryFile_andFailsWhenOneIsRefused() {
        var outcome = COMMAND.run(List.of("check", CORPUS + "rent-bike.ps.md", CORPUS + "no-origin.refuse.ps.md"));

        assertThat(outcome.exit()).isEqualTo(1);
        assertThat(outcome.out()).isEqualTo(CORPUS + "rent-bike.ps.md: valid\n");
        assertThat(outcome.err()).isEqualTo(CORPUS + "no-origin.refuse.ps.md:1: PS003 the frontmatter has no 'origin'\n");
    }

    @Test
    void run_writesTheModel() throws IOException {
        assertThat(COMMAND.run(List.of("model", CORPUS + "rent-bike.ps.md"))).isEqualTo(Command.Outcome.outcome(0, Files.readString(Path.of(CORPUS + "rent-bike.json")), ""));
    }

    @Test
    void run_writesASpecification_thatMeansTheSame(@TempDir Path folder) throws IOException {
        var outcome = COMMAND.run(List.of("write", CORPUS + "rent-bike.json"));
        var written = Files.writeString(folder.resolve("rent-bike.ps.md"), outcome.out());

        assertThat(outcome.exit()).isZero();
        assertThat(COMMAND.run(List.of("diff", CORPUS + "rent-bike.ps.md", written.toString()))).isEqualTo(Command.Outcome.outcome(0, "", ""));
    }

    @Test
    void run_saysThatAFileIsNoModel() {
        assertThat(COMMAND.run(List.of("write", CORPUS + "rent-bike.ps.md"))).isEqualTo(Command.Outcome.outcome(1, "", CORPUS + "rent-bike.ps.md: line 1, column 1: a number is written as a string\n"));
    }

    @Test
    void run_tellsSameFromDifferentFromRefused_whenComparing() {
        assertThat(COMMAND.run(List.of("diff", CORPUS + "rent-bike.ps.md", CORPUS + "rent-bike.ps.md"))).isEqualTo(Command.Outcome.outcome(0, "", ""));
        assertThat(COMMAND.run(List.of("diff", CORPUS + "rent-bike.ps.md", CORPUS + "rent-bike-unordered.ps.md")).exit()).isEqualTo(1);
        assertThat(COMMAND.run(List.of("diff", CORPUS + "rent-bike.ps.md", CORPUS + "no-origin.refuse.ps.md"))).isEqualTo(Command.Outcome.outcome(2, "", CORPUS + "no-origin.refuse.ps.md:1: PS003 the frontmatter has no 'origin'\n"));
    }

    @Test
    void run_listsTheOpenQuestionsOfADraft() {
        var outcome = COMMAND.run(List.of("check", CORPUS + "prose-hazards.ps.md"));

        assertThat(outcome.exit()).isZero();
        assertThat(outcome.out()).contains("draft, open questions: 1\n").contains("PS202");
    }

    private static String repeating(String title, String list, String item, String result, String does, String contract) {
        return """
            ---
            ps: 1.0-pre.1
            kind: use case
            state: final
            origin: authored
            ---
            # %1$s

            ## Input
            - fact: %2$ss

            ## Output
            - fact: %3$ss

            ## Failures
            - NotOpened

            ## Steps
            ### For each %11$s of %12$ss, collected as %13$ss
            #### open
            - does: %14$s

            ## Facts
            - %4$ss: list of %5$s
            - %6$s: %7$s
            - %8$ss: list of %9$s
            %10$s
            """.formatted(title, item, result, item, item, item, list, result, result, contract, item, item, result, does);
    }

    @Test
    void run_accepts_whenAnItemRunsASpecificationWithItems(@TempDir Path folder) throws IOException {
        var contract = """
            - Opened: reference, what it is

            ## Contract
            ### Adapter Town
            #### open
            - takes: Shop
            - gives: Opened
            - can fail with: NotOpened
            - effect: none
            """;
        var street = Files.writeString(folder.resolve("open-street.ps.md"), repeating("Open street", "value text", "Shop", "Opened", "Town.open", contract));
        var town = Files.writeString(folder.resolve("open-town.ps.md"), repeating("Open town", "list of Shop", "Shops", "Openeds", "open-street", "- Shop: value text\n- Opened: reference, what it is\n"));

        assertThat(COMMAND.run(List.of("check", street.toString())).out()).isEqualTo(street + ": valid\n");
        assertThat(COMMAND.run(List.of("check", town.toString()))).isEqualTo(Command.Outcome.outcome(0, town + ": valid\n", ""));
    }

    @Test
    void run_saysThatAFileIsMissing() {
        assertThat(COMMAND.run(List.of("tree", "nowhere.ps.md"))).isEqualTo(Command.Outcome.outcome(1, "", "nowhere.ps.md: there is no such file\n"));
    }

    @Test
    void run_saysItsVersion() {
        assertThat(COMMAND.run(List.of("version")).out()).matches("pspec \\d+\\.\\d+\\.\\d+(-SNAPSHOT)?\n");
        assertThat(COMMAND.run(List.of("--version"))).isEqualTo(COMMAND.run(List.of("version")));
    }

    @Test
    void run_explainsItself_whenAsked() {
        assertThat(COMMAND.run(List.of("--help"))).isEqualTo(Command.Outcome.outcome(0, Command.USAGE, ""));
        assertThat(COMMAND.run(List.of())).isEqualTo(Command.Outcome.outcome(2, "", Command.USAGE));
    }

    @Test
    void run_saysWhatIsMissing_whenThereIsNoSolver() {
        var outcome = COMMAND.run(List.of("prove", "../language/corpus/rent-bike.ps.md"));

        assertThat(outcome.exit()).isEqualTo(2);
        assertThat(outcome.err()).contains("`no-such-solver` cannot be run", "PSPEC_SOLVER");
    }

    @Test
    void run_tellsProvedFromBroken() {
        var held = Command.command(Language.language().unwrap(), _ -> org.pragmatica.lang.Result.success("sat\nsat\nunsat\n"));
        var broken = Command.command(Language.language().unwrap(), _ -> org.pragmatica.lang.Result.success("sat\nsat\nsat\n((|Deposit| (- 5.0)))\n"));

        assertThat(held.run(List.of("prove", "../language/corpus/rent-bike.ps.md"))).isEqualTo(Command.Outcome.outcome(0, "DepositNotNegative: proved\n", ""));
        assertThat(broken.run(List.of("prove", "../language/corpus/rent-bike.ps.md"))).isEqualTo(Command.Outcome.outcome(1, "DepositNotNegative: can break\n    Deposit is -5.00 EUR\n", ""));
    }

    @Test
    void run_showsUsage_whenTheCommandLineIsWrong() {
        assertThat(COMMAND.run(List.of())).isEqualTo(Command.Outcome.outcome(2, "", Command.USAGE));
        assertThat(COMMAND.run(List.of("tree"))).isEqualTo(Command.Outcome.outcome(2, "", Command.USAGE));
    }

    /// Of the library only its own files are there, and one that nothing lists.
    @Test
    void check_asks_aboutAFileThatNothingLists(@TempDir Path folder) throws IOException {
        for (var name : List.of("Library.system", "Lending.subsystem", "Letters.subsystem", "Workshop.subsystem", "lend-book", "lend-class-set", "return-book", "copy-of-a-book", "send-reminder", "repair-copy", "late-fee")) {
            Files.copy(Path.of("..", "language", "corpus", name + ".ps.md"), folder.resolve(name + ".ps.md"));
        }

        var outcome = Command.command(Language.language().unwrap(), Solver.installed("no-such-solver")).run(List.of("check", folder.resolve("Library.system.ps.md").toString()));

        assertThat(outcome.exit()).isZero();
        assertThat(outcome.out().lines().filter(line -> line.contains("listed nowhere"))).containsExactly("  to ask: late-fee.ps.md is listed nowhere; where does it belong?");
    }
}
