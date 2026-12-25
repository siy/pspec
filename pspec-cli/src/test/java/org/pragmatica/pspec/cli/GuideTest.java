package org.pragmatica.pspec.cli;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.pragmatica.pspec.proving.Solver;
import org.pragmatica.pspec.reading.Language;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Pattern;
import java.util.stream.Collectors;

import static org.assertj.core.api.Assertions.assertThat;

/// Does what a reader of `first-specification.md` does. A block that starts with `---` begins the file, one with `## ` puts
/// sections in or replaces them, `state: final` changes that line, and `$ pspec` must print what the guide shows.
class GuideTest {
    private static final Path LANGUAGE = Path.of("..", "language");
    private static final Command COMMAND = Command.command(Language.language().unwrap(), Solver.installed("no-such-solver"));
    private static final Pattern BLOCK = Pattern.compile("(?ms)^```\\n(.*?)^```$");
    private static final List<String> ORDER = List.of("Trigger", "Input", "On invalid input", "Output", "Failures", "Facts", "Contract", "Steps");

    @Test
    void guide_showsWhatTheToolSays_andEndsWithTheExample(@TempDir Path folder) throws IOException {
        var sections = new HashMap<String, String>();
        var head = "";
        var runs = 0;

        for (var block : BLOCK.matcher(Files.readString(LANGUAGE.resolve("first-specification.md"))).results().map(match -> match.group(1)).toList()) {
            if (block.startsWith("$ pspec ")) {
                Files.writeString(folder.resolve("lend-book.md"), file(head, sections));
                assertThat(printed(folder, block.lines().findFirst().orElse(""))).isEqualTo(block);
                runs++;
            } else if (block.startsWith("---")) {
                head = block;
            } else if (block.equals("state: final\n")) {
                head = head.replace("state: draft\n", block);
            } else {
                Pattern.compile("(?m)^(?=## )").splitAsStream(block).forEach(section -> sections.put(section.substring(3, section.indexOf('\n')), section.strip() + "\n"));
            }
        }

        assertThat(runs).isEqualTo(9);
        assertThat(sections.keySet()).hasSameElementsAs(ORDER);
        assertThat(file(head, sections)).isEqualTo(Files.readString(LANGUAGE.resolve("corpus").resolve("lend-book.md")));
    }

    private static String file(String head, Map<String, String> sections) {
        return head + ORDER.stream().filter(sections::containsKey).map(sections::get).map(section -> "\n" + section).collect(Collectors.joining());
    }

    private static String printed(Path folder, String line) {
        var outcome = COMMAND.run(List.of(line.split(" ")[2], folder.resolve("lend-book.md").toString()));

        return line + "\n" + (outcome.out() + outcome.err()).replace(folder + "/", "");
    }
}
