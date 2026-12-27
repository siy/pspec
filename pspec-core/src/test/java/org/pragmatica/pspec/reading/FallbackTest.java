package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.tree.Tree;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

import static org.assertj.core.api.Assertions.assertThat;

/// A fallback that is for some failures only: with the others the process fails.
class FallbackTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String TRY = "try sendInvoice, only for ProviderUnavailable";
    private static final String LISTED = "- SoldOut\n- CardDeclined\n";

    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        try sendInvoice, only for ProviderUnavailable                  ~ - SoldOut, - CardDeclined ~ ''
        try sendInvoice, only for CardDeclined                         ~ - SoldOut, - ProviderUnavailable ~ ''
        try sendInvoice, only for CardDeclined, ProviderUnavailable    ~ - SoldOut ~ ''
        try sendInvoice                                                ~ - SoldOut ~ ''
        try sendInvoice, only for ProviderUnavailable                  ~ - SoldOut ~ Failures leaves out CardDeclined, which the caller can get
        try sendInvoice, only for ProviderUnavailable                  ~ - SoldOut, - CardDeclined, - ProviderUnavailable ~ Failures lists ProviderUnavailable, which never reaches the caller
        try sendInvoice, only for SoldOut                              ~ - SoldOut, - CardDeclined, - ProviderUnavailable ~ PS143 step payByCard tries sendInvoice only for SoldOut, which it cannot fail with; it can fail with CardDeclined, ProviderUnavailable
        try sendInvoice, only for                                      ~ - SoldOut ~ PS00
        """)
    void read_asksForWhatReachesTheCaller(String then, String failures, String message) throws IOException {
        var said = LANGUAGE.read("probe.ps.md", order(then, failures.replace(", ", "\n") + "\n"), _ -> Option.none())
                           .fold(Cause::message, spec -> "");

        assertThat(said).contains(message);
        assertThat(said.isEmpty()).isEqualTo(message.isEmpty());
    }

    @Test
    void tree_saysWhichFailuresEndTheProcess() throws IOException {
        assertThat(tree(TRY, LISTED)).contains("when it fails with CardDeclined, undo reserve goods")
                                     .contains("if it fails with ProviderUnavailable, instead:");
    }

    @Test
    void tree_saysNothingOfUndo_whenEveryFailureHasTheFallback() throws IOException {
        assertThat(tree("try sendInvoice", "- SoldOut\n")).doesNotContain("undo reserve goods").contains("if that fails, instead:");
        assertThat(tree("try sendInvoice, only for CardDeclined, ProviderUnavailable", "- SoldOut\n")).doesNotContain("undo reserve goods");
    }

    private static String tree(String then, String failures) throws IOException {
        return LANGUAGE.read("probe.ps.md", order(then, failures), _ -> Option.none())
                       .flatMap(Tree::tree)
                       .unwrap();
    }

    private static String order(String then, String failures) throws IOException {
        return Files.readString(Path.of("../language/corpus/pay-on-credit.ps.md")).replace(TRY, then).replace(LISTED, failures);
    }
}
