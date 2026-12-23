package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

import static org.assertj.core.api.Assertions.assertThat;

/// Every case is one change of `take-place.md`; `|` stands for a line break.
class ContradictionTest {
    private static final Path PLACE = Path.of("..", "language", "corpus", "take-place.md");
    private static final Language LANGUAGE = Language.language().unwrap();

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        - can fail with: NoPlaceOffered|- effect: changes|- inverse: returnOffer; - can fail with: NoPlaceOffered|- effect: none; PS126 Courses.acceptOffer uses up QueuePlace, and has no effect
        - gives: PlaceSource|; - gives: PlaceSource|- inverse: leaveQueue|;       PS126 Courses.source says how it is undone, and has no effect
        - takes: PlaceHold|- can fail with: OfferNotReturned|- effect: changes|- restores; - takes: PlaceHold|- can fail with: OfferNotReturned|- effect: none|- restores; PS126 Courses.returnOffer restores QueuePlace, and has no effect
        - takes: BookOrder|- can fail with: none|- effect: changes; - takes: BookOrder|- can fail with: none|- effect: none; PS126 Books.order is undone by Books.cancelOrder, which has no effect
        - takes: Place|- can fail with: none|- effect: changes; - takes: Place|- can fail with: none|- effect: changes|- restores: QueuePlace; PS126 Courses.confirm is undone by Courses.cancel, which restores QueuePlace; but it was never used up
        - takes: PlaceHold|- gives: Place|; - takes: StudentId|- gives: Place|;   PS126 Courses.confirm replaces PlaceHold, which it does not take
        - runs when: PlaceSource is queue|; '';                                   PS127 step holdFreePlace gives PlaceHold, and so does step acceptOffer
        - gives: LetterId|; - gives: RequestedAt|; PS127 step sendLetter gives RequestedAt, which is there from the start
        - inverse: cancelOrder|; - inverse: cancelOrder|- replaces: QueuePlace|;  PS128 step orderBooks uses up QueuePlace, and so does step acceptOffer
        """)
    void read_refuses(String right, String wrong, String message) throws IOException {
        var text = Files.readString(PLACE);

        assertThat(text).contains(lines(right));
        assertThat(messages(text.replaceFirst(java.util.regex.Pattern.quote(lines(right)), lines(wrong)))).contains(message);
    }

    /// The fallback gives what the step before it did not.
    @Test
    void read_accepts_whatAFallbackGivesInstead() throws IOException {
        assertThat(messages(Files.readString(PLACE))).isEmpty();
        assertThat(messages(Files.readString(PLACE)
                                 .replace("- does: Courses.acceptOffer\n", "- does: Courses.acceptOffer\n- if it fails: try holdFreePlace\n")
                                 .replace("- runs when: PlaceSource is open\n", "- runs when: as fallback\n"))).doesNotContain("PS127", "PS128");
    }

    private static String lines(String text) {
        return text.replace('|', '\n');
    }

    private static String messages(String text) {
        return LANGUAGE.read("take-place.md", text, _ -> Option.none()).fold(Cause::message, _ -> "");
    }
}
