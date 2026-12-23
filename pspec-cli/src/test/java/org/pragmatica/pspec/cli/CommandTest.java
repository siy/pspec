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
        var outcome = COMMAND.run(List.of("tree", CORPUS + "buy-ticket.md"));

        assertThat(outcome).isEqualTo(Command.Outcome.outcome(0, Files.readString(Path.of(CORPUS + "buy-ticket.tree")), ""));
    }

    @Test
    void run_reportsEveryFile_andFailsWhenOneIsRefused() {
        var outcome = COMMAND.run(List.of("check", CORPUS + "rent-bike.md", CORPUS + "no-origin.refuse.md"));

        assertThat(outcome.exit()).isEqualTo(1);
        assertThat(outcome.out()).isEqualTo(CORPUS + "rent-bike.md: valid\n");
        assertThat(outcome.err()).isEqualTo(CORPUS + "no-origin.refuse.md:1: PS003 the frontmatter has no 'origin'\n");
    }

    @Test
    void run_writesTheModel() throws IOException {
        assertThat(COMMAND.run(List.of("model", CORPUS + "rent-bike.md"))).isEqualTo(Command.Outcome.outcome(0, Files.readString(Path.of(CORPUS + "rent-bike.json")), ""));
    }

    @Test
    void run_writesASpecification_thatMeansTheSame(@TempDir Path folder) throws IOException {
        var outcome = COMMAND.run(List.of("write", CORPUS + "rent-bike.json"));
        var written = Files.writeString(folder.resolve("rent-bike.md"), outcome.out());

        assertThat(outcome.exit()).isZero();
        assertThat(COMMAND.run(List.of("diff", CORPUS + "rent-bike.md", written.toString()))).isEqualTo(Command.Outcome.outcome(0, "", ""));
    }

    @Test
    void run_saysThatAFileIsNoModel() {
        assertThat(COMMAND.run(List.of("write", CORPUS + "rent-bike.md"))).isEqualTo(Command.Outcome.outcome(1, "", CORPUS + "rent-bike.md: line 1, column 1: a number is written as a string\n"));
    }

    @Test
    void run_tellsSameFromDifferentFromRefused_whenComparing() {
        assertThat(COMMAND.run(List.of("diff", CORPUS + "rent-bike.md", CORPUS + "rent-bike.md"))).isEqualTo(Command.Outcome.outcome(0, "", ""));
        assertThat(COMMAND.run(List.of("diff", CORPUS + "rent-bike.md", CORPUS + "rent-bike-unordered.md")).exit()).isEqualTo(1);
        assertThat(COMMAND.run(List.of("diff", CORPUS + "rent-bike.md", CORPUS + "no-origin.refuse.md")).exit()).isEqualTo(2);
    }

    @Test
    void run_listsTheOpenQuestionsOfADraft() {
        var outcome = COMMAND.run(List.of("check", CORPUS + "prose-hazards.md"));

        assertThat(outcome.exit()).isZero();
        assertThat(outcome.out()).contains("draft, open questions: 1\n").contains("PS202");
    }

    @Test
    void run_saysThatAFileIsMissing() {
        assertThat(COMMAND.run(List.of("tree", "nowhere.md"))).isEqualTo(Command.Outcome.outcome(1, "", "nowhere.md: there is no such file\n"));
    }

    @Test
    void run_saysItsVersion() {
        assertThat(COMMAND.run(List.of("version")).out()).matches("pspec \\d+\\.\\d+\\.\\d+(-SNAPSHOT)?\n");
    }

    @Test
    void run_saysWhatIsMissing_whenThereIsNoSolver() {
        var outcome = COMMAND.run(List.of("prove", "../language/corpus/rent-bike.md"));

        assertThat(outcome.exit()).isEqualTo(2);
        assertThat(outcome.err()).contains("`no-such-solver` cannot be run", "PSPEC_SOLVER");
    }

    @Test
    void run_tellsProvedFromBroken() {
        var held = Command.command(Language.language().unwrap(), _ -> org.pragmatica.lang.Result.success("sat\nsat\nunsat\n"));
        var broken = Command.command(Language.language().unwrap(), _ -> org.pragmatica.lang.Result.success("sat\nsat\nsat\n((|Deposit| (- 5.0)))\n"));

        assertThat(held.run(List.of("prove", "../language/corpus/rent-bike.md"))).isEqualTo(Command.Outcome.outcome(0, "DepositNotNegative: proved\n", ""));
        assertThat(broken.run(List.of("prove", "../language/corpus/rent-bike.md"))).isEqualTo(Command.Outcome.outcome(1, "DepositNotNegative: can break\n    Deposit is -5.00 EUR\n", ""));
    }

    @Test
    void run_showsUsage_whenTheCommandLineIsWrong() {
        assertThat(COMMAND.run(List.of())).isEqualTo(Command.Outcome.outcome(2, "", Command.USAGE));
        assertThat(COMMAND.run(List.of("tree"))).isEqualTo(Command.Outcome.outcome(2, "", Command.USAGE));
    }
}
