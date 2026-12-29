package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.List;

import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.peg.cst.ParseResult;
import org.pragmatica.peg.diagnostic.Diagnostic;
import org.pragmatica.pspec.reading.Vocabulary.Form;
import org.pragmatica.pspec.reading.Vocabulary.Place;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What the parser does not understand. It stops at the first such line. To find the next one, the line is replaced by an
/// example that parses, and the file is parsed again. When the example does not help, the fault is not in that line, so
/// what follows would be a guess and is left for the next run.
record ValueRules(String file,
                  List<Placed> lines,
                  List<Refusal> known,
                  Vocabulary vocabulary,
                  Fn1<ParseResult, String> parse) {
    private static final int MOST = 50;
    private static final int LONGEST_QUOTE = 60;

    /// Lines that are refused already, `known`, are not looked at again.
    static ValueRules valueRules(String file,
                                 List<Placed> lines,
                                 List<Refusal> known,
                                 Vocabulary vocabulary,
                                 Fn1<ParseResult, String> parse) {
        return new ValueRules(file, lines, known, vocabulary, parse);
    }

    /// `text` as given to the parser: with a line break before the first line and after the last.
    List<Refusal> refusals(String text) {
        var refusals = new ArrayList<Refusal>();
        var input = text;

        for (var refusal : known) {
            input = without(input, refusal.line());
        }

        for (var fault = first(input); fault.isPresent() && refusals.size() < MOST; fault = first(input)) {
            var number = Node.lineOf(input,
                                     fault.unwrap().offset());
            var current = input;
            var rest = rest(input, fault.unwrap());
            var repair = line(number).flatMap(line -> repair(current, line, rest, number))
                             .orElse(() -> above(number).flatMap(line -> repair(current, line, "", number)));

            if (repair.isEmpty()) {
                return refusals.isEmpty() && known.isEmpty()
                       ? List.of(general(number, input))
                       : List.copyOf(refusals);
            }

            refusals.add(repair.unwrap().refusal());
            input = repair.unwrap().input();
        }

        return List.copyOf(refusals);
    }

    /// A line found wrong, and the text with an example in its place.
    private record Repair(Refusal refusal, String input) {
        static Repair repair(Refusal refusal, String input) {
            return new Repair(refusal, input);
        }
    }

    /// Nothing, when with the example there the text is still not understood up to the line where reading stopped.
    private Option<Repair> repair(String input, Placed line, String rest, int stopped) {
        return form(line).map(form -> Repair.repair(refusal(line.number(),
                                                            value(form, rest) + where(line)),
                                                    replaced(input, line, form)))
                   .filter(repair -> first(repair.input()).filter(next -> Node.lineOf(repair.input(),
                                                                                      next.offset()) <= stopped)
                                          .isEmpty());
    }

    /// A value that is missing is noticed only on the next line.
    private Option<Placed> above(int number) {
        return Option.from(lines.stream()
                                .filter(line -> line.number() < number
                                                && !line.goesOn()
                                                && !line.text()
                                                        .isBlank())
                                .reduce((_, last) -> last)).filter(Placed::isItem);
    }

    /// The text without a line that is refused already. When nothing is left under its heading, reading would stop there and
    /// hide what is wrong below, so an example stands in for it.
    private String without(String input, int number) {
        var blanked = blanked(input, number);

        return line(number).filter(_ -> stopsAt(blanked) <= nextHeading(number))
                   .flatMap(line -> line.place()
                                        .flatMap(this::anyKey)
                                        .map(example -> replaced(input, line, Placed.LIST_ITEM + example)))
                   .filter(exampled -> stopsAt(exampled) > stopsAt(blanked))
                   .or(blanked);
    }

    private Option<String> anyKey(Place place) {
        return Option.from(place.keys()
                                .stream()
                                .flatMap(key -> vocabulary.form(key)
                                                          .map(form -> key.name() + ": " + form.example())
                                                          .stream())
                                .findFirst());
    }

    private int stopsAt(String input) {
        return first(input).map(fault -> Node.lineOf(input,
                                                     fault.offset()))
                    .or(Integer.MAX_VALUE);
    }

    private int nextHeading(int number) {
        return lines.stream()
                    .filter(line -> line.number() > number && line.isHeading())
                    .mapToInt(Placed::number)
                    .findFirst()
                    .orElse(Integer.MAX_VALUE);
    }

    private String blanked(String input, int number) {
        return line(number).fold(() -> input, line -> replaced(input, line, ""));
    }

    private Option<Diagnostic> first(String input) {
        return Option.from(parse.apply(input).diagnostics().stream().findFirst());
    }

    private Option<Placed> line(int number) {
        return Option.from(lines.stream()
                                .filter(line -> line.number() <= number && !line.goesOn())
                                .reduce((_, last) -> last)
                                .filter(line -> line.number() == number || continues(line, number)));
    }

    private boolean continues(Placed line, int number) {
        return lines.stream()
                    .filter(other -> other.number() > line.number() && other.number() <= number)
                    .allMatch(Placed::goesOn);
    }

    /// What the value of this line should look like; the example is the whole item.
    private Option<Form> form(Placed line) {
        return line.isItem() && known.stream()
                                     .noneMatch(refusal -> refusal.line() == line.number())
               ? line.place()
                     .flatMap(place -> place.key(line.key())
                                            .flatMap(key -> vocabulary.form(key)
                                                                      .map(form -> new Form(key.name(),
                                                                                            key.name()
                                                                                           + ": " + form.example(),
                                                                                            "`" + key.name()
                                                                                           + "` takes " + form.text())))
                                            .orElse(() -> place.item()
                                                               .map(form -> new Form("",
                                                                                     form.example(),
                                                                                     "an item here is " + form.text() + orKeys(place)))))
               : Option.none();
    }

    private static String orKeys(Place place) {
        return place.keys()
                    .isEmpty()
               ? ""
               : ", or one of the keys " + LineRules.quoted(place.keyNames());
    }

    private static String value(Form form, String rest) {
        return form.text() + "; " + (rest.isEmpty()
                                     ? "the line ends too early"
                                     : "not understood from here on: " + rest);
    }

    private static String where(Placed line) {
        return line.text()
                   .contains(" where ")
               ? ". After `where` stands only `<field> is over <value>`; what is done for some items only is a step in a `For each` with `runs when`"
               : "";
    }

    /// What is left of the line at the place where reading stopped.
    private static String rest(String input, Diagnostic at) {
        return shortened(input.substring(at.offset()).strip().lines().findFirst().orElse(""));
    }

    private static String shortened(String text) {
        return text.length() > LONGEST_QUOTE
               ? text.substring(0, LONGEST_QUOTE) + "..."
               : text;
    }

    private Refusal nothingUnder(Placed heading) {
        return refusal(heading.number(),
                       "nothing stands under `" + heading.text()
                      + "`" + heading.place()
                                     .filter(place -> !place.keys()
                                                            .isEmpty())
                                     .map(place -> "; the keys here are " + LineRules.quoted(place.keyNames()))
                                     .orElse(() -> heading.place()
                                                          .flatMap(Place::item)
                                                          .map(form -> "; an item here is " + form.text()))
                                     .or(""));
    }

    /// The fault is not in a value: a heading has nothing under it, or something stands where nothing like it can.
    private Refusal general(int number, String input) {
        return Option.from(lines.stream()
                                .filter(line -> line.number() < number && (line.isHeading() || line.isItem() || line.isRow()))
                                .reduce((_, last) -> last))
                     .filter(last -> last.isHeading()
                                     && last.heading()
                                            .level() > 1
                                     && isHeadingOrEnd(number))
                     .map(this::nothingUnder)
                     .orElse(() -> line(number).flatMap(this::byItself))
                     .or(() -> refusal(number,
                                       "not understood here: `" + shortened(input.lines()
                                                                                 .skip(number)
                                                                                 .findFirst()
                                                                                 .orElse("")
                                                                                 .strip())
                                      + "`"));
    }

    private Option<Refusal> byItself(Placed line) {
        if (line.isHeading() && line.heading().level() > 2) {
            return Option.some(refusal(line.number(),
                                       "`" + line.text()
                                      + "` cannot be read; a name is one word of letters, digits and `_`"));
        }

        if (line.isRow()) {
            return Option.some(refusal(line.number(), "a table row stands where no table can"));
        }

        return line.isItem() || line.isHeading()
               ? Option.some(refusal(line.number(),
                                     "`" + shortened(line.text())
                                    + "` cannot come here; something is missing or wrong above it"))
               : Option.none();
    }

    private boolean isHeadingOrEnd(int number) {
        return lines.stream()
                    .filter(line -> line.number() >= number && !line.text()
                                                                    .isBlank())
                    .findFirst()
                    .map(Placed::isHeading)
                    .orElse(true);
    }

    /// The line and what it goes on on give way to the example. The line numbers stay.
    private String replaced(String input, Placed line, Form form) {
        return replaced(input, line, Placed.LIST_ITEM + form.example());
    }

    private String replaced(String input, Placed line, String instead) {
        var all = new ArrayList<>(List.of(input.split("\n", -1)));

        all.set(line.number(), instead);
        for (int n = line.number() + 1; n < all.size() && isRest(n); n++) {
            all.set(n, "");
        }

        return String.join("\n", all);
    }

    private boolean isRest(int number) {
        return lines.stream()
                    .anyMatch(line -> line.number() == number && line.goesOn());
    }

    private Refusal refusal(int line, String text) {
        return Refusal.refusal(Fault.SYNTAX, file, line, text);
    }
}
