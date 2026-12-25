package org.pragmatica.pspec.writing;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.MethodSource;
import org.junit.jupiter.params.provider.ValueSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Json;
import org.pragmatica.pspec.content.JsonText;
import org.pragmatica.pspec.content.Model;
import org.pragmatica.pspec.reading.Language;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// What `model` writes, `write` turns back into a specification that says the same.
class WrittenTest {
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String SOURCE = "\"source\": \"(?:[^\"\\\\]|\\\\.)*\"(?:,\\s*)?";

    static Stream<Path> accepted() throws IOException {
        try (var files = Files.list(CORPUS)) {
            return files.filter(path -> path.toString().endsWith(".ps.md") && !path.toString().endsWith(".refuse.ps.md")).sorted().toList().stream();
        }
    }

    @ParameterizedTest
    @MethodSource("accepted")
    void written_saysTheSame_forEveryExample(Path file) throws IOException {
        var model = model(Files.readString(file));
        var written = written(file, model);

        assertThat(oneLine(model(written))).isEqualTo(oneLine(model));
        assertThat(written(file, model(written))).isEqualTo(written);
    }

    @ParameterizedTest
    @MethodSource("accepted")
    void read_givesTheSameValue_forEveryModel(Path file) throws IOException {
        var model = model(Files.readString(file));

        assertThat(JsonText.read(model).map(Json::json).unwrap()).isEqualTo(model);
    }

    /// Parentheses only where they change what is meant.
    @ParameterizedTest
    @ValueSource(strings = {"Deposit - (Deposit - 1.00 EUR) - Deposit >= 0.00 EUR", "(Deposit + 1.00 EUR) * 2 / (2 * 3) > Deposit", "min(Deposit + 1.00 EUR, max(Deposit, 2.00 EUR)) != Deposit",
            "Deposit * (2 / 3) = Deposit", "(Deposit = Deposit) = (Deposit < Deposit)", "day of RentalRequestedAt in UTC + 7 days > 2026-03-01", "days between day of RentalRequestedAt in \"Europe/Madrid\" and RentalRequestedAt <= 1 day"})
    void written_keepsTheMeaning_ofExpressions(String expression) throws IOException {
        var text = Files.readString(CORPUS.resolve("rent-bike.ps.md")).replace("Deposit >= 0.00 EUR", expression).replace("state: final", "state: draft");

        assertThat(written(CORPUS.resolve("rent-bike.ps.md"), model(text))).contains("- must hold: `" + expression + "`\n");
    }

    @Test
    void written_needsNoDefaults_andNoSource() throws IOException {
        var model = Files.readString(CORPUS.resolve("rent-bike.json"));
        var bare = model.replaceAll(SOURCE, "").replaceAll("x\\.ps\\.md:\\d+", "").replaceAll(",\\s*\"ifItFails\": \\{\"process\": \"fails\"}", "").replaceAll("\"for\": \\{\"the\": \"process\"},\\s*", "").replaceAll("(?s),\\s*\"derived\".*", "}");

        assertThat(bare).doesNotContain("source", "ifItFails", "\"for\"", "derived");
        assertThat(oneLine(model(written(CORPUS.resolve("rent-bike.ps.md"), bare)))).isEqualTo(oneLine(model));
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        "effect": "none"; "efect": "none"; calls / Members.tier / efect
        "becomes": "MemberId"; "becomes": "MemberId", "size": "3"; input / fields / member / size
        "kind": "exclusive table"; "kind": "exclusive table", "note": "x"; rules / DepositAmount / note
        """)
    void written_fails_whenSomethingWouldBeLost(String right, String wrong, String place) throws IOException {
        assertThat(message(Files.readString(CORPUS.resolve("rent-bike.json")).replace(right, wrong))).startsWith("this cannot be written, or is written elsewhere in a model:\n").contains(place);
    }

    static Stream<Arguments> wrong() {
        return Stream.of(Arguments.of("", "line 1, column 1: a value is missing"),
                         Arguments.of("{\"a\": 1}", "line 1, column 7: a number is written as a string"),
                         Arguments.of("{\n\"a\": null}", "line 2, column 6: what is not said is left out; there is no null"),
                         Arguments.of("{\"a\": \"b\", \"a\": \"c\"}", "line 1, column 12: \"a\" is already said above"),
                         Arguments.of("[\"a\" \"b\"]", "line 1, column 6: `,` or `]` is missing"),
                         Arguments.of("[\"a\"] x", "line 1, column 6: there is something after the end"),
                         Arguments.of("[\"a", "line 1, column 4: the string that began before has no closing quote"),
                         Arguments.of("[\"\\q\"]", "line 1, column 3: this escape does not exist"),
                         Arguments.of("[\"\\u00", "line 1, column 3: this escape does not exist"),
                         Arguments.of("[".repeat(5_000), "line 1, column 202: this is nested too deeply"),
                         Arguments.of("{}", "this is no model of version 0.1: `model` says which one it is"));
    }

    @ParameterizedTest
    @MethodSource("wrong")
    void written_saysWhatIsWrong(String json, String message) {
        assertThat(message(json)).isEqualTo(message);
    }

    @Test
    void written_givesTheTextAndTheReasons_whenItIsRefused() throws IOException {
        var model = Files.readString(CORPUS.resolve("rent-bike.json")).replace("{\"name\": \"NoBikeAvailable\"}", "{\"name\": \"NoBikeAvailable\"}, {\"name\": \"Never\"}");
        var written = Written.written(LANGUAGE, "rent-bike.ps.md", model, _ -> Option.none()).unwrap();

        assertThat(written.text()).contains("- Never\n");
        assertThat(written.read().fold(Cause::message, _ -> "")).contains("PS110 Failures lists Never");
    }

    private static String message(String json) {
        return Written.written(LANGUAGE, "x.ps.md", json, _ -> Option.none()).fold(Cause::message, _ -> "");
    }

    private static String written(Path file, String model) {
        return Written.written(LANGUAGE, file.getFileName().toString(), model, WrittenTest::sibling).fold(cause -> { throw new AssertionError(cause.message()); }, Written::text);
    }

    private static String model(String text) {
        return LANGUAGE.read("x.ps.md", text, WrittenTest::sibling).map(Model::model).map(Json::json).fold(cause -> { throw new AssertionError(cause.message()); }, json -> json);
    }

    /// Without the text that an expression was read from, and without line numbers.
    private static String oneLine(String model) {
        return model.replaceAll(SOURCE, "").replaceAll("x\\.ps\\.md:\\d+", "").replaceAll("\\s+", " ").replaceAll("([\\[{]) | (?=[]}])", "$1");
    }

    private static Option<String> sibling(String name) {
        return Option.some(CORPUS.resolve(name)).filter(Files::exists).map(path -> Result.lift(() -> Files.readString(path)).unwrap());
    }
}
