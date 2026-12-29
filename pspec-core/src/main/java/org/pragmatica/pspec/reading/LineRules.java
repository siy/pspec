package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.List;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.reading.Vocabulary.Key;
import org.pragmatica.pspec.reading.Vocabulary.Place;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// Lines that are meant to be list items or table rows. The grammar takes what it does not know for commentary, so an
/// item without its dash would be left out and nobody would hear of it.
record LineRules(String file, List<Placed> lines, Vocabulary vocabulary) {
    private static final Pattern EMPTY = Pattern.compile("^\\s*[-*+]$");

    private static final Pattern ITEM_ALMOST = Pattern.compile("^\\s*(?:[*+]\\s+|-(?=[A-Za-z])|-\\s*\\t\\s*)(\\S.*)$");

    private static final Pattern CASE = Pattern.compile("^\\s+- ([^:]*?)\\s*:.*$");
    private static final Pattern CHOICE = Pattern.compile("^- [^:]*: choice of (.*)$");
    private static final Pattern KEY_ALMOST = Pattern.compile("^\\s*(?:-\\s+)?([a-z][a-z ]*?)\\s*:.*$");
    private static final String ASKS_FOR = "- asks for:";
    private static final Pattern ALMOST_ASKED = Pattern.compile("^\\s+(?:[-*+].*|\\w+(?:-\\w+)+\\s*:.*)$");
    private static final Pattern ASKED = Pattern.compile("^\\s+- [\\w.]+(?:-\\w+)*: *\\S.*$");

    static LineRules lineRules(String file, List<Placed> lines, Vocabulary vocabulary) {
        return new LineRules(file, lines, vocabulary);
    }

    List<Refusal> refusals() {
        return Stream.of(written(),
                         strangers(),
                         cases(),
                         rows())
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    private Stream<Refusal> written() {
        return lines.stream()
                    .filter(line -> !line.goesOn()
                                    && !line.isHeading()
                                    && !line.isRow())
                    .flatMap(line -> line.place()
                                         .flatMap(place -> written(line, place))
                                         .stream());
    }

    private Option<Refusal> written(Placed line, Place place) {
        if (isAskedFor(line)) {
            return Option.none();
        }

        if (EMPTY.matcher(line.text()).matches()) {
            return Option.some(refusal(line, "a list item with nothing in it"));
        }

        var almost = ITEM_ALMOST.matcher(line.text());

        if (place.hasItems() && almost.matches()) {
            return Option.some(refusal(line,
                                       "an item starts with a dash and one space; write `- " + almost.group(1) + "`"));
        }

        return line.isItem()
               ? withoutColon(line, place)
               : keyInCommentary(line, place);
    }

    private Option<Refusal> keyInCommentary(Placed line, Place place) {
        var key = KEY_ALMOST.matcher(line.text());

        return key.matches()
               ? place.key(key.group(1))
                      .map(Key::name)
                      .map(name -> refusal(line,
                                           "this is not read as `" + name
                                          + "`; write `- " + name
                                          + ": ...` at the beginning of the line"))
               : Option.none();
    }

    /// `- needs DepositHold`, `- needs : DepositHold`
    private Option<Refusal> withoutColon(Placed line, Place place) {
        var hasColon = line.text().contains(":");

        return Option.from(place.keyNames()
                                .stream()
                                .filter(name -> hasColon
                                                ? !line.key()
                                                       .equals(name) && line.key()
                                                                            .strip()
                                                                            .equals(name)
                                                : (line.key() + " ").startsWith(name + " "))
                                .findFirst()).map(name -> refusal(line,
                                                                  "the colon belongs right after the key; write `- " + name
                                                                 + ": ...`"));
    }

    /// List items that cannot stand under their heading. Several in a row are one fault: a heading is missing.
    private Stream<Refusal> strangers() {
        var runs = new ArrayList<List<Placed>>();
        var isOpen = false;

        for (var line : lines) {
            if (line.isHeading() || line.isItem() && !isStranger(line)) {
                isOpen = false;
            } else if (line.isItem() && isOpen) {
                runs.getLast().add(line);
            } else if (line.isItem()) {
                runs.add(new ArrayList<>(List.of(line)));
                isOpen = true;
            }
        }

        return runs.stream()
                   .map(run -> run.size() == 1
                               ? stranger(run.getFirst())
                               : strangers(run));
    }

    private boolean isStranger(Placed line) {
        return line.place()
                   .filter(place -> place.item()
                                         .isEmpty()
                                    && place.key(line.key())
                                            .isEmpty()
                                    && withoutColon(line, place).isEmpty())
                   .isPresent();
    }

    private Refusal stranger(Placed line) {
        var key = line.key().strip();
        var here = line.place().map(Place::keyNames).or(List.of());
        var homes = homes(List.of(key));

        return refusal(line,
                       here.isEmpty()
                       ? "no list item can stand under " + under(line) + homes
                       : "there is no key `" + key
                        + "` under " + under(line) + Likeness.closest(key, here).fold(() -> homes
                                                                                           + "; the keys here are " + quoted(here),
                                                                                      name -> "; did you mean `" + name
                                                                                             + "`?"));
    }

    private Refusal strangers(List<Placed> run) {
        var keys = run.stream().map(Placed::key).map(String::strip).distinct().toList();
        var known = keys.stream()
                        .filter(key -> vocabulary.keys()
                                                 .stream()
                                                 .anyMatch(other -> other.name()
                                                                         .equals(key)))
                        .toList();

        return refusal(run.getFirst(),
                       "this line and the items after it cannot stand under " + under(run.getFirst()) + homes(known)
                      + ". " + (isIntroduction(run.getFirst())
                                ? "A list here would look like part of the specification; write it as sentences"
                                : "Is a heading missing above, or misspelt?"));
    }

    private static boolean isIntroduction(Placed line) {
        return line.heading()
                   .level() == 1;
    }

    private static String under(Placed line) {
        return line.heading()
                   .level() == 0
               ? "the frontmatter"
               : "`" + line.heading()
                           .text() + "`";
    }

    /// Says where keys belong that are known, but not here.
    private String homes(List<String> keys) {
        var homes = vocabulary.places()
                              .stream()
                              .filter(place -> !keys.isEmpty() && place.keyNames()
                                                                       .containsAll(keys))
                              .map(LineRules::home)
                              .distinct()
                              .toList();

        return homes.isEmpty()
               ? ""
               : "; " + quoted(keys) + (keys.size() == 1
                                        ? " belongs to "
                                        : " belong to ") + String.join(" or ", homes);
    }

    private static String home(Place place) {
        return place.heading()
                    .equals("##")
               ? place.section()
               : place.section() + " (" + HeadingRules.quoted(List.of(place.heading())) + ")";
    }

    static String quoted(List<String> names) {
        return names.stream()
                    .map(name -> "`" + name + "`")
                    .collect(Collectors.joining(", "));
    }

    /// An indented item explains a case of the choice above it, or says what a change driver asks for. Any other would be lost, a fact that is indented too.
    private Stream<Refusal> cases() {
        return Stream.concat(notAsked(), notCases());
    }

    private Stream<Refusal> notCases() {
        return lines.stream()
                    .filter(line -> !line.goesOn())
                    .flatMap(line -> CASE.matcher(line.text())
                                         .results()
                                         .filter(found -> !casesAbove(line).contains(found.group(1))
                                                          && !isAskedFor(line)
                                                          && !isKey(line,
                                                                    found.group(1)))
                                         .map(found -> refusal(line,
                                                               "`" + found.group(1)
                                                              + "` is not a case of a choice above; an item starts at the beginning of the line")));
    }

    /// Whether an indented line belongs to an `asks for` above it.
    private boolean isAskedFor(Placed line) {
        return line.text()
                   .startsWith(" ")
               && itemAbove(line).filter(item -> item.text()
                                                     .equals(ASKS_FOR) && item.heading()
                                                                              .equals(line.heading()))
                           .isPresent();
    }

    private Stream<Refusal> notAsked() {
        return lines.stream()
                    .filter(line -> ALMOST_ASKED.matcher(line.text()).matches()
                                    && !ASKED.matcher(line.text()).matches()
                                    && isAskedFor(line))
                    .map(line -> refusal(line,
                                         "what is asked for stands as `  - <process>: <how often>`, as in `  - lend-book: monthly`"));
    }

    private static boolean isKey(Placed line, String name) {
        return line.place()
                   .flatMap(place -> place.key(name))
                   .isPresent();
    }

    private List<String> casesAbove(Placed line) {
        return itemAbove(line).map(this::whole)
                        .map(CHOICE::matcher)
                        .filter(Matcher::matches)
                        .map(choice -> Stream.of(choice.group(1).split(","))
                                             .map(String::strip)
                                             .toList())
                        .or(List.of());
    }

    private Option<Placed> itemAbove(Placed line) {
        return Option.from(lines.stream()
                                .takeWhile(other -> other != line)
                                .filter(Placed::isItem)
                                .reduce((_, last) -> last));
    }

    /// The item with the lines it goes on on.
    private String whole(Placed item) {
        return item.text() + lines.stream()
                                  .dropWhile(line -> line.number() <= item.number())
                                  .takeWhile(Placed::goesOn)
                                  .map(line -> " " + line.text()
                                                         .strip())
                                  .collect(Collectors.joining());
    }

    /// The first line after a table that still has its column marks, but does not start with one.
    private Stream<Refusal> rows() {
        return IntStream.range(1,
                               lines.size())
                        .filter(i -> lines.get(i - 1)
                                          .isRow()
                                     && !lines.get(i)
                                              .isRow()
                                     && lines.get(i)
                                             .text()
                                             .contains("|"))
                        .mapToObj(i -> refusal(lines.get(i),
                                               "a table row starts with `|`"));
    }

    private Refusal refusal(Placed line, String text) {
        return Refusal.refusal(Fault.LINE, file, line.number(), text);
    }
}
