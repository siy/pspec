package org.pragmatica.pspec.reading;

import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.MethodSource;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.regex.Pattern;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// The parser takes a line it does not recognise as commentary, so a mistake in the grammar could lose an item without
/// a word. This counts the items a second way, from the shape of the lines alone, and shares no code with the reader.
class NothingLostTest {
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final Language LANGUAGE = Language.language().unwrap();

    /// What a line counts as: the section it stands in, its shape, and the grammar's name for it.
    private record Shape(String section, Pattern line, String kind) {
        static Shape shape(String section, String line, String kind) {
            return new Shape(section, Pattern.compile(line), kind);
        }
    }

    private static final List<Shape> SHAPES = List.of(
        Shape.shape("Contract", "^#### ", "Leaf"),
        Shape.shape("Steps", "^### (?!For each )", "Step"),
        Shape.shape("Steps", "^### For each ", "Repetition"),
        Shape.shape("Input", "^- [a-z]\\w*: (.* becomes |.*,$)", "FieldDecl"),
        Shape.shape("Facts", "^- [A-Z]\\w*: ", "FactDecl"),
        Shape.shape("Rules", "^### ", "Rule"),
        Shape.shape("Rules", "^- \\w+: `", "Formula"),
        Shape.shape("Rules", "^#### valid ", "Version"),
        Shape.shape("Entries", "^### ", "Entry"),
        Shape.shape("Entries", "^- (?!operations|guarantee|mechanism|for:|must hold|when|else)[a-z ]+: ", "FailureMode"));

    static Stream<Path> accepted() throws IOException {
        try (var files = Files.list(CORPUS)) {
            return files.filter(path -> path.toString().endsWith(".md") && !path.toString().endsWith(".refuse.md")).sorted().toList().stream();
        }
    }

    @ParameterizedTest
    @MethodSource("accepted")
    void parser_findsEveryItem_thatTheLinesShow(Path file) throws IOException {
        var text = Files.readString(file);

        assertThat(inTree(text)).isEqualTo(inLines(text));
    }

    private static Map<String, Long> inTree(String text) {
        var root = Node.root(LANGUAGE.parser().parse("\n" + text + "\n", 1).cst());
        var counts = new TreeMap<String, Long>();

        SHAPES.forEach(shape -> counts.put(shape.kind(), root.all(shape.kind()).count()));
        return counts;
    }

    private static Map<String, Long> inLines(String text) {
        var counts = new TreeMap<String, Long>();
        var section = "";

        SHAPES.forEach(shape -> counts.put(shape.kind(), 0L));
        for (var line : text.split("\n")) {
            section = line.startsWith("## ") ? line.substring(3).strip() : section;
            for (var shape : SHAPES) {
                if (shape.section().equals(section) && shape.line().matcher(line).find()) {
                    counts.merge(shape.kind(), 1L, Long::sum);
                }
            }
        }
        return counts;
    }
}
