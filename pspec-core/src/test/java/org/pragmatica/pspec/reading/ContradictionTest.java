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

/// Every case is one change of `take-place.ps.md`; `|` stands for a line break.
class ContradictionTest {
    private static final Path PLACE = Path.of("..", "language", "corpus", "take-place.ps.md");
    private static final Language LANGUAGE = Language.language().unwrap();

    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        - can fail with: NoPlaceOffered|- effect: changes who has a place, and the queue|- inverse: returnOffer; - can fail with: NoPlaceOffered|- effect: none; PS126 Courses.acceptOffer uses up QueuePlace, and has no effect
        - gives: PlaceSource|; - gives: PlaceSource|- inverse: leaveQueue|;       PS126 Courses.source says how it is undone, and has no effect
        - takes: PlaceHold|- can fail with: OfferNotReturned|- effect: changes which places are held, and the queue|- restores; - takes: PlaceHold|- can fail with: OfferNotReturned|- effect: none|- restores; PS126 Courses.returnOffer restores QueuePlace, and has no effect
        - takes: BookOrder|- can fail with: none|- effect: changes which books are ordered; - takes: BookOrder|- can fail with: none|- effect: none; PS126 Books.order is undone by Books.cancelOrder, which has no effect
        - takes: Place|- can fail with: none|- effect: changes who has a place in the course; - takes: Place|- can fail with: none|- effect: changes who has a place in the course|- restores: QueuePlace; PS126 Courses.confirm is undone by Courses.cancel, which restores QueuePlace; but it was never used up
        - takes: PlaceHold|- gives: Place|; - takes: StudentId|- gives: Place|;   PS126 Courses.confirm replaces PlaceHold, which it does not take
        - runs when: PlaceSource is queue|; '';                                   PS127 step holdFreePlace gives PlaceHold, and so does step acceptOffer
        - gives: LetterId|; - gives: RequestedAt|; PS127 step sendLetter gives RequestedAt, which is there from the start
        - inverse: cancelOrder|; '';                                            PS107 step orderBooks does Books.order, which has an effect, and nothing says how that is undone
        - inverse: cancelOrder|; - inverse: cancelOrder|- replaces: QueuePlace|;  PS128 step orderBooks uses up QueuePlace, and so does step acceptOffer
        """)
    void read_refuses(String right, String wrong, String message) throws IOException {
        var text = Files.readString(PLACE);

        assertThat(text).contains(lines(right));
        assertThat(messages(text.replaceFirst(java.util.regex.Pattern.quote(lines(right)), lines(wrong)))).contains(message);
    }

    /// Steps `a`, `b` and `c` are added; what else is wrong with them does not matter here.
    @ParameterizedTest
    @CsvSource(delimiter = ';', textBlock = """
        a, try c / b, try c / c;                             PS134 step c is the fallback of step a and of step b; both can run and fail, so give each its own
        a when queue, try c / b when open, try c / c;        ''
        a when queue, try c / b when queue, try c / c;       PS134 step c is the fallback of step a and of step b
        a, try b / b, fallback, try c / c;                   ''
        a / c;                                               PS134 step c runs as fallback, but no step says `if it fails: try c`
        """)
    void read_wantsOneStepBehindAFallback(String steps, String message) throws IOException {
        var said = messages(with(Files.readString(PLACE), fallbacks(steps)));

        if (message.isEmpty()) {
            assertThat(said).doesNotContain("PS134", "PS2");
        } else {
            assertThat(said).containsOnlyOnce("PS134").contains(message);
        }
    }

    /// `c` holds the place when the offer or the free place fails. So it may not do so beside a third step that holds one
    /// when places are open, though it never meets that step when places go to the queue.
    @Test
    void read_refusesAFactGivenTwice_whenOnlyOneOfTheStepsThatFailExcludesTheOther() throws IOException {
        var steps = """

            ### a
            - runs when: PlaceSource is queue
            - does: Courses.leaveQueue
            - if it fails: try c
            ### b
            - runs when: PlaceSource is open
            - does: Courses.leaveQueue
            - if it fails: try c
            ### c
            - runs when: as fallback
            - does: Letters.send
            """;
        var text = Files.readString(PLACE);

        assertThat(messages(with(text.replace("### sendLetter\n", "### sendLetter\n- runs when: PlaceSource is open\n"), steps))).contains("PS127");
        assertThat(messages(with(text.replace("### sendLetter\n", "### sendLetter\n- runs when: PlaceSource is open\n"), steps.replace("- does: Courses.leaveQueue\n- if it fails: try c\n### c", "- does: Courses.leaveQueue\n### c")))).doesNotContain("PS127");
    }

    /// `c` is always a fallback.
    private static String fallbacks(String steps) {
        return java.util.Arrays.stream(steps.split(" / ")).map(String::strip).map(step -> {
            var when = step.contains("fallback") || step.equals("c") ? "- runs when: as fallback\n" : step.contains("when") ? "- runs when: PlaceSource is " + (step.contains("queue") ? "queue" : "open") + "\n" : "";
            var tries = step.contains("try") ? "- if it fails: try " + step.substring(step.length() - 1) + "\n" : "";

            return "### " + step.charAt(0) + "\n" + when + "- does: Courses.leaveQueue\n" + tries;
        }).collect(java.util.stream.Collectors.joining("", "\n", ""));
    }

    /// The fallback gives what the step before it did not.
    @Test
    void read_accepts_whatAFallbackGivesInstead() throws IOException {
        assertThat(messages(Files.readString(PLACE))).isEmpty();
        assertThat(messages(Files.readString(PLACE)
                                 .replace("- does: Courses.acceptOffer\n", "- does: Courses.acceptOffer\n- if it fails: try holdFreePlace\n")
                                 .replace("- runs when: PlaceSource is open\n", "- runs when: as fallback\n"))).doesNotContain("PS127", "PS128");
    }

    private static String with(String text, String steps) {
        return text.replace("\n## Facts\n", steps + "\n## Facts\n");
    }

    private static String lines(String text) {
        return text.replace('|', '\n');
    }

    private static String messages(String text) {
        return LANGUAGE.read("take-place.ps.md", text, _ -> Option.none()).fold(Cause::message, _ -> "");
    }
}
