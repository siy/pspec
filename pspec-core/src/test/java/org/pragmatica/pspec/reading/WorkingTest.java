package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// What the formulas of a rule work out to, seen through examples that say something else.
class WorkingTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final String PROBE = """
        ---
        ps: 1.0-pre.1
        kind: use case
        state: draft
        origin: authored
        ---
        # Probe
        ## Facts
        - Price: value amount in EUR
        - Other: value amount in EUR
        - Foreign: value decimal number
        - Exchange: value exchange rate to EUR
        - Count: value whole number
        - Weight: value decimal number
        - Share: value rate
        - Due: value date
        - Since: value date
        - At: value date and time in UTC
        - Wait: value duration
        - Tier: choice of basic, silver, gold
        - Line: record of price amount in EUR, count whole number, paid yes or no
        - Lines: list of Line
        - Answer: value %s
        ## Named values
        - Shop: "Europe/Madrid"
        - Limit: 100.00 EUR
        - Zone: zone, configured
        - Par: exchange rate to EUR, 2
        ## Rules
        ### Work
        - kind: formulas
        - gives: Answer
        - Answer: `%s`, %s

        #### Examples
        | %s | Answer |
        |%s---|
        | %s | %s |
        """;

    /// `gives` is what the refusal says; it is empty when nothing can be said.
    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        amount in EUR;    Price * Count - Other;         exact;                     Price=9.99 EUR,Count=3,Other=0.50 EUR;  1.00 EUR;   29.47 EUR
        amount in EUR;    Price * Share;                 rounded half up to 0.01;   Price=0.50 EUR,Share=5%;                1.00 EUR;   0.03 EUR
        amount in EUR;    Price * Share;                 rounded half even to 0.01; Price=0.50 EUR,Share=5%;                1.00 EUR;   0.02 EUR
        amount in EUR;    Price * Share;                 rounded down to 0.01;      Price=0.50 EUR,Share=5%;                1.00 EUR;   0.02 EUR
        amount in EUR;    Price / 3;                     rounded up to 0.05;        Price=1.00 EUR;                         1.00 EUR;   0.35 EUR
        amount in EUR;    Price - Other;                 rounded half up to 1;      Price=1.00 EUR,Other=3.50 EUR;          1.00 EUR;   -3.00 EUR
        amount in EUR;    Price / 3 * 3;                 exact;                     Price=1.00 EUR;                         2.00 EUR;   1.00 EUR
        amount in EUR;    Price / 3;                     exact;                     Price=1.00 EUR;                         0.33 EUR;   0.3333333333... EUR
        amount in EUR;    Price / Count;                 exact;                     Price=1.00 EUR,Count=0;                 2.00 EUR;   ~~
        amount in EUR;    Foreign * Exchange;            rounded half up to 0.01;   Foreign=19.99,Exchange=4.3215;          1.00 EUR;   86.39 EUR
        amount in EUR;    min(Price, Other, Limit);      exact;                     Price=300.00 EUR,Other=200.00 EUR;      1.00 EUR;   100.00 EUR
        amount in EUR;    max(Price, Other);             exact;                     Price=1 300.00 EUR,Other=200.00 EUR;    1.00 EUR;   1300.00 EUR
        amount in EUR;    Foreign * Par;                 exact;                     Foreign=1.25;                           1.00 EUR;   2.50 EUR
        decimal number;   Price / Other;                 exact;                     Price=3.00 EUR,Other=2.00 EUR;          1;          1.5
        decimal number;   Price / Exchange;              exact;                     Price=3.00 EUR,Exchange=2;              1;          1.5
        decimal number;   (Weight + 1) * 2;              exact;                     Weight=1.5;                             1;          5
        rate;             Share + 5%;                    exact;                     Share=2.5%;                             1%;         7.5%
        rate;             Share * 50%;                   rounded half up to 0.01;   Share=2.5%;                             1%;         ~~
        whole number;     days between Since and Due;    exact;                     Since=2026-02-27,Due=2026-03-01;        1;          2
        whole number;     days between Since and Due;    exact;                     Since=2026-03-01,Due=2026-02-27;        1;          -2
        whole number;     days between Due and day of At in Shop; exact;            Due=2026-03-01,At=2026-03-01T23:30:00Z; 0;          1
        whole number;     days between Due and day of At in UTC;  exact;            Due=2026-03-01,At=2026-03-01T23:30:00Z; 1;          0
        whole number;     days between Due and day of At in Zone; exact;            Due=2026-03-01,At=2026-03-01T23:30:00Z; 7;          ~~
        date;             Due + 1 month;                 exact;                     Due=2026-01-31;                         2026-03-03; 2026-02-28
        date;             Due + 2 weeks;                 exact;                     Due=2026-01-31;                         2026-03-03; 2026-02-14
        date;             Due - 1 year;                  exact;                     Due=2024-02-29;                         2023-03-01; 2023-02-28
        date and time in UTC; At + 1 day;                exact;                     At=2026-03-28T12:00:00Z;                2026-03-29T11:00:00Z; 2026-03-29T12:00:00Z
        date and time in UTC; At + 1 month;              exact;                     At=2026-03-28T12:00:00Z;                2026-03-29T11:00:00Z; ~~
        time of day;      time of At in "Europe/Madrid"; exact;                     At=2026-07-01T12:00:00Z;                12:00;      14:00
        yes or no;        Price > Limit;                 exact;                     Price=100.00 EUR;                       yes;        no
        yes or no;        Price >= Limit;                exact;                     Price=100.00 EUR;                       no;         yes
        yes or no;        weekday of Due = sunday;       exact;                     Due=2026-03-01;                         no;         yes
        yes or no;        Share = 0.05;                  exact;                     Share=5%;                               no;         yes
        amount in EUR;    sum of Lines.price;            exact;                     Lines=(1.50 EUR, 1, yes), (2.00 EUR, 1, no); 1.00 EUR; 3.50 EUR
        amount in EUR;    sum of Lines.price;            exact;                     Lines=empty;                            1.00 EUR;   0.00 EUR
        amount in EUR;    max of Lines.price;            exact;                     Lines=(1.50 EUR, 1, yes), (2.00 EUR, 1, no); 1.00 EUR; 2.00 EUR
        amount in EUR;    max of Lines.price;            exact;                     Lines=empty;                            1.00 EUR;   ~~
        whole number;     count of Lines;                exact;                     Lines=(1.50 EUR, 1, yes), (2.00 EUR, 1, no); 1;     2
        yes or no;        any of Lines.paid;             exact;                     Lines=(1.50 EUR, 1, yes), (2.00 EUR, 1, no); no;    yes
        yes or no;        all of Lines.paid;             exact;                     Lines=(1.50 EUR, 1, yes), (2.00 EUR, 1, no); yes;   no
        whole number;     position of Line;              exact;                     position of Line=2;                     1;          2
        amount in EUR;    Price + Other;                 exact;                     Price=2.00 EUR;                         1.00 EUR;   ~~
        """)
    void read_worksOutAFormula(String type, String expression, String rounding, String values, String said, String gives) {
        var given = Stream.of(values.split(",(?=[A-Z])")).map(value -> value.split("=", 2)).toList();
        var text = PROBE.formatted(type, expression, rounding,
                                   given.stream().map(value -> value[0]).collect(Collectors.joining(" | ")), "---|".repeat(given.size()),
                                   given.stream().map(value -> value[1]).collect(Collectors.joining(" | ")), said);

        assertThat(messages(text)).isEqualTo(gives.isEmpty() ? "" : "PS132 the example says that Answer is " + said + ", and `" + expression + "` gives " + gives);

        if (!gives.isEmpty() && !gives.contains("...")) {
            assertThat(messages(text.replace("| " + said + " |\n", "| " + gives + " |\n"))).isEmpty();
        }
    }

    /// Nothing is passed over in silence: whichever answer of whichever example is changed, it is refused, and only once.
    @Test
    void read_refusesEveryChangedAnswer_ofTheCorpus() throws IOException {
        int changed = 0;

        for (var name : List.of("issue-invoice.ps.md", "reimburse-expense-claim.ps.md")) {
            var lines = Files.readAllLines(CORPUS.resolve(name));

            for (var at : answers(lines)) {
                var cells = lines.get(at[0]).split("(?<=\\|)");
                var wrong = other(cells[at[1]]);
                var altered = new ArrayList<>(lines);

                cells[at[1]] = wrong;
                altered.set(at[0], String.join("", cells));
                assertThat(messages(name, String.join("\n", altered) + "\n").lines().filter(line -> line.startsWith("PS132"))).as("%s:%d %s", name, at[0] + 1, altered.get(at[0])).hasSize(1);
                changed++;
            }
        }

        assertThat(changed).isGreaterThan(40);
    }

    /// The line and the cell of every answer in the examples of formulas.
    private static List<int[]> answers(List<String> lines) {
        var found = new ArrayList<int[]>();
        var formulas = new ArrayList<String>();
        var columns = List.<String> of();
        boolean inExamples = false;

        for (int i = 0; i < lines.size(); i++) {
            var line = lines.get(i);

            if (line.startsWith("### ") || line.startsWith("## ")) {
                formulas.clear();
                inExamples = false;
            } else if (line.matches("- \\w+: `.*`, (exact|rounded.*)")) {
                formulas.add(line.substring(2, line.indexOf(':')));
            } else if (line.equals("#### Examples")) {
                inExamples = true;
                columns = List.of();
            } else if (inExamples && line.startsWith("| ") && columns.isEmpty()) {
                columns = Stream.of(line.split("\\|")).map(String::strip).toList();
            } else if (inExamples && line.startsWith("| ")) {
                for (int k = 1; k < columns.size(); k++) {
                    if (formulas.contains(columns.get(k))) {
                        found.add(new int[]{i, k});
                    }
                }
            }
        }

        return found;
    }

    private static String other(String cell) {
        var text = cell.replace("|", "").strip();

        return " " + switch (text) {
            case "yes" -> "no";
            case "no" -> "yes";
            case "empty" -> "(1, 75.00 RUR, 60.00 RUR, 60.00 RUR, 15.00 RUR)";
            default -> text.startsWith("(") ? "empty" : "9" + text;
        } + " |";
    }

    private static String messages(String text) {
        return messages("probe.ps.md", text);
    }

    private static String messages(String file, String text) {
        return LANGUAGE.read(file, text, name -> Option.some(CORPUS.resolve(name)).filter(Files::exists).map(path -> Result.lift(() -> Files.readString(path)).unwrap()))
                       .fold(Cause::message, spec -> spec.questions().stream().map(Cause::message).filter(message -> !message.contains(" PS136 ")).collect(Collectors.joining("\n")))
                       .replaceAll("(?m)^[\\w.-]+:\\d+: ", "");
    }
}
