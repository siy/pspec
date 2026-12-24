package org.pragmatica.pspec.model;

import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

import java.util.Set;

import static org.assertj.core.api.Assertions.assertThat;

class ConditionTest {
    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        Source is queue;                 Source is open;                   true
        Source is queue;                 Source is queue or open;          false
        Source is queue and Kind is new; Source is open;                   true
        Kind is new and Source is queue; Kind is new and Source is open;   true
        Source is queue and Kind is new; Source is queue and Place is set; false
        `days between A and Source is queue`; Source is open;              false
        """)
    void excludes_whenOnePartRulesOutAnother(String one, String other, boolean excluded) {
        assertThat(condition(one).excludes(condition(other))).isEqualTo(excluded);
        assertThat(condition(other).excludes(condition(one))).isEqualTo(excluded);
    }

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        Source is queue;                 Kind is new and Source is queue;  true
        Kind is new and Source is queue; Source is queue;                  false
        Kind is new and Source is queue; Source is queue and Kind is new;  true
        `days between A and B > 1`;      `days between A and B > 1` and Kind is new; true
        """)
    void holdsWith_whenAllPartsAreAmongTheOthers(String one, String other, boolean holds) {
        assertThat(condition(one).holdsWith(condition(other))).isEqualTo(holds);
    }

    private static Condition condition(String text) {
        return Condition.condition(text, Set.of());
    }
}
