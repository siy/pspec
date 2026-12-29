package org.pragmatica.pspec.content;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.MethodSource;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.reading.Language;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;
import java.util.regex.Pattern;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// Changes the examples one word at a time, and leaves out one line at a time. A change that a specification is still read with must show up as a
/// difference, unless it stands where only people read. What is not reported here is what the model has lost.
class EveryWordCountsTest {
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final Pattern WORD = Pattern.compile("[A-Za-z_]\\w*|\\d+(?:\\.\\d+)?|<=|>=|!=|(?<= )[-+*/<>=](?= )");
    /// Leaving these out says the same: they state a default.
    private static final Pattern DEFAULT = Pattern.compile("^- (?:if it fails: the process fails.*|gives: nothing)$");
    /// Row numbers, prose that only informs, and the explanations of cases.
    private static final Pattern FOR_PEOPLE = Pattern.compile("^(?:- (?:driver|told by):.*|- from: (?![a-z]+-).*|- if it fails: the process fails .*|\\s+- (?!\\w+-).*|[|\\s:-]*)$");
    /// What a change driver asks for, and how often.
    private static final Pattern ASKED = Pattern.compile("^  - \\w+(?:-\\w+)+: .*$");
    private static final Pattern NORMATIVE = Pattern.compile("^(?:- [\\w ]+:.*|- \\w+(?:-\\w+)*(?:, from \\w+)?|\\|.*|#{3,4} .*|  \\S.*)$");

    record Mutant(int line, String was, String is, String text) {}

    static Stream<Path> accepted() throws IOException {
        try (var files = Files.list(CORPUS)) {
            return files.filter(path -> path.toString().endsWith(".ps.md") && !path.toString().endsWith(".refuse.ps.md")).sorted().toList().stream();
        }
    }

    @ParameterizedTest
    @MethodSource("accepted")
    void comparison_reports_everyChangedWord(Path file) throws IOException {
        var original = asDraft(Files.readString(file));
        var spec = read(file, original).unwrap();
        var read = mutants(original).parallel().map(mutant -> new Outcome(mutant, read(file, mutant.text()))).filter(outcome -> outcome.read().isSuccess()).toList();
        var missed = read.stream()
                         .filter(outcome -> Comparison.comparison(spec, outcome.read().unwrap()).isEmpty())
                         .map(outcome -> outcome.mutant().line() + ": " + outcome.mutant().was() + "  =>  " + outcome.mutant().is())
                         .toList();

        assertThat(missed).isEmpty();
        // the smallest file has one item, a name of two words
        assertThat(read.size()).isGreaterThan(1);
    }

    record Outcome(Mutant mutant, Result<Spec> read) {}

    /// A final specification refuses most changes, and a refusal shows nothing about the model.
    private static String asDraft(String text) {
        return text.replaceFirst("(?m)^state: final$", "state: draft");
    }

    private static Stream<Mutant> mutants(String text) {
        var lines = List.of(text.split("\n", -1));
        var start = lines.subList(1, lines.size()).indexOf("---") + 2;

        return IntStream.range(start, lines.size())
                        .filter(i -> isNormative(lines, i))
                        .boxed()
                        .flatMap(i -> Stream.concat(changes(lines.get(i)).map(changed -> mutant(lines, i, changed)),
                                                     DEFAULT.matcher(lines.get(i)).matches() ? Stream.empty() : Stream.of(mutant(lines, i, ""))));
    }

    private static boolean isNormative(List<String> lines, int i) {
        var line = lines.get(i);
        var goesOn = i > 0 && lines.get(i - 1).endsWith(",");

        return NORMATIVE.matcher(line).matches()
               && (goesOn || !FOR_PEOPLE.matcher(line).matches() && (ASKED.matcher(line).matches() || !line.startsWith("  ")))
               && !isFarDownATable(lines, i);
    }

    /// The rows of a table are all read the same way, and long tables would take most of the time.
    private static boolean isFarDownATable(List<String> lines, int i) {
        return i >= 4 && IntStream.rangeClosed(i - 4, i).allMatch(n -> lines.get(n).startsWith("|"));
    }

    /// What a reference stands for and what a call changes is said to people.
    private static Stream<String> changes(String line) {
        var from = line.startsWith("| ") && line.matches("\\| \\d+ +\\|.*") ? line.indexOf('|', 1) : line.startsWith("- ") && line.contains(":") ? 2 : line.startsWith("  - ") ? 4 : 0;
        var results = new ArrayList<String>();
        var words = WORD.matcher(line.replaceFirst("^(- \\w+: reference|- effect: changes)\\b.*", "$1"));

        while (words.find()) {
            if (words.start() >= from) {
                results.add(line.substring(0, words.start()) + changed(words.group()) + line.substring(words.end()));
            }
        }
        return results.stream();
    }

    private static String changed(String word) {
        return switch (word.charAt(0)) {
            case '+' -> "-";
            case '-', '*', '/' -> "+";
            case '<', '>', '=', '!' -> word.equals("=") ? "!=" : "=";
            default -> Character.isDigit(word.charAt(0)) ? word + "7" : word + "x";
        };
    }

    private static Mutant mutant(List<String> lines, int at, String changed) {
        var copy = new ArrayList<>(lines);

        copy.set(at, changed);
        return new Mutant(at + 1, lines.get(at), changed, String.join("\n", copy));
    }

    private static Result<Spec> read(Path file, String text) {
        return LANGUAGE.read(file.getFileName().toString(), text, name -> Option.some(file.resolveSibling(name)).filter(Files::exists).map(path -> Result.lift(() -> Files.readString(path)).unwrap()));
    }
}
