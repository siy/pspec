package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.List;
import java.util.regex.Pattern;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.reading.Vocabulary.Place;


/// One line, the heading it stands under, and what may stand there. `place` is empty under a heading that the language
/// does not have. A heading that is almost right is taken for the one it was meant to be, so that one mistake does not
/// make all lines below it wrong. `goesOn` marks the rest of a value whose first line ended in a comma.
record Placed(int number, String text, Heading heading, boolean goesOn) {
    static final String LIST_ITEM = "- ";
    private static final Pattern HEADING = Pattern.compile("^ *(#{1,6})(?: +|(?=[A-Za-z])|$)(.*)$");

    /// A heading as it should be written. A heading of level 0 is what stands before the first one.
    record Heading(int number, int level, String name, String section, Option<Place> place) {
        static Heading heading(int number, int level, String name, String section, Option<Place> place) {
            return new Heading(number, level, name, section, place);
        }

        String text() {
            return "#".repeat(level) + " " + name;
        }
    }

    static Placed placed(int number, String text, Heading heading, boolean goesOn) {
        return new Placed(number, text, heading, goesOn);
    }

    boolean isHeading() {
        return heading.number() == number;
    }

    Option<Place> place() {
        return heading.place();
    }

    boolean isItem() {
        return text.startsWith(LIST_ITEM) && !goesOn;
    }

    boolean isRow() {
        return text.strip()
                   .startsWith("|");
    }

    /// The name before the colon of a list item; the whole item when there is no colon.
    String key() {
        return text.substring(LIST_ITEM.length())
                   .split(":", 2) [0];
    }

    /// The lines after the frontmatter.
    static List<Placed> lines(String text, Vocabulary vocabulary) {
        var raw = text.split("\n", -1);
        var result = new ArrayList<Placed>();
        var heading = Heading.heading(0, 0, "", "", vocabulary.introduction());

        for (int n = bodyStart(raw); n < raw.length; n++) {
            var line = raw[n].stripTrailing();
            var goesOn = goesOn(result, line);

            heading = goesOn
                      ? heading
                      : heading(line, n + 1, heading, vocabulary);
            result.add(placed(n + 1, line, heading, goesOn));
        }

        return List.copyOf(result);
    }

    private static Heading heading(String line, int number, Heading before, Vocabulary vocabulary) {
        var match = HEADING.matcher(line);

        return match.matches()
               ? heading(match.group(1).length(),
                         match.group(2),
                         number,
                         before,
                         vocabulary)
               : before;
    }

    private static Heading heading(int level, String name, int number, Heading before, Vocabulary vocabulary) {
        var inside = level > 2
                     ? vocabulary.place(before.section(),
                                        "#".repeat(level) + " " + name)
                                 .filter(place -> place.heading()
                                                       .startsWith("#".repeat(level)) && !place.heading()
                                                                                               .startsWith("#".repeat(level + 1)))
                     : Option.<Place> none();
        var section = inside.isPresent()
                      ? Option.<String> none()
                      : section(level, name, before, vocabulary);

        return section.fold(() -> level > 1
                                  ? Heading.heading(number,
                                                    level,
                                                    name,
                                                    level == 2
                                                    ? name
                                                    : before.section(),
                                                    inside)
                                  : Heading.heading(number, level, name, "", vocabulary.introduction()),
                            found -> Heading.heading(number, level, name, found, vocabulary.place(found, "##")));
    }

    /// The section that a heading opens, whatever its level; the title is no section.
    private static Option<String> section(int level, String name, Heading before, Vocabulary vocabulary) {
        return level == 2
               ? Likeness.closest(name, vocabulary.sections())
               : Option.some(name)
                       .filter(vocabulary.sections()::contains)
                       .filter(_ -> before.level() > 0);
    }

    private static boolean goesOn(List<Placed> before, String line) {
        return ! before.isEmpty()
               && line.startsWith(" ")
               && (before.getLast()
                         .isItem() || before.getLast()
                                            .goesOn())
               && before.getLast()
                        .text()
                        .endsWith(",");
    }

    private static int bodyStart(String[] raw) {
        for (int n = 1; n < raw.length; n++) {
            if (raw[n].equals("---")) {
                return n + 1;
            }
        }

        return raw.length;
    }
}
