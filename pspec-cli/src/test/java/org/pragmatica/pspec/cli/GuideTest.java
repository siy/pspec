package org.pragmatica.pspec.cli;

import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.pspec.proving.Solver;
import org.pragmatica.pspec.reading.Language;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Pattern;
import java.util.stream.Collectors;

import static org.assertj.core.api.Assertions.assertThat;

/// Does what a reader of a guide does. A block that starts with `---` begins the file, one with `## ` puts sections in or
/// replaces them, `state: final` changes that line, and `$ pspec` must print what the guide shows. `...` in a section stands
/// for what was there: what comes before it goes to the beginning, and what comes after it is added, or replaces the part that
/// has the same heading.
class GuideTest {
    private static final Path LANGUAGE = Path.of("..", "language");
    private static final Command COMMAND = Command.command(Language.language().unwrap(), Solver.installed("no-such-solver"));
    private static final Pattern BLOCK = Pattern.compile("(?ms)^```\\n(.*?)^```$");
    private static final Pattern PART = Pattern.compile("(?m)^(?=### )");
    private static final List<String> ORDER = List.of("Trigger", "Input", "On invalid input", "Output", "Failures", "Steps", "Facts", "Rules", "Contract", "Invariants");

    @ParameterizedTest
    @CsvSource({"first-specification.md, lend-book.ps.md, 9", "lists-and-totals.md, lend-class-set.ps.md, 8"})
    void guide_showsWhatTheToolSays_andEndsWithTheExample(String guide, String example, int expected, @TempDir Path folder) throws IOException {
        var sections = new HashMap<String, String>();
        var head = "";
        var runs = 0;

        for (var block : BLOCK.matcher(Files.readString(LANGUAGE.resolve(guide))).results().map(match -> match.group(1)).toList()) {
            if (block.startsWith("$ pspec ")) {
                Files.writeString(folder.resolve(example), file(head, sections));
                assertThat(printed(folder, example, block.lines().findFirst().orElse(""))).isEqualTo(block);
                runs++;
            } else if (block.startsWith("---")) {
                head = block;
            } else if (block.equals("state: final\n")) {
                head = head.replace("state: draft\n", block);
            } else {
                Pattern.compile("(?m)^(?=## )").splitAsStream(block).forEach(section -> sections.merge(section.substring(3, section.indexOf('\n')), section.strip() + "\n", GuideTest::changed));
            }
        }

        assertThat(runs).isEqualTo(expected);
        assertThat(ORDER).containsAll(sections.keySet());
        assertThat(file(head, sections)).isEqualTo(Files.readString(LANGUAGE.resolve("corpus").resolve(example)));
    }

    private static String changed(String old, String section) {
        if (!section.contains("\n...\n")) {
            return section;
        }

        var start = section.substring(0, section.indexOf("...\n"));
        var parts = new ArrayList<>(parts(old.substring(old.indexOf('\n') + 1)));

        parts(section.substring(start.length() + 4)).forEach(part -> {
            var heading = part.substring(0, part.indexOf('\n') + 1);
            var same = parts.stream().filter(other -> heading.startsWith("### ") && other.startsWith(heading)).findFirst();

            same.ifPresentOrElse(other -> parts.set(parts.indexOf(other), part), () -> parts.add(part));
        });

        var between = parts.getFirst().startsWith("### ") ? "\n" : "";

        return start + between + String.join(between, parts);
    }

    private static List<String> parts(String text) {
        return PART.splitAsStream(text).filter(part -> !part.isBlank()).map(part -> part.strip() + "\n").toList();
    }

    private static String file(String head, Map<String, String> sections) {
        return head + ORDER.stream().filter(sections::containsKey).map(sections::get).map(section -> "\n" + section).collect(Collectors.joining());
    }

    private static String printed(Path folder, String example, String line) {
        var outcome = COMMAND.run(List.of(line.split(" ")[2], folder.resolve(example).toString()));

        return line + "\n" + (outcome.out() + outcome.err()).replace(folder + "/", "");
    }
}
