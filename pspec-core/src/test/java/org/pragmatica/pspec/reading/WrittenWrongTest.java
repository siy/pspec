package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.MethodSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Spec;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;
import static org.junit.jupiter.params.provider.Arguments.arguments;

/// What somebody gets to read who does not know the language yet.
class WrittenWrongTest {
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String DOES = "- does: DepositAmount";

    static Stream<Arguments> mistakes() {
        return Stream.of(arguments(DOES, "- doess: DepositAmount", "45: PS005 there is no key `doess` under `### priceDeposit`; did you mean `does`?"),
                         arguments(DOES, "does: DepositAmount", "45: PS005 this is not read as `does`; write `- does: ...` at the beginning of the line"),
                         arguments(DOES, "  - does: DepositAmount", "45: PS005 this is not read as `does`; write `- does: ...` at the beginning of the line"),
                         arguments(DOES, "* does: DepositAmount", "45: PS005 an item starts with a dash and one space; write `- does: DepositAmount`"),
                         arguments(DOES, "-does: DepositAmount", "45: PS005 an item starts with a dash and one space; write `- does: DepositAmount`"),
                         arguments(DOES, "-\tdoes: DepositAmount", "45: PS005 an item starts with a dash and one space; write `- does: DepositAmount`"),
                         arguments(DOES, "- does DepositAmount", "45: PS005 the colon belongs right after the key; write `- does: ...`"),
                         arguments(DOES, DOES + "\n- effect: none", "46: PS005 there is no key `effect` under `### priceDeposit`; `effect` belongs to Contract (`#### <name>`); the keys here are `runs when`, `does`, `needs`, `if it fails`, `must follow`"),
                         arguments(DOES + "\n", "", "44: PS001 nothing stands under `### priceDeposit`; the keys here are `runs when`, `does`, `needs`, `if it fails`, `must follow`"),
                         arguments("- effect: none", "- effect: nothing", "97: PS001 `effect` takes `none`, or `changes` and then what it changes (`changes the copies on the shelf`); not understood from here on: nothing"),
                         arguments("- needs: DepositHold", "- needs:", "53: PS001 `needs` takes one name, or several with commas between them; the line ends too early"),
                         arguments("reference, the deposit, held on the member's card", "reference", "64: PS001 an item here is `- <Fact>: value <type>`, or `record of`, `list of`, `choice of`, `reference, <what it is>`, `permission`; the line ends too early"),
                         arguments("reference, the deposit, held on the member's card", "handle", "64: PS001 an item here is `- <Fact>: value <type>`, or `record of`, `list of`, `choice of`, `reference, <what it is>`, `permission`; not understood from here on: handle"),
                         arguments("changes which bikes are out", "changes", "117: PS001 `effect` takes `none`, or `changes` and then what it changes (`changes the copies on the shelf`); the line ends too early"),
                         arguments("value amount in EUR", "amount in EUR", "63: PS001 an item here is `- <Fact>: value <type>`, or `record of`, `list of`, `choice of`, `reference, <what it is>`, `permission`; not understood from here on: amount in EUR"),
                         arguments("## Failures", "## Failure", "29: PS004 there is no section `## Failure`; did you mean `## Failures`?"),
                         arguments("### priceDeposit", "###priceDeposit", "44: PS004 a heading starts at the beginning of the line and has one space after `#`; write `### priceDeposit`"),
                         arguments("### DepositAmount", "#### DepositAmount", "74: PS004 `#### DepositAmount` cannot stand in Rules; its headings are `### <name>`, `#### valid <name>`, `#### Examples`. Is a section heading missing above?"),
                         arguments("## Output", "## Undo\n- inverse: cannot be undone\n\n## Output", "24: PS004 the section Undo belongs after Steps"),
                         arguments("## Output", "## Input\n- fact: MemberId\n\n## Output", "24: PS004 the section Input is already on line 16"),
                         arguments("| 2 | gold       | 0.00 EUR  |", "2 | gold | 0.00 EUR |", "82: PS005 a table row starts with `|`"),
                         arguments("### DepositAmount\n", "### Examples\n", "74: PS004 nothing can be named Examples; write `#### Examples`"),
                         arguments("- RentalId: value text", "  - RentalId: value text", "66: PS005 `RentalId` is not a case of a choice above; an item starts at the beginning of the line"),
                         arguments("### priceDeposit", "###", "44: PS004 a heading with no name"),
                         arguments("## Facts\n", "# Facts\n", "56: PS004 a section has two `#`; write `## Facts`"),
                         arguments("# Rent bike\n", "", "9: PS004 the title comes first after the frontmatter: `# <what the process does>`"),
                         arguments("- RentalId: value text", "- RentalId: value ", "66: PS001 an item here is `- <Fact>: value <type>`, or `record of`, `list of`, `choice of`, `reference, <what it is>`, `permission`; the line ends too early"),
                         arguments("- fact: Rental\n", "", "25: PS001 `- rental: StartedRental.id` cannot come here; something is missing or wrong above it"),
                         arguments("# Rent bike\n", "# Rent bike\n\n- one\n- two\n", "10: PS005 this line and the items after it cannot stand under `# Rent bike`. A list here would look like part of the specification; write it as sentences"),
                         arguments("# Rent bike\n", "# Rent bike\n\n- does: X\n", "10: PS005 no list item can stand under `# Rent bike`; `does` belongs to Steps (`### <name>`) or Steps (`#### <name>`)"));
    }

    @ParameterizedTest
    @MethodSource("mistakes")
    void read_saysWhatToWrite(String right, String wrong, String message) throws IOException {
        var text = Files.readString(CORPUS.resolve("rent-bike.ps.md"));

        assertThat(text).contains(right);
        assertThat(messages(text.replaceFirst(java.util.regex.Pattern.quote(right), java.util.regex.Matcher.quoteReplacement(wrong)))).isEqualTo("rent-bike.ps.md:" + message);
    }

    @Test
    void read_reportsEveryWrongLine_inOneRun() throws IOException {
        var text = Files.readString(CORPUS.resolve("rent-bike.ps.md"))
                        .replace(DOES, "- doess: DepositAmount")
                        .replace("- effect: none", "- effect: nothing")
                        .replace("- must hold: `Deposit >= 0.00 EUR`", "- must hold: Deposit >= 0.00 EUR");

        assertThat(messages(text).lines().map(line -> line.split(" ")[0] + line.split(" ")[1])).containsExactly("rent-bike.ps.md:45:PS005", "rent-bike.ps.md:97:PS001", "rent-bike.ps.md:123:PS001");
    }

    @ParameterizedTest
    @MethodSource("withoutFrontmatter")
    void read_asksForTheFrontmatter(String text) {
        assertThat(messages(text)).startsWith("rent-bike.ps.md:1: PS003 the f").doesNotContain("\n");
    }

    static Stream<String> withoutFrontmatter() {
        return Stream.of("", "\n", "# Rent bike\n", "---\nps: 1.0-pre.1\n", "---\n");
    }

    /// Without its line of dashes a table would lose its first row, and nobody would notice.
    @Test
    void read_refuses_aTableThatIsNotWhole() throws IOException {
        var text = Files.readString(CORPUS.resolve("rent-bike.ps.md"));
        var dashes = "|---|------------|-----------|\n";

        assertThat(messages(text.replace(dashes, ""))).contains("PS112 the line of dashes under the names of the columns is missing; write `|---|---|---|`");
        assertThat(messages(text.replace("| # | MemberTier | Deposit   |\n", ""))).contains("PS112 the names of the columns are missing above this line");
        assertThat(messages(text.replace("| 1 | basic      | 50.00 EUR |\n| 2 | gold       | 0.00 EUR  |\n", ""))).contains("PS112 the table has no rows");
    }

    /// It is written like a fact.
    @Test
    void read_knowsUtc_inAnExpression() throws IOException {
        var text = Files.readString(CORPUS.resolve("rent-bike.ps.md")).replace("`Deposit >= 0.00 EUR`", "`day of RentalRequestedAt in UTC >= 2026-01-01`\n- else: problem TooEarly");

        assertThat(messages(text)).isEmpty();
    }

    @Test
    void read_doesNotMind_windowsLineEnds() throws IOException {
        var text = Files.readString(CORPUS.resolve("rent-bike.ps.md"));

        assertThat(messages("\uFEFF" + text.replace("\n", "\r\n"))).isEmpty();
    }

    /// Every heading, item and row of every example, written almost right: none may be taken for commentary.
    @ParameterizedTest
    @MethodSource("accepted")
    void read_refuses_everyLineThatIsAlmostRight(Path file) throws IOException {
        var lines = List.of(Files.readString(file).split("\n", -1));
        var start = lines.subList(1, lines.size()).indexOf("---") + 3;
        var accepted = IntStream.range(start, lines.size())
                                .boxed()
                                .flatMap(i -> almost(lines.get(i)).map(wrong -> with(lines, i, wrong)))
                                .parallel()
                                .filter(text -> read(file, text.text()).isSuccess())
                                .map(text -> text.number() + ": " + text.line())
                                .toList();

        assertThat(accepted).isEmpty();
    }

    record Changed(int number, String line, String text) {}

    private static Changed with(List<String> lines, int at, String wrong) {
        var copy = new ArrayList<>(lines);

        copy.set(at, wrong);
        return new Changed(at + 1, wrong, String.join("\n", copy));
    }

    private static Stream<String> almost(String line) {
        if (line.startsWith("##")) {
            return Stream.of(line.replaceFirst(" .*", ""), line.replaceFirst(" ", ""), " " + line, line.substring(1), "#" + line);
        }

        return line.startsWith("- ")
               ? Stream.of("* " + line.substring(2), "-" + line.substring(2), "  " + line)
               : Stream.empty();
    }

    static Stream<Path> accepted() throws IOException {
        try (var files = Files.list(CORPUS)) {
            return files.filter(path -> path.toString().endsWith(".ps.md") && !path.toString().endsWith(".refuse.ps.md")).sorted().toList().stream();
        }
    }

    private static String messages(String text) {
        return read(CORPUS.resolve("rent-bike.ps.md"), text).fold(Cause::message, _ -> "");
    }

    private static Result<Spec> read(Path file, String text) {
        return LANGUAGE.read(file.getFileName().toString(), text, name -> Option.some(file.resolveSibling(name)).filter(Files::exists).map(path -> Result.lift(() -> Files.readString(path)).unwrap()));
    }
}
