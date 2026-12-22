package org.pragmatica.pspec;

import org.junit.jupiter.api.Test;
import org.pragmatica.peg.PegParser;

import java.io.IOException;
import java.nio.charset.StandardCharsets;

import static org.assertj.core.api.Assertions.assertThat;

class GrammarTest {
    @Test
    void fromGrammar_succeeds_forShippedGrammar() throws IOException {
        try (var grammar = GrammarTest.class.getResourceAsStream("pspec.peg")) {
            var text = new String(grammar.readAllBytes(), StandardCharsets.UTF_8);

            assertThat(PegParser.fromGrammar(text).isSuccess()).isTrue();
        }
    }
}
