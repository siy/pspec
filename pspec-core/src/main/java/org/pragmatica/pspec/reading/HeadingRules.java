package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashMap;
import java.util.HashSet;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.reading.Vocabulary.Place;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// The title, the sections and the headings inside them: which there are, how they are written, and in which order they
/// stand. The grammar takes a heading that it does not know for commentary.
record HeadingRules(String file, List<Placed> lines, Vocabulary vocabulary) {
    static HeadingRules headingRules(String file, List<Placed> lines, Vocabulary vocabulary) {
        return new HeadingRules(file, lines, vocabulary);
    }

    /// One heading has at most one fault, the first one found.
    List<Refusal> refusals() {
        var byLine = new LinkedHashMap<Integer, Refusal>();

        Stream.of(title(),
                  headings().flatMap(line -> written(line).stream()),
                  inside(),
                  sectionOrder())
              .flatMap(refusals -> refusals)
              .forEach(refusal -> byLine.putIfAbsent(refusal.line(),
                                                     refusal));

        return List.copyOf(byLine.values());
    }

    private Stream<Placed> headings() {
        return lines.stream()
                    .filter(Placed::isHeading);
    }

    private Stream<Refusal> title() {
        return lines.stream()
                    .filter(line -> !line.text()
                                         .isBlank())
                    .limit(1)
                    .filter(line -> !line.isHeading() || line.heading()
                                                             .level() != 1 || line.heading()
                                                                                  .name()
                                                                                  .isEmpty())
                    .map(line -> refusal(line,
                                         "the title comes first after the frontmatter: `# <what the process does>`"));
    }

    private Option<Refusal> written(Placed line) {
        var heading = line.heading();

        if (heading.name().isEmpty()) {
            return Option.some(refusal(line, "a heading with no name"));
        }

        if (!line.text().equals(heading.text().stripTrailing())) {
            return Option.some(refusal(line,
                                       "a heading starts at the beginning of the line and has one space after `#`; write `" + heading.text()
                                      + "`"));
        }

        if (heading.level() != 2 && vocabulary.sections().contains(heading.name()) && opensSection(heading)) {
            return Option.some(refusal(line, "a section has two `#`; write `## " + heading.name() + "`"));
        }

        if (heading.level() == 1) {
            return Option.some(line)
                         .filter(_ -> headings().findFirst()
                                              .filter(first -> first != line)
                                              .isPresent())
                         .map(_ -> refusal(line,
                                           "a second title; a file is one specification, and its sections start with `##`"));
        }

        if (heading.level() > 3 && heading.section().equals("Steps") && heading.name().startsWith("For each ")) {
            return Option.some(refusal(line,
                                       "a `For each` starts with `### For each` and cannot stand inside another one; put the inner one into "
                                      + "a specification of its own, and let a step here run that"));
        }

        return heading.level() == 2 && !vocabulary.sections()
                                                  .contains(heading.name())
               ? Option.some(refusal(line, unknownSection(line)))
               : fixedName(line);
    }

    private static boolean opensSection(Placed.Heading heading) {
        return heading.place()
                      .filter(place -> place.heading()
                                            .equals("##"))
                      .isPresent();
    }

    private String unknownSection(Placed line) {
        var heading = line.heading();

        return "there is no section `" + heading.text()
             + "`; " + heading.place()
                              .fold(() -> sections(line),
                                    place -> "did you mean `## " + place.section() + "`?");
    }

    /// The section before this one is the likely home of a heading with too few `#`.
    private String sections(Placed line) {
        var before = Option.from(headings().takeWhile(other -> other != line)
                                         .map(other -> other.heading()
                                                            .section())
                                         .filter(section -> !vocabulary.headings(section)
                                                                       .isEmpty())
                                         .reduce((_, last) -> last));

        return "the sections are " + String.join(", ", vocabulary.sections()) + before.map(section -> ". Inside " + section
                                                                                                     + " the headings are " + quoted(vocabulary.headings(section)))
                                                                                      .or("");
    }

    /// `### Examples` would be a rule of that name.
    private Option<Refusal> fixedName(Placed line) {
        var heading = line.heading();
        var fixed = vocabulary.headings(heading.section())
                              .stream()
                              .filter(known -> known.endsWith("# " + heading.name()))
                              .toList();

        return fixed.isEmpty() || heading.place()
                                         .isEmpty() || fixed.contains(heading.text())
               ? Option.none()
               : Option.some(refusal(line, "nothing can be named " + heading.name() + "; write " + quoted(fixed)));
    }

    /// Headings that cannot stand where they are. When a section heading is missing, all below it are wrong for the same
    /// reason, so only the first of a section is reported.
    private Stream<Refusal> inside() {
        var reported = new HashSet<Integer>();
        var refusals = new ArrayList<Refusal>();
        int section = 0;
        int level = 1;

        for (var line : headings().toList()) {
            var heading = line.heading();

            if (heading.level() <= 2 || opensSection(heading)) {
                section = line.number();
                level = 2;
                continue;
            }

            var misplaced = heading.place().isEmpty();
            var isKnown = heading.section().isEmpty() || vocabulary.sections().contains(heading.section());

            if (isKnown && (misplaced || heading.level() > level + 1) && reported.add(section)) {
                refusals.add(refusal(line,
                                     misplaced
                                     ? misplaced(heading)
                                     : gap(heading)));
            }

            level = heading.level();
        }

        return refusals.stream();
    }

    private String misplaced(Placed.Heading heading) {
        var allowed = vocabulary.headings(heading.section());
        var where = heading.section().isEmpty()
                    ? " stands before any section"
                    : " cannot stand in " + heading.section() + (allowed.isEmpty()
                                                                 ? ", which has no headings inside"
                                                                 : "; its headings are " + quoted(allowed));
        var home = homes(heading);

        return "`" + heading.text()
             + "`" + where + (home.isEmpty()
                              ? ". Is a section heading missing above?"
                              : ". It belongs to " + String.join(" or ", home) + "; is that heading missing above?");
    }

    /// The sections that have this heading by name, not only as `### <name>`.
    private List<String> homes(Placed.Heading heading) {
        return vocabulary.places()
                         .stream()
                         .filter(place -> place.heading()
                                               .length() > heading.level() + 1 && heading.text()
                                                                                         .startsWith(place.heading()))
                         .map(Place::section)
                         .distinct()
                         .toList();
    }

    private String gap(Placed.Heading heading) {
        var above = "#".repeat(heading.level() - 1) + " ";
        var missing = vocabulary.headings(heading.section()).stream().filter(known -> known.startsWith(above)).toList();

        return "`" + heading.text() + "` needs a heading above it: " + quoted(missing);
    }

    private Stream<Refusal> sectionOrder() {
        var known = headings().filter(line -> line.heading()
                                                  .place()
                                                  .isPresent() && opensSection(line.heading()))
                            .toList();
        var first = new HashMap<String, Placed>();

        known.forEach(line -> first.putIfAbsent(line.heading().section(),
                                                line));
        var once = known.stream().filter(line -> first.get(line.heading().section()) == line).toList();
        var inPlace = longestInOrder(once);
        var twice = known.stream()
                         .filter(line -> !once.contains(line))
                         .map(line -> refusal(line,
                                              "the section " + line.heading()
                                                                   .section()
                                             + " is already on line " + first.get(line.heading().section())
                                                                             .number()));
        var misplaced = once.stream()
                            .filter(line -> !inPlace.contains(line))
                            .map(line -> refusal(line,
                                                 "the section " + line.heading()
                                                                      .section()
                                                + " belongs " + neighbour(line, inPlace)));

        return Stream.concat(twice, misplaced);
    }

    /// As many sections as can stay where they are, so that one section in the wrong place is one fault.
    private List<Placed> longestInOrder(List<Placed> sections) {
        var longest = new ArrayList<List<Placed>>();

        for (var section : sections) {
            var before = longest.stream()
                                .filter(chain -> position(chain.getLast()) < position(section))
                                .max(Comparator.comparingInt(List::size))
                                .orElse(List.of());

            longest.add(Stream.concat(before.stream(), Stream.of(section)).toList());
        }

        return longest.stream()
                      .max(Comparator.comparingInt(List::size))
                      .orElse(List.of());
    }

    private String neighbour(Placed line, List<Placed> inPlace) {
        var before = inPlace.stream()
                            .filter(other -> position(other) < position(line))
                            .reduce((_, last) -> last)
                            .map(other -> "after " + other.heading()
                                                          .section());

        return before.or(() -> inPlace.stream()
                                      .findFirst()
                                      .map(other -> "before " + other.heading()
                                                                     .section()))
                     .orElse("elsewhere");
    }

    private int position(Placed line) {
        return vocabulary.sections()
                         .indexOf(line.heading().section());
    }

    static String quoted(List<String> headings) {
        return headings.stream()
                       .map(heading -> heading.endsWith(" ")
                                       ? "`" + heading + "<name>`"
                                       : "`" + heading + "`")
                       .collect(Collectors.joining(", "));
    }

    private Refusal refusal(Placed line, String text) {
        return Refusal.refusal(Fault.HEADING, file, line.number(), text);
    }
}
