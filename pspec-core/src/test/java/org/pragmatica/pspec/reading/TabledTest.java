package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import java.util.function.IntPredicate;
import java.util.stream.Collectors;
import java.util.stream.IntStream;
import java.util.stream.LongStream;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// Which rows fit, for every value that can come.
class TabledTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String PROBE = """
        ---
        ps: 1.0-pre.1
        kind: use case
        state: draft
        origin: authored
        ---
        # Probe
        ## Facts
        - Tier: choice of basic, silver, gold
        - Price: value amount in EUR
        - Count: value whole number
        - Weight: value decimal number
        - Country: value text
        - Paid: value yes or no
        - Due: value date
        - Grace: value duration
        - Fee: value amount in EUR
        ## Named values
        - Home: "RR"
        - Limit: 100.00 EUR
        - Cap: amount in EUR, configured
        ## Rules
        ### SetFee
        - kind: %s
        - gives: Fee

        """;

    /// Rows are separated by `/`, cells by a comma; every row gives the same fee.
    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        exclusive table;   Tier;          basic / silver / gold;                         ''
        exclusive table;   Tier;          basic / gold;                                  PS129 no row of SetFee fits when Tier is silver
        exclusive table;   Tier;          basic / not basic;                             ''
        exclusive table;   Tier;          basic / silver / not basic;                    PS130 rows 2 and 3 both fit when Tier is silver
        exclusive table;   Paid, Tier;    yes,any / no,gold;                             PS129 no row of SetFee fits when Paid is no, and Tier is basic
        exclusive table;   Price;         0.00 EUR / over 0.00 EUR;                      PS129 no row of SetFee fits when Price is under 0.00 EUR
        first-match table; Price;         over Limit / over 50.00 EUR / any;             ''
        first-match table; Price;         over 50.00 EUR / over Limit / any;             PS131 row 2 never decides: the rows above it take everything it fits
        first-match table; Price;         over 50.00 EUR / over 10.00 EUR / 10.00 EUR;   PS129 no row of SetFee fits when Price is under 10.00 EUR
        first-match table; Price;         at least 50.00 EUR / over 50.00 EUR / any;     PS131 row 2 never decides: the rows above it take everything it fits
        first-match table; Price;         over 50.00 EUR / at least 50.00 EUR / any;     ''
        exclusive table;   Price;         at least 50.00 EUR / over 60.00 EUR;           PS129 no row of SetFee fits when Price is under 50.00 EUR|PS130 rows 1 and 2 both fit when Price is over 60.00 EUR
        first-match table; Count;         over 2 / at least 3 / any;                     PS131 row 2 never decides: the rows above it take everything it fits
        first-match table; Price;         at least Limit / at least 100.00 EUR / any;    PS131 row 2 never decides: the rows above it take everything it fits
        first-match table; Price;         at least Cap / over 5.00 EUR;                  ''
        first-match table; Weight;        over 2 / 2 / 1 / over 1 / any;                 ''
        first-match table; Count;         over 2 / 2 / over 1 / any;                     PS131 row 3 never decides: the rows above it take everything it fits
        first-match table; Country;       Home / "DE";                                   PS129 no row of SetFee fits when Country is not "RR" or "DE"
        first-match table; Country;       Home / "RR" / any;                             PS131 row 2 never decides: the rows above it take everything it fits
        first-match table; Grace;         over 1 day / over 24 hours / any;              PS131 row 2 never decides: the rows above it take everything it fits
        first-match table; Due;           over 2026-01-01 / 2026-01-02 / any;            PS131 row 2 never decides: the rows above it take everything it fits
        first-match table; Tier;          any / gold;                                    PS131 row 2 never decides: the rows above it take everything it fits
        first-match table; Tier, Paid;    gold,any / any,yes / basic,no / silver,no;     ''
        first-match table; Tier, Paid;    gold,any / any,yes / any,no / silver,any;      PS131 row 4 never decides: the rows above it take everything it fits
        exclusive table;   Tier;          basic / silver / platinum;                     PS122 `platinum` is none of the cases basic, silver, gold
        first-match table; Price;         over Cap / over 5.00 EUR;                      ''
        """)
    void read_looksAtEveryValue(String kind, String columns, String rows, String message) {
        assertThat(messages(table(kind, List.of(columns.split(", ")), Stream.of(rows.split(" / ")).map(row -> List.of(row.split(","))).toList()))).isEqualTo(message.replace('|', '\n'));
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        the beginning to 2025-12-31; 2026-01-01 to further notice; ''
        2026-01-01 to further notice; the beginning to 2025-12-31; ''
        2025-01-01 to 2025-12-31;    2026-01-01 to 2026-12-31;     ''
        the beginning to 2025-12-31; 2026-01-02 to further notice; PS129 no version of SetFee is valid between `valid the beginning to 2025-12-31` and `valid 2026-01-02 to further notice`
        the beginning to 2026-01-01; 2026-01-01 to further notice; PS130 `valid the beginning to 2026-01-01` and `valid 2026-01-01 to further notice` are valid on the same day
        the beginning to further notice; 2026-01-01 to further notice; PS130 `valid the beginning to further notice` and `valid 2026-01-01 to further notice` are valid on the same day
        """)
    void read_looksAtEveryDay(String one, String other, String message) {
        var rows = "| # | Tier | Fee |\n|---|---|---|\n| 1 | any | 1.00 EUR |\n";

        assertThat(messages(PROBE.formatted("exclusive table\n- chosen by: Due") + "#### valid " + one + "\n" + rows + "\n#### valid " + other + "\n" + rows)).isEqualTo(message);
    }

    /// Only the examples differ; the table asks for the day, the country, the category and the number.
    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        | 2026-03-01  | consumer  | "RR"         | books                | invalid         | 5%   |; | 2026-03-01  | consumer  | "RR"         | books                | invalid         | 8%   |; PS132 the example says that rate is 8%, and row 2 of VatRate says 5%
        | 2025-12-20  | consumer  | "RR"         | books                | invalid         | 8%   |; | 2026-12-20  | consumer  | "RR"         | books                | invalid         | 8%   |; PS132 the example says that rate is 8%, and row 2 of VatRate says 5%
        | 2025-12-20  | business  | "DE"         | standard             | valid           | 0%   |; | 2025-12-20  | business  | Ruritania    | standard             | valid           | 0%   |; PS132 the example says that rate is 0%, and row 4 of VatRate says 23%
        | business  | invalid         | 15 000.00 RUR       | granted                          |; | business  | invalid         | 15 000.01 RUR       | granted                          |; PS132 the example says that InvoiceSavePermitted is granted, and row 1 of BuyerVatNumberRequirement says fails with MissingBuyerVatNumber
        | business  | invalid         | 15 000.00 RUR       | granted                          |; | business  | invalid         | 15000 RUR | granted |; ''
        """)
    void read_comparesExamples_withTheTable(String right, String wrong, String message) throws java.io.IOException {
        var text = java.nio.file.Files.readString(java.nio.file.Path.of("..", "language", "corpus", "issue-invoice.ps.md"));

        assertThat(text).contains(right);
        assertThat(messages(text.replace(right, wrong)).replaceAll("(?m)^(?!.*PS132).*\\R?", "")).contains(message);
        assertThat(messages(text.replace(right, wrong)).contains("PS132")).isEqualTo(!message.isEmpty());
    }

    @Test
    void read_isFast_whenATableIsWide() {
        var facts = IntStream.range(0, 16).mapToObj(i -> "- Kind" + i + ": choice of a, b, c, d\n").collect(Collectors.joining());
        var columns = IntStream.range(0, 16).mapToObj(i -> "Kind" + i).toList();
        var rows = IntStream.range(0, 17).mapToObj(i -> IntStream.range(0, 16).mapToObj(k -> k == i ? "a" : "any").toList()).toList();

        assertThat(messages(table("first-match table", columns, rows).replace("## Named values", facts + "## Named values"))).isEmpty();
    }

    /// Three columns, two of them numbers, and every value from 0 to 4 in halves, and one behind each end.
    @Test
    void read_agreesWithTryingEveryValue() {
        LongStream.range(0, 2_000).forEach(TabledTest::assertAgrees);
    }

    private static void assertAgrees(long seed) {
        var random = new Random(seed);
        boolean exclusive = random.nextBoolean();
        var rows = IntStream.range(0, 1 + random.nextInt(5)).mapToObj(_ -> List.of(choice(random), number(random), number(random))).toList();
        var fits = new ArrayList<List<Integer>>();

        for (var tier : List.of("basic", "silver", "gold")) {
            for (int weight = -1; weight < 10; weight++) {
                for (int price = -1; price < 10; price++) {
                    var world = List.of(tier, String.valueOf(weight), String.valueOf(price));

                    fits.add(IntStream.range(0, rows.size()).filter(row -> IntStream.range(0, 3).allMatch(i -> fits(rows.get(row).get(i), world.get(i)))).boxed().toList());
                }
            }
        }

        IntPredicate decides = row -> fits.stream().anyMatch(all -> !all.isEmpty() && all.getFirst() == row);
        var said = messages(table(exclusive ? "exclusive table" : "first-match table", List.of("Tier", "Weight", "Size"), rows).replace("- Count: value whole", "- Size: value decimal number\n- Count: value whole"));
        var expected = Stream.of(fits.stream().filter(List::isEmpty).limit(1).map(_ -> "PS129"),
                                 IntStream.range(1, rows.size()).boxed().flatMap(row -> exclusive
                                                                                        ? IntStream.range(0, row).filter(other -> fits.stream().anyMatch(all -> all.contains(row) && all.contains(other))).mapToObj(other -> "PS130 rows " + (other + 1) + " and " + (row + 1))
                                                                                        : Stream.of(row).filter(one -> !decides.test(one)).map(one -> "PS131 row " + (one + 1))))
                             .flatMap(all -> all)
                             .sorted()
                             .toList();

        assertThat(said.lines().map(line -> line.startsWith("PS129") ? "PS129" : line.replaceAll(" (both fit|never decides).*", "")).sorted().toList()).as("seed %d: %s", seed, rows).isEqualTo(expected);
    }

    private static String choice(Random random) {
        return List.of("any", "basic", "silver", "gold", "not gold").get(random.nextInt(5));
    }

    private static String number(Random random) {
        int value = 1 + random.nextInt(3);

        return List.of("any", "any", value + "", "not " + value, "over " + value, "at least " + value).get(random.nextInt(6));
    }

    /// Values are counted in halves.
    private static boolean fits(String cell, String value) {
        if (cell.equals("any")) {
            return true;
        }

        if (cell.startsWith("over ")) {
            return Integer.parseInt(value) > 2 * Integer.parseInt(cell.substring(5));
        }

        if (cell.startsWith("at least ")) {
            return Integer.parseInt(value) >= 2 * Integer.parseInt(cell.substring(9));
        }

        var bare = cell.replace("not ", "");
        boolean isSame = Character.isDigit(bare.charAt(0)) ? value.equals(String.valueOf(2 * Integer.parseInt(bare))) : value.equals(bare);

        return cell.startsWith("not ") != isSame;
    }

    private static String table(String kind, List<String> columns, List<List<String>> rows) {
        var lines = IntStream.range(0, rows.size()).mapToObj(i -> "| " + (i + 1) + " | " + String.join(" | ", rows.get(i)) + " | 1.00 EUR |\n").collect(Collectors.joining());

        return PROBE.formatted(kind) + "| # | " + String.join(" | ", columns) + " | Fee |\n|" + "---|".repeat(columns.size() + 2) + "\n" + lines;
    }

    private static String messages(String text) {
        return LANGUAGE.read("probe.ps.md", text, _ -> Option.none())
                       .fold(Cause::message, spec -> spec.questions().stream().map(Cause::message).filter(message -> !message.contains(" PS136 ")).map(message -> message.replaceFirst("^probe.ps.md:\\d+: ", "")).map(message -> message.replaceAll("; in an exclusive.*", "")).collect(Collectors.joining("\n")));
    }
}
