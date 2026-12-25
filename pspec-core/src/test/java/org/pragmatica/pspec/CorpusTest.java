package org.pragmatica.pspec;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.MethodSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.content.Json;
import org.pragmatica.pspec.content.Model;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.reading.Language;
import org.pragmatica.pspec.refusal.Refusal;
import org.pragmatica.pspec.refusal.Refused;
import org.pragmatica.pspec.tree.Tree;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// Every file in language/corpus is accepted or refused as its name says. `<name>.refuse.ps.md` has the codes it is
/// refused with in `refusals.tsv`; `<name>.tree` is the exact tree of `<name>.md`, and `<name>.json` its exact model.
class CorpusTest {
    static final Path CORPUS = Path.of("..", "language", "corpus");
    static final Language LANGUAGE = Language.language().unwrap();

    static Stream<Path> files() throws IOException {
        try (var files = Files.list(CORPUS)) {
            return files.filter(path -> path.toString().endsWith(".ps.md")).sorted().toList().stream();
        }
    }

    static Stream<Path> accepted() throws IOException {
        return files().filter(path -> !path.toString().endsWith(".refuse.ps.md"));
    }

    static Stream<Path> refused() throws IOException {
        return files().filter(path -> path.toString().endsWith(".refuse.ps.md"));
    }

    static Stream<Path> trees() throws IOException {
        try (var files = Files.list(CORPUS)) {
            return files.filter(path -> path.toString().endsWith(".tree")).sorted().toList().stream();
        }
    }

    @ParameterizedTest
    @MethodSource("accepted")
    void read_accepts_everyOtherFile(Path file) {
        assertThat(read(file).fold(Cause::message, _ -> "")).isEmpty();
    }

    @ParameterizedTest
    @MethodSource("refused")
    void read_refusesWithItsCodes_everyRefuseFile(Path file) throws IOException {
        assertThat(codes(read(file))).isEqualTo(expectedCodes(file));
    }

    /// Every tree in `examples.md` is the one of the specification that is linked below it.
    @Test
    void examples_showTheTreesAsTheyAre() throws IOException {
        var shown = Pattern.compile("(?ms)^```\\n(.*?)^```\\n\\n\\[The specification]\\(corpus/(.*?)\\.ps\\.md\\)").matcher(Files.readString(CORPUS.resolveSibling("examples.md"))).results().toList();

        assertThat(shown).hasSize(5);
        for (var tree : shown) {
            assertThat(tree.group(1)).isEqualTo(Files.readString(CORPUS.resolve(tree.group(2) + ".tree")));
        }
    }

    @ParameterizedTest
    @MethodSource("trees")
    void tree_isExactlyTheExpectedOne(Path expected) throws IOException {
        var spec = expected.resolveSibling(expected.getFileName().toString().replace(".tree", ".ps.md"));

        assertThat(read(spec).flatMap(Tree::tree).fold(Cause::message, tree -> tree)).isEqualTo(Files.readString(expected));
    }

    @Test
    void model_isExactlyTheExpectedOne() throws IOException {
        assertThat(read(CORPUS.resolve("rent-bike.ps.md")).map(Model::model).map(Json::json).unwrap()).isEqualTo(Files.readString(CORPUS.resolve("rent-bike.json")));
    }

    /// `unread` marks what the tool passes on without understanding it.
    @ParameterizedTest
    @MethodSource("accepted")
    void model_understandsEverything_inEveryOtherFile(Path file) {
        assertThat(read(file).map(Model::model).map(Json::json).unwrap()).doesNotContain("\"unread\"");
    }

    @Test
    void corpus_isNotEmpty() throws IOException {
        assertThat(accepted().count()).isGreaterThanOrEqualTo(14);
        assertThat(refused().count()).isGreaterThanOrEqualTo(24);
        assertThat(trees().count()).isGreaterThanOrEqualTo(6);
    }

    static Result<Spec> read(Path file) {
        return LANGUAGE.read(file.getFileName().toString(), text(file), name -> Option.some(file.resolveSibling(name)).filter(Files::exists).map(CorpusTest::text));
    }

    static List<String> codes(Result<Spec> result) {
        return result.fold(CorpusTest::codes, _ -> List.<String>of());
    }

    private static List<String> codes(Cause cause) {
        return ((Refused) cause).refusals().stream().map(Refusal::fault).map(fault -> fault.code()).toList();
    }

    private static List<String> expectedCodes(Path file) throws IOException {
        var table = Files.readAllLines(CORPUS.resolve("refusals.tsv")).stream()
                         .map(line -> line.split("\t"))
                         .collect(Collectors.toMap(cells -> cells[0], cells -> List.of(cells[1].split(" "))));

        return table.getOrDefault(file.getFileName().toString(), List.of("not listed in refusals.tsv"));
    }

    static String text(Path file) {
        return Result.lift(() -> Files.readString(file)).unwrap();
    }
}
