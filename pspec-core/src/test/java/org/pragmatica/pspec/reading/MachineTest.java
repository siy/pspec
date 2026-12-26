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
import java.util.Map;

import static org.assertj.core.api.Assertions.assertThat;

/// Every case is one change of `copy-of-a-book.ps.md` or of a process that it runs; `|` stands for a line break.
class MachineTest {
    private static final Path FILE = Path.of("..", "language", "corpus", "copy-of-a-book.ps.md");
    private static final Language LANGUAGE = Language.language().unwrap();

    /// The whole message, so that one mistake is reported once.
    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        - damaged| ~ - damaged|- damaged| ~ 16: PS140 there is already a state damaged
        - damaged| ~ - damaged|- lost| ~ 16: PS140 no transition leads to lost from available, the state that comes first
        overdue, after ~ overdu, after ~ 19: PS140 overdu is no state; did you mean overdue?
        repair-copy: damaged ~ repair-copy: broken ~ 24: PS140 broken is no state; add it under `## States`
        - repair-copy: damaged ~ - mend-copy: damaged ~ 24: PS208 this transition runs mend-copy: there is no file mend-copy.ps.md beside this one
        - return-book: lent to damaged, when Returned.condition is bad| ~ '' ~ 20: PS141 return-book from lent: nothing says where it leads when `Returned.condition is bad`
        lent to damaged, when Returned.condition is bad ~ lent to damaged, when Returned.condition is good ~ 20: PS141 return-book from lent: two transitions apply when `Returned.condition is good`
        lent to damaged, when Returned.condition is bad ~ lent to damaged ~ 20: PS141 return-book from lent: two transitions apply when `Returned.condition is good`
        lent to damaged, when Returned.condition is bad ~ lent to damaged, when Returned.condition is bad and Returned.condition is good ~ 21: PS141 return-book never ends like this, so this transition never happens
        lent to damaged, when Returned.condition is bad ~ lent to damaged, when Returned.condition is not good ~ ''
        lent to damaged, when Returned.condition is bad ~ lent to damaged, when Returned.condition is torn ~ 21: PS125 `Returned.condition is torn`: `torn` is none of the cases of Returned.condition
        lent to damaged, when Returned.condition is bad ~ lent to damaged, when Returned.state is bad ~ 21: PS114 Returned.state is a field that its fact does not have
        lent to damaged, when Returned.condition is bad ~ lent to damaged, when Condition is bad ~ 21: PS141 `when` asks for a result of return-book, which gives Returned and not Condition
        lent to damaged, when Returned.condition is bad ~ lent to damaged, when `Returned.condition != Returned.condition` ~ 21: PS141 a result is asked for by its cases, as in `X.outcome is good`, so that none is forgotten; let a rule in return-book work out a choice
        damaged to available| ~ damaged to available, when RepairedCopy is present| ~ ''
        lent to damaged, when Returned.condition is bad ~ lent to damaged, when Returned.receipt is bad ~ 21: PS125 `Returned.receipt is bad`: `is` takes a choice, and this is reference
        after Loan.dueOn in LibraryZone ~ after Loan.dueOn in LibraryZone, when LetterId is present ~ ''
        after Loan.dueOn in LibraryZone ~ when LetterId is present, after Loan.dueOn in LibraryZone ~ 19: PS001
        after Loan.dueOn in LibraryZone ~ after ~ 19: PS001
        lent to overdue ~ lent overdue ~ 19: PS001
        damaged to available| ~ damaged to available, when RepairedCopy is missing| ~ 24: PS141 repair-copy never ends like this, so this transition never happens
        Loan.dueOn in LibraryZone ~ Loan.dueOn ~ 19: PS101 `after Loan.dueOn` in which zone? A day ends at another time in each; write `after Loan.dueOn in <zone>`
        Loan.dueOn in LibraryZone ~ Loan.id in LibraryZone ~ 19: PS125 `after Loan.id in LibraryZone`: this is text; `after` takes a date, or a date and time
        Loan.dueOn in LibraryZone ~ Loan.returnOn in LibraryZone ~ 19: PS114 Loan.returnOn is a field that its fact does not have
        Loan.dueOn in LibraryZone ~ Loan.dueOn in OtherZone ~ 19: PS142 OtherZone is not known in lent; some way leads there without a process that gives it
        Loan.dueOn in LibraryZone ~ `Loan.dueOn + 3 days` in LibraryZone ~ ''
        Loan.dueOn in LibraryZone ~ `Loan.dueOn + 3 hours` in LibraryZone ~ 19: PS125 `after `Loan.dueOn + 3 hours` in LibraryZone`: a date has no time of day, so hours, minutes and seconds cannot be added to it
        Loan.dueOn in LibraryZone ~ Loan.dueOn in "Europe/Madrid" ~ ''
        lent to overdue, after ~ lent to lent, after ~ ''
        """)
    void read_saysWhatIsWrong(String right, String wrong, String message) throws IOException {
        var text = Files.readString(FILE);

        assertThat(text).contains(lines(right));

        var said = messages(text.replaceFirst(java.util.regex.Pattern.quote(lines(right)), java.util.regex.Matcher.quoteReplacement(lines(wrong))), Map.of());

        if (wrong.equals("lent to lent, after")) {
            assertThat(said).contains("PS142 send-reminder leaves the state as it is, and the time stays passed; it would start again and again")
                            .contains("PS140 no transition leads to overdue");
        } else if (message.endsWith("PS001")) {
            assertThat(said).startsWith("copy-of-a-book.ps.md:" + message + " an item here is `- <spec>: <State> to <State>`").doesNotContain("\n");
        } else {
            assertThat(said).isEqualTo(message.isEmpty() ? "" : "copy-of-a-book.ps.md:" + message);
        }
    }

    /// The loan is known only when every way to the state has it.
    @Test
    void read_refuses_whenTimeStartsAProcessWithoutWhatItNeeds() throws IOException {
        var text = Files.readString(FILE);

        assertThat(messages(text.replace("damaged to available\n", "damaged to available\n- send-reminder: damaged to available, after Loan.dueOn in LibraryZone\n"), Map.of())).isEmpty();
        assertThat(messages(text.replace("damaged to available\n", "damaged to available\n- repair-copy: available to damaged\n- send-reminder: damaged to available, after Loan.dueOn in LibraryZone\n"), Map.of()))
            .isEqualTo("copy-of-a-book.ps.md:26: PS142 Loan is not known in damaged; some way leads there without a process that gives it");
        assertThat(messages(text, Map.of("send-reminder.ps.md", Files.readString(FILE.resolveSibling("send-reminder.ps.md"))
                                                                      .replace("## Input\n- fact: Loan\n", "## Input\n- fact: Loan\n- fact: LetterText\n")
                                                                      .replace("- takes: Loan\n", "- takes: Loan, LetterText\n")
                                                                      .replace("- LetterId: value text\n", "- LetterId: value text\n- LetterText: value text\n"))))
            .isEqualTo("copy-of-a-book.ps.md:19: PS142 time starts send-reminder in lent, so nobody is there to give it LetterText; some way leads there without a process that gives it");
    }

    @Test
    void read_accepts_whatTheTriggerGivesWhenTimeStartsIt() throws IOException {
        var reminder = Files.readString(FILE.resolveSibling("send-reminder.ps.md"))
                            .replace("## Input\n", "## Trigger\n- gives: StartedAt\n\n## Input\n")
                            .replace("- takes: Loan\n", "- takes: Loan, StartedAt\n")
                            .replace("- LetterId: value text\n", "- LetterId: value text\n- StartedAt: value date and time in UTC\n");

        assertThat(messages(Files.readString(FILE), Map.of("send-reminder.ps.md", reminder))).isEmpty();
    }

    @Test
    void read_refuses_whenOneNameMeansTwoThings() throws IOException {
        var repair = Files.readString(FILE.resolveSibling("send-reminder.ps.md")).replace("dueOn date", "dueOn date, title text");

        assertThat(messages(Files.readString(FILE), Map.of("send-reminder.ps.md", repair)))
            .contains("19: PS118 Loan is not the same in send-reminder and in lend-book: here it is `record of id LoanId, lentOn date, dueOn date, title text`, there `record of id LoanId, lentOn date, dueOn date`");
    }

    @Test
    void read_refuses_whenAProcessIsWrongOrADraft() throws IOException {
        var repair = Files.readString(FILE.resolveSibling("repair-copy.ps.md"));

        assertThat(messages(Files.readString(FILE), Map.of("repair-copy.ps.md", repair.replace("state: final", "state: draft"))))
            .isEqualTo("copy-of-a-book.ps.md:24: PS115 this transition runs repair-copy, which is still a draft");
        assertThat(messages(Files.readString(FILE), Map.of("repair-copy.ps.md", repair.replace("- BeyondRepair\n\n", "\n"))))
            .startsWith("copy-of-a-book.ps.md:24: PS208 this transition runs repair-copy: it cannot be used before it is right: repair-copy.ps.md:");
    }

    /// A field of the output that may be missing is a result of its own.
    @Test
    void read_wantsAnAnswer_forAnOutputThatMayBeMissing() throws IOException {
        var back = Files.readString(FILE.resolveSibling("return-book.ps.md"))
                        .replace("- condition: Condition\n", "- condition: Condition\n- fine: Fine, optional\n")
                        .replace("### closeLoan\n", "### fineMember\n- runs when: Condition is bad\n- does: Fining\n\n### closeLoan\n")
                        .replace("### LateFee\n", "### Fining\n- kind: formulas\n- Fine: `PerDay * 10`, exact\n\n### LateFee\n")
                        .replace("- Fee: value amount in EUR\n", "- Fee: value amount in EUR\n- Fine: value amount in EUR\n");
        var text = Files.readString(FILE);

        assertThat(messages(text, Map.of("return-book.ps.md", back))).isEmpty();
        assertThat(messages(text.replace("condition is good", "fine is missing").replace("condition is bad", "fine is present"), Map.of("return-book.ps.md", back))).isEmpty();
        assertThat(messages(text.replace("condition is good", "fine is missing"), Map.of("return-book.ps.md", back)))
            .contains("20: PS141 return-book from lent: nothing says where it leads when `Returned.fine is present and Returned.condition is good`");
    }

    /// A time that may be missing would never come.
    @Test
    void read_refuses_aTimeThatTheRecordMayLeaveOut() throws IOException {
        var reminder = Files.readString(FILE.resolveSibling("send-reminder.ps.md")).replace("dueOn date", "optional dueOn date");
        var lend = Files.readString(FILE.resolveSibling("lend-book.ps.md")).replace("dueOn date", "optional dueOn date");

        var back = Files.readString(FILE.resolveSibling("return-book.ps.md")).replace("dueOn date", "optional dueOn date") + "\n## Invariants\n\n### DayIsKnown\n- must hold: Loan.dueOn is present\n";

        assertThat(messages(Files.readString(FILE), Map.of("send-reminder.ps.md", reminder, "lend-book.ps.md", lend, "return-book.ps.md", back)))
            .contains("19: PS142 `after Loan.dueOn in LibraryZone`: Loan.dueOn may be missing, and then this never happens");
        assertThat(messages(Files.readString(FILE), Map.of("send-reminder.ps.md", reminder))).contains("PS118 Loan is not the same");
    }

    @Test
    void read_refuses_aDraftOfStatesOnlyByItsOpenQuestions() throws IOException {
        var draft = LANGUAGE.read("x.ps.md", Files.readString(FILE).replace("state: final", "state: draft"), _ -> Option.none()).unwrap();

        assertThat(draft.questions()).extracting(question -> question.fault().code()).containsOnly("PS208").hasSize(4);
    }

    private static String lines(String text) {
        return text.replace('|', '\n');
    }

    private static String messages(String text, Map<String, String> instead) {
        return LANGUAGE.read("copy-of-a-book.ps.md",
                             text,
                             name -> Option.option(instead.get(name)).orElse(() -> Option.some(FILE.resolveSibling(name)).filter(Files::exists).map(path -> Result.lift(() -> Files.readString(path)).unwrap())))
                       .fold(Cause::message, _ -> "");
    }
}
