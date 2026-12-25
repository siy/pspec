package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;

import java.util.stream.Collectors;

import static org.assertj.core.api.Assertions.assertThat;

/// What an expression is, worked out from the types of what it uses.
class CalculationTest {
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
        - Price: value amount in EUR
        - Fee: value amount in USD
        - Share: value rate
        - Count: value whole number
        - Weight: value decimal number
        - Name: value text
        - Due: value date
        - Seen: value date and time in UTC
        - Opens: value time of day
        - Grace: value duration
        - ToEuro: value exchange rate to EUR
        - Paid: value yes or no
        - Tier: choice of basic, gold
        - Lines: list of Line
        - Line: record of net amount in EUR, units whole number, late yes or no, label text
        - Prices: list of Price
        - Early: value yes or no
        - Other: value %s
        ## Named values
        - Limit: 100.00 EUR
        - Zone: zone, configured
        ## Rules
        ### WorkOut
        - kind: calculation
        - gives: Other
        - Other: `%s`, %s
        """;

    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        amount in EUR;     Price + Limit
        amount in EUR;     Price * Share
        amount in EUR;     Count * Price
        amount in EUR;     Price / 3
        amount in EUR;     Price * (1 + Share)
        amount in EUR;     Weight * ToEuro
        amount in EUR;     Fee * ToEuro
        amount in EUR;     sum of Lines.net
        amount in EUR;     sum of Prices
        amount in EUR;     max of Lines.net
        amount in EUR;     min(Price, Limit, 5.00 EUR)
        decimal number;    Price / Limit
        decimal number;    Count
        decimal number;    Count * 1.5
        rate;              1 - Share
        whole number;      Count + 1
        whole number;      count of Lines
        whole number;      sum of Lines.units
        whole number;      position of Line
        whole number;      days between Due and day of Seen in Zone
        date;              Due + Grace
        date;              Due + 1 month
        date;              day of Seen in "Europe/Madrid"
        time of day;       time of Seen in Zone
        date and time in "Europe/Madrid"; Seen + 2 hours
        duration;          Grace * 2
        yes or no;         any of Lines.late
        yes or no;         Price > Limit
        list of Line;      Lines where net is over 5.00 EUR
        """)
    void read_accepts(String type, String expression) {
        assertThat(messages(PROBE.formatted(type, expression, "exact"))).isEmpty();
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        amount in EUR;     Price + Fee;              `+` does not go with amount in EUR and amount in USD
        amount in EUR;     Price + 1;                `+` does not go with amount in EUR and whole number
        amount in EUR;     Price * Price;            `*` does not go with amount in EUR and amount in EUR
        amount in EUR;     Price * Grace;            `*` does not go with amount in EUR and duration
        amount in EUR;     3 / Price;                `/` does not go with whole number and amount in EUR
        amount in EUR;     Fee;                      this is amount in USD, and Other is amount in EUR
        amount in EUR;     sum of Lines.label;       `sum of` takes numbers, amounts or durations, and this is text
        amount in EUR;     min(Price, Count);        `min` does not go with amount in EUR and whole number
        whole number;      Count * 1.5;              this is decimal number, and Other is whole number
        whole number;      Due - Due;                `-` does not go with date and date
        whole number;      days between Due and Name; `days between` does not go with date and text
        date;              Due + 2 hours;            a date has no time of day, so hours, minutes and seconds cannot be added to it
        date;              day of Due in Zone;       `day of` takes date and time, and this is date
        date;              Seen;                     this is date and time in UTC, and Other is date
        yes or no;         Name < "b";               `<` does not go with text and text
        yes or no;         Tier = basic;             `basic` is no value
        yes or no;         any of Lines.units;       `any of` takes yes or no, and this is whole number
        list of Line;      Lines where net is over 5; `over` does not go with amount in EUR and whole number
        list of Line;      Lines where size is over 5; the items have no field size
        """)
    void read_refuses(String type, String expression, String message) {
        assertThat(messages(PROBE.formatted(type, expression, "exact"))).startsWith("probe.ps.md:34: PS125 Other: " + message).doesNotContain("\n");
    }

    @Test
    void read_acceptsAWholeNumber_whenItIsRoundedToOne() {
        assertThat(messages(PROBE.formatted("whole number", "Count * 1.5", "rounded half up to 1"))).isEmpty();
        assertThat(messages(PROBE.formatted("whole number", "Count * 1.5", "rounded half up to 0.1"))).contains("PS125");
    }

    /// A formula that only helps others has the type it works out to, wherever it stands.
    @Test
    void read_followsOtherFormulas() {
        assertThat(messages(PROBE.formatted("amount in EUR", "net * 2", "exact") + "- net: `half * 2`, exact\n- half: `Price / 2`, exact\n")).isEmpty();
        assertThat(messages(PROBE.formatted("whole number", "net * 2", "exact") + "- net: `half * 2`, exact\n- half: `Price / 2`, exact\n")).contains("PS125 Other: this is amount in EUR, and Other is whole number");
    }

    @ParameterizedTest
    @ValueSource(strings = {"`Price > 0.00 EUR`", "Tier is not basic", "Paid is yes", "Name is missing", "`weekday of Due <= friday`", "`weekday of Seen in Zone != sunday`", "`ToEuro > 0`", "`Share > 0`", "`Name = \"b\"`", "`Seen < 2026-01-01T00:00:00Z`"})
    void read_acceptsACondition(String condition) {
        assertThat(messages(withInvariant(condition))).isEmpty();
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', quoteCharacter = '~', textBlock = """
        `Price + Price`;     PS125 `Price + Price`: this is amount in EUR, and a condition is yes or no
        `Price > 0`;         PS125 `Price > 0`: `>` does not go with amount in EUR and whole number
        `Line.size > 0`;     PS114 Line.size is a field that its fact does not have
        Tier is platinum;    PS125 `Tier is platinum`: `platinum` is none of the cases of Tier
        Name is basic;       PS125 `Name is basic`: `is` takes a choice, and this is text
        """)
    void read_refusesACondition(String condition, String message) {
        assertThat(messages(withInvariant(condition))).isEqualTo("probe.ps.md:37: " + message);
    }

    private static String withInvariant(String condition) {
        return PROBE.formatted("amount in EUR", "Price", "exact") + "## Invariants\n### Holds\n- must hold: " + condition + "\n- else: fails with Broken\n";
    }

    private static String messages(String text) {
        return LANGUAGE.read("probe.ps.md", text, _ -> Option.none())
                       .fold(Cause::message, spec -> spec.questions().stream().map(Cause::message).filter(message -> !message.contains(" PS110 ") && !message.contains(" PS136 ")).collect(Collectors.joining("\n")));
    }
}
