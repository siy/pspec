package org.pragmatica.pspec.reading;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Pattern;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.refusal.Fault;
import org.pragmatica.pspec.refusal.Refusal;


/// What the grammar cannot express and the lines alone can show: operator spelling, the frontmatter, zones, and the
/// forms only a draft may have. It works on files that do not parse too, so their other faults are reported as well.
record TextRules(String file, List<Line> lines, Map<String, String> types, Vocabulary vocabulary) {
    private static final Pattern BARE = Pattern.compile("date and time(?! in \\S)");

    private static final Pattern READ_ON_A_CLOCK = Pattern.compile("\\b(day|weekday|time) of ([A-Za-z_][\\w.]*)(?! in )");

    private static final Pattern BETWEEN = Pattern.compile("\\bdays between (day of [\\w.]+ in (?:\"[^\"]*\"|[\\w.]+)|[\\w.]+) and (day of|[\\w.]+)");

    private static final Pattern DECLARED = Pattern.compile("^- (\\w+): (value|record of) (.*)$");
    private static final List<String> TYPED = List.of("Facts", "Input", "Named values");
    private static final String INSTANT = "date and time";

    /// `text` is the line itself, `joined` the line with those it goes on on.
    record Line(int number, String section, String text, String joined) {
        static Line line(int number, String section, String text, String joined) {
            return new Line(number, section, text, joined);
        }

        String value() {
            return text.substring(text.indexOf(':') + 1)
                       .strip();
        }
    }

    static TextRules textRules(String file, String text, String shared, Vocabulary vocabulary) {
        var lines = lines(text);
        var types = new HashMap<String, String>();

        lines(shared).forEach(line -> addTypes(line, types));
        lines.forEach(line -> addTypes(line, types));

        return new TextRules(file, lines, Map.copyOf(types), vocabulary);
    }

    List<Refusal> refusals() {
        return Stream.of(lines.stream().flatMap(this::operators),
                         frontmatter(),
                         kind(),
                         lines.stream().filter(line -> TYPED.contains(line.section())).flatMap(this::zoneOfType),
                         lines.stream().filter(line -> line.section()
                                                           .equals("Named values")).flatMap(this::configured),
                         lines.stream().filter(line -> line.text()
                                                           .contains("`")).flatMap(this::zoneOfExpression),
                         lines.stream().filter(line -> line.section()
                                                           .equals("Input")).flatMap(this::problemNames),
                         lines.stream().flatMap(this::finalForms))
                     .flatMap(refusals -> refusals)
                     .toList();
    }

    private static List<Line> lines(String text) {
        var raw = text.split("\n", -1);
        var result = new ArrayList<Line>();
        var section = "";

        for (int n = 0; n < raw.length; n++) {
            section = raw[n].startsWith("## ")
                      ? raw[n].substring(3).strip()
                      : section;
            result.add(Line.line(n + 1, section, raw[n], joined(raw, n)));
        }

        return List.copyOf(result);
    }

    private static String joined(String[] raw, int from) {
        var line = new StringBuilder(raw[from].stripTrailing());

        for (int next = from + 1; line.toString().endsWith(",") && next < raw.length; next++) {
            line.append(' ').append(raw[next].strip());
        }

        return line.toString();
    }

    private static void addTypes(Line line, Map<String, String> types) {
        var match = DECLARED.matcher(line.joined());

        if (!line.section().equals("Facts") || !match.find()) {
            return;
        }

        if (match.group(2).equals("value")) {
            types.put(match.group(1),
                      match.group(3).strip());

            return;
        }

        Stream.of(match.group(3).split(","))
              .map(field -> field.strip()
                                 .replaceFirst("^optional\\s+(?=\\w+\\s)",
                                               "")
                                 .split(" ", 2))
              .filter(field -> field.length == 2)
              .forEach(field -> types.put(match.group(1) + "." + field[0],
                                          field[1].strip()));
    }

    private Stream<Refusal> operators(Line line) {
        return vocabulary.operators()
                         .stream()
                         .filter(operator -> line.text()
                                                 .contains(operator.refused()))
                         .map(operator -> refusal(Fault.OPERATOR,
                                                  line,
                                                  "the operator '" + operator.refused()
                                                 + "' is not used; write '" + operator.instead()
                                                 + "'"));
    }

    /// Without a frontmatter that is closed nothing else in the file can be told apart.
    static boolean hasFrontmatter(String text) {
        return text.startsWith("---\n") && text.indexOf("\n---\n", 3) >= 0;
    }

    private Stream<Refusal> frontmatter() {
        if (!lines.getFirst().text().equals("---")) {
            return Stream.of(refusal(Fault.FRONTMATTER,
                                     lines.getFirst(),
                                     "the file starts with its frontmatter: a line `---`, then " + LineRules.quoted(vocabulary.required())
                                    + " as `key: value` lines, then `---`"));
        }

        if (lines.stream().skip(1).noneMatch(line -> line.text()
                                                         .equals("---"))) {
            return Stream.of(refusal(Fault.FRONTMATTER, lines.getFirst(), "the frontmatter has no closing `---`"));
        }

        var entries = lines.stream().skip(1).takeWhile(line -> !line.text()
                                                                    .equals("---")).toList();
        var keys = entries.stream().map(line -> line.text()
                                                    .split(":") [0]
                                                    .strip()).toList();
        var unknown = IntStream.range(0,
                                      keys.size())
                               .filter(i -> !vocabulary.frontmatter()
                                                       .contains(keys.get(i)))
                               .mapToObj(i -> refusal(Fault.FRONTMATTER,
                                                      entries.get(i),
                                                      "there is no frontmatter key '" + keys.get(i) + "'"));
        var missing = vocabulary.required()
                                .stream()
                                .filter(key -> !keys.contains(key))
                                .map(key -> refusal(Fault.FRONTMATTER,
                                                    lines.getFirst(),
                                                    "the frontmatter has no '" + key + "'"));

        return Stream.concat(unknown, missing);
    }

    /// The levels above the process have `## Parts`, and nothing else has it. A group is a level of its own, with a word for it.
    private Stream<Refusal> kind() {
        var sections = lines.stream().map(Line::section).distinct().toList();
        var stated = Option.from(lines.stream()
                                      .skip(1)
                                      .takeWhile(line -> !line.text()
                                                              .equals("---"))
                                      .filter(line -> line.text()
                                                          .startsWith("kind:"))
                                      .findFirst());

        return stated.stream()
                     .flatMap(line -> Stream.of(unknownKind(line),
                                                sections(line, sections),
                                                level(line))
                                            .flatMap(refusals -> refusals));
    }

    private Stream<Refusal> sections(Line line, List<String> present) {
        return vocabulary.kinds()
                         .stream()
                         .flatMap(kind -> kind.section()
                                              .stream())
                         .distinct()
                         .flatMap(section -> {
                                      var kinds = vocabulary.kinds()
                                                            .stream()
                                                            .filter(kind -> kind.section()
                                                                                .filter(section::equals)
                                                                                .isPresent())
                                                            .map(Vocabulary.Kind::name)
                                                            .toList();

                                      return present.contains(section) == kinds.contains(line.value()) || isKnownFromOutside(line, present)
                                             ? Stream.empty()
                                             : Stream.of(ofAnotherKind(line, kinds, section));
                                  });
    }

    /// Of somebody else's system only the calls are known.
    private static boolean isKnownFromOutside(Line line, List<String> present) {
        return line.value()
                   .equals("system") && present.contains("Offers") && !present.contains("Parts");
    }

    private Stream<Refusal> level(Line line) {
        var isSaid = lines.stream()
                          .skip(1)
                          .takeWhile(other -> !other.text()
                                                    .equals("---"))
                          .anyMatch(other -> other.text()
                                                  .startsWith("level:"));

        return isSaid == line.value()
                             .equals("group")
               ? Stream.empty()
               : Stream.of(refusal(Fault.FRONTMATTER,
                                   line,
                                   isSaid
                                   ? "only a group has `level`"
                                   : "which level is this group? Add `level: <word>`, as in `level: company`"));
    }

    private Stream<Refusal> unknownKind(Line line) {
        var names = vocabulary.kinds().stream().map(Vocabulary.Kind::name).toList();

        return names.contains(line.value())
               ? Stream.empty()
               : Stream.of(refusal(Fault.FRONTMATTER,
                                   line,
                                   "there is no kind `" + line.value()
                                  + "`; " + Likeness.closest(line.value(),
                                                             names)
                                                    .fold(() -> "the kinds are " + LineRules.quoted(names),
                                                          name -> "did you mean `" + name + "`?")));
    }

    private Refusal ofAnotherKind(Line line, List<String> kinds, String section) {
        return kinds.contains(line.value())
               ? refusal(Fault.PLACE, line, "a " + line.value() + " has `## " + section + "`; what belongs to this one?")
               : refusal(Fault.FRONTMATTER,
                         line,
                         "`## " + section + "` stands only in a file of the kind " + LineRules.quoted(kinds));
    }

    private Stream<Refusal> zoneOfType(Line line) {
        return (line.text()
                    .startsWith("- ") || line.text()
                                             .startsWith("  ")) && BARE.matcher(line.text()).find()
               ? Stream.of(refusal(Fault.ZONE,
                                   line,
                                   "`date and time` in which zone? Write `date and time in UTC`, `in \"<zone>\"`, or `in <zone fact or named value>`"))
               : Stream.empty();
    }

    private Stream<Refusal> configured(Line line) {
        return line.text()
                   .matches("- \\w+: .*\\bconfigured\\b.*") && !line.text()
                                                                    .matches("- \\w+: [a-z][a-z ]*(?: (?:in|to) (?:\"[^\"]+\"|[A-Z][\\w.]*))?, configured")
               ? Stream.of(refusal(Fault.CONFIGURED_VALUE,
                                   line,
                                   "a configured value states its type only (`- Name: zone, configured`)"))
               : Stream.empty();
    }

    private Stream<Refusal> zoneOfExpression(Line line) {
        var between = BETWEEN.matcher(line.text())
                             .results()
                             .flatMap(match -> Stream.of(match.group(1),
                                                         match.group(2)))
                             .filter(this::isInstant)
                             .map(path -> refusal(Fault.ZONE,
                                                  line,
                                                  "`days between` counts dates and " + path
                                                 + " is a point in time; write `day of " + path
                                                 + " in <zone>`"));
        var onAClock = READ_ON_A_CLOCK.matcher(line.text())
                                      .results()
                                      .filter(match -> isInstant(match.group(2)))
                                      .map(match -> refusal(Fault.ZONE,
                                                            line,
                                                            "`" + match.group()
                                                           + "` in which zone? " + match.group(2)
                                                           + " is a point in time; write `" + match.group()
                                                           + " in <zone>`"));

        return Stream.concat(between, onAClock);
    }

    private boolean isInstant(String path) {
        return types.getOrDefault(path, "")
                    .startsWith(INSTANT);
    }

    private Stream<Refusal> problemNames(Line line) {
        if (!line.joined().matches("- \\w+: .* becomes .*")) {
            return Stream.empty();
        }

        var checks = line.joined()
                         .substring(line.joined().indexOf(':') + 1,
                                    line.joined().lastIndexOf(" becomes "))
                         .strip();

        return checks.matches(".* else \\w+") || checks.matches("(list of )?text, optional")
               ? Stream.empty()
               : Stream.of(refusal(Fault.PROBLEM_NAME,
                                   line,
                                   "which problem is reported when this check fails? End it with `else <ProblemName>`"));
    }

    private Stream<Refusal> finalForms(Line line) {
        if (line.text().startsWith("- must follow:")) {
            return Stream.of(refusal(Fault.MUST_FOLLOW,
                                     line,
                                     "which fact makes this step wait? Have the earlier step give it and list it in `needs`; `must follow` is for drafts"));
        }

        if (!line.text().startsWith("- chosen by:")) {
            return Stream.empty();
        }

        var type = types.getOrDefault(line.value(), "not declared under Facts");

        return type.equals("date")
               ? Stream.empty()
               : Stream.of(refusal(Fault.RULE_DATE,
                                   line,
                                   "a rule version is chosen by a `date`; " + line.value() + " is " + type));
    }

    private Refusal refusal(Fault fault, Line line, String text) {
        return Refusal.refusal(fault, file, line.number(), text);
    }
}
