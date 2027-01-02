package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Division;
import org.pragmatica.pspec.model.Division.Crossing;
import org.pragmatica.pspec.model.Division.Group;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.tree.Tree;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import static org.assertj.core.api.Assertions.assertThat;

/// Every case is one change of the library, its subsystems or their processes; `|` stands for a line break.
class SystemTest {
    private static final Path CORPUS = Path.of("..", "language", "corpus");
    private static final String SYSTEM = "Library.system.ps.md";
    private static final Language LANGUAGE = Language.language().unwrap();

    /// The whole message, so that one mistake is reported once. A row that began with `#` would be taken for a comment.
    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        - Letters| ~ - Leters| ~ 14: PS208 this part is Leters: there is no file Leters.subsystem.ps.md, nor one of a system or a group, beside this one or in a folder Leters
        - Letters| ~ - Letters|- Letters| ~ 15: PS145 Letters is already listed
        - is: ours|- told by: head of the desk ~ - is: our|- told by: head of the desk ~ 22: PS122 DeskTeam is `our`; did you mean `ours`?
        return-book: quarterly ~ return-book: daily ~ 22: PS122 DeskTeam asks for return-book `daily`; write one of `weekly`, `monthly`, `quarterly`, `yearly`, `every few years`
        return-book: quarterly ~ return-book: quarterly|  - return-book: yearly ~ 22: PS147 DeskTeam asks for return-book twice; say once how often
        return-book: quarterly ~ return-book: quarterly|  - return-books: yearly ~ 22: PS145 DeskTeam asks for return-books, which is listed nowhere; did you mean return-book?
        return-book: quarterly ~ return-book: quarterly|  - copy-of-a-book: yearly ~ 22: PS147 DeskTeam asks for copy-of-a-book, which has states and does nothing by itself; name the processes between its states
        - decides: fees and deposits| ~ '' ~ 51: PS147 TownCouncil does not say `decides`
        |### Bookbinder ~ |### TownCouncil ~ 51: PS147 TownCouncil is already listed
        |## Change drivers ~ |## Change driver ~ 20: PS004 there is no section `## Change driver`; did you mean `## Change drivers`?
        - lend-class-set: quarterly ~ * lend-class-set: quarterly ~ 35: PS005 what is asked for stands as `  - <process>: <how often>`, as in `  - lend-book: monthly`
        - lend-class-set: quarterly ~ lend-class-set: quarterly ~ 35: PS005 what is asked for stands as `  - <process>: <how often>`, as in `  - lend-book: monthly`
        """)
    void read_saysWhatIsWrong_inASystem(String right, String wrong, String message) throws IOException {
        assertThat(messages(SYSTEM, changed(Map.of(), SYSTEM, right, wrong))).isEqualTo(SYSTEM + ":" + message);
    }

    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        Lending ~ - return-book| ~ - return-book|- return-book| ~ 16: PS145 return-book is already a part
        Lending ~ - return-book| ~ - return-books| ~ 15: PS208 this part is return-books: there is no file return-books.ps.md beside this one
        Lending ~ - from: lend-book ~ - from: repair-copy ~ 20: PS146 Loan is offered from repair-copy, which is no process here
        Lending ~ - from: lend-book ~ - ends: 2027-06-30 ~ 20: PS146 which process gives Loan? Add `- from: <process>`
        Lending ~ - from: lend-book ~ - from: lend-book|- ends: next summer ~ 20: PS122 Loan ends on a day, written as in `2027-06-30`, and not on `next summer`
        Lending ~ - from: lend-book ~ - from: lend-book|- instead: LoanWithFee ~ 20: PS146 in place of Loan there is to be LoanWithFee, and that is no other offer of this file
        Letters ~ - Loan, from ~ - Loans, from ~ 16: PS146 Lending does not offer Loans; did you mean Loan?
        Letters ~ from Lending ~ from Lendings ~ 16: PS208 this comes from Lendings: there is no file Lendings.subsystem.ps.md, nor one of a system or a group, beside this one or in a folder Lendings
        """)
    void read_saysWhatIsWrong_inASubsystem(String name, String right, String wrong, String message) throws IOException {
        var file = name + ".subsystem.ps.md";

        assertThat(messages(file, changed(Map.of(), file, right, wrong)).lines().findFirst()).hasValue(file + ":" + message);
    }

    @Test
    void read_refuses_aUseThatNothingNeeds() throws IOException {
        var files = changed(Map.of(), "Workshop.subsystem.ps.md", "- repair-copy\n", "- repair-copy\n\n## Uses\n- Loan, from Lending\n");

        assertThat(messages("Workshop.subsystem.ps.md", files)).isEqualTo("Workshop.subsystem.ps.md:14: PS146 no process here uses Loan");
    }

    @Test
    void read_refuses_aUseThatIsNotSaid() throws IOException {
        var files = changed(Map.of(), "Letters.subsystem.ps.md", "\n## Uses\n- Loan, from Lending\n", "");

        assertThat(messages("Letters.subsystem.ps.md", files)).isEmpty();
        assertThat(messages(SYSTEM, files))
            .isEqualTo("Library.system.ps.md:14: PS146 Letters uses Loan of Lending and does not say so; add `- Loan, from Lending` under `## Uses` in its file");
    }

    @Test
    void read_refuses_aProcessInTwoSubsystems() throws IOException {
        assertThat(messages(SYSTEM, changed(Map.of(), "Workshop.subsystem.ps.md", "- repair-copy\n", "- repair-copy\n- return-book\n")))
            .contains("Library.system.ps.md:15: PS145 return-book is a part of Lending and of Workshop; it can have one place only");
    }

    /// The states are left out here: they would compare the two facts themselves.
    @Test
    void read_refuses_aFactThatMeansSomethingElseWhereItIsUsed() throws IOException {
        var files = changed(changed(Map.of(), "send-reminder.ps.md", "dueOn date", "dueOn date, title text"), "Lending.subsystem.ps.md", "- copy-of-a-book\n", "");

        assertThat(messages(SYSTEM, files))
            .isEqualTo("Library.system.ps.md:14: PS118 Loan is not the same in lend-book, which gives it, and in send-reminder, which uses it: there it is `record of id LoanId, lentOn date, dueOn date`, here `record of id LoanId, lentOn date, dueOn date, title text`");
    }

    @Test
    void read_refuses_aChangeDriverThatOnlyTheProcessNames() throws IOException {
        var files = changed(Map.of(), "repair-copy.ps.md", "origin: authored\n", "origin: authored\ndriver: Insurer\n");

        assertThat(messages(SYSTEM, files)).isEqualTo("Library.system.ps.md:20: PS147 repair-copy names Insurer as a change driver; how often does Insurer ask for it?");
    }

    @Test
    void read_refuses_whenAFileIsWrongOrADraft() throws IOException {
        assertThat(messages(SYSTEM, changed(Map.of(), "Workshop.subsystem.ps.md", "state: final", "state: draft")))
            .isEqualTo("Library.system.ps.md:15: PS115 this part is Workshop, which is still a draft");
        assertThat(messages(SYSTEM, changed(Map.of(), "Workshop.subsystem.ps.md", "- repair-copy", "- mend-copy")))
            .startsWith("Library.system.ps.md:15: PS208 this part is Workshop: it cannot be used before it is right: Workshop.subsystem.ps.md:");
        assertThat(messages("Workshop.subsystem.ps.md", changed(Map.of(), "repair-copy.ps.md", "state: final", "state: draft")))
            .isEqualTo("Workshop.subsystem.ps.md:11: PS115 this part is repair-copy, which is still a draft");
    }

    @Test
    void read_doesNotTakeASectionForAName_whenTheOneBeforeItIsMissing() throws IOException {
        assertThat(messages("Letters.subsystem.ps.md", changed(Map.of(), "Letters.subsystem.ps.md", "## Parts\n- send-reminder\n\n", "")))
            .contains("3: PS145 a subsystem has `## Parts`; what belongs to this one?")
            .contains("PS001 `## Uses` cannot come here; something is missing or wrong above it");
    }

    @Test
    void read_refuses_aFileOfAnotherKind() throws IOException {
        assertThat(messages(SYSTEM, changed(Map.of(), SYSTEM, "kind: system", "kind: systen"))).contains("3: PS003 there is no kind `systen`; did you mean `system`?");
        assertThat(messages("lend-book.ps.md", changed(Map.of(), "lend-book.ps.md", "kind: use case", "kind: subsystem")))
            .isEqualTo("lend-book.ps.md:3: PS145 a subsystem has `## Parts`; what belongs to this one?");
    }

    private static String level(String kind, String parts) {
        return "---\nps: 1.0-pre.1\n" + kind + "\nstate: final\norigin: authored\n---\n# It\n\n## Parts\n" + parts;
    }

    /// The library in a folder, and beside it another system with a process of the same name.
    private static Map<String, String> town() throws IOException {
        var files = new HashMap<String, String>();

        for (var name : List.of(SYSTEM, "Lending.subsystem.ps.md", "Letters.subsystem.ps.md", "Workshop.subsystem.ps.md", "lend-book.ps.md",
                                "lend-class-set.ps.md", "return-book.ps.md", "copy-of-a-book.ps.md", "send-reminder.ps.md", "repair-copy.ps.md")) {
            files.put("Library/" + name, Files.readString(CORPUS.resolve(name)));
        }

        files.computeIfPresent("Library/" + SYSTEM, (_, text) -> text.replace("Payments, from outside", "Payments, from Museum\n- Letters, from outside"));
        files.computeIfPresent("Library/Letters.subsystem.ps.md", (_, text) -> text.replace("\n## Keeps\n- letters that were sent: Letters, read by member service\n", ""));
        files.put("Museum/Museum.system.ps.md", level("kind: system", "- send-reminder\n\n## Offers\n\n### Payments\n- take: send-reminder\n- return: send-reminder\n- giveBack: send-reminder\n\n## Uses\n- Letters, from outside\n"));
        files.put("Museum/send-reminder.ps.md", files.get("Library/send-reminder.ps.md"));
        files.put("Town.group.ps.md", level("kind: group\nlevel: town", "- Library\n- Museum\n\n## Uses\n- Letters, from outside\n"));

        return files;
    }

    private static Result<Spec> readTown(Map<String, String> files) {
        return LANGUAGE.read("Town.group.ps.md", files.get("Town.group.ps.md"), name -> Option.option(files.get(name)));
    }

    @Test
    void division_ofAGroup_hasTheSystemsWithTheirParts() throws IOException {
        var spec = readTown(town()).unwrap();
        var division = spec.division().unwrap();

        assertThat(division.boundaries().getFirst().crossings()).containsExactly(Crossing.Calls.calls("Library", "Payments", List.of("giveBack", "return", "take"), List.of("send-reminder")));
        assertThat(division.areas()).extracting(Division.Area::name).containsExactly("Library", "Museum");
        assertThat(division.areas().getFirst().parts()).extracting(Division.Area::name).containsExactly("Lending", "Letters", "Workshop");
        assertThat(division.areas().getLast().processes()).containsExactly("send-reminder");
        assertThat(Tree.tree(spec).unwrap()).contains("├─ library\n│  ├─ lending\n│  │  ├─ lend book\n");
    }

    @Test
    void read_refuses_aGroup_whenSomethingBelowItIsWrong() throws IOException {
        var files = town();

        files.remove("Library/repair-copy.ps.md");

        assertThat(readTown(files).fold(Cause::message, _ -> "")).startsWith("Town.group.ps.md:11: PS208 this part is Library: it cannot be used before it is right:");
    }

    /// `what` is changed in `file`, and the town says it, or the file itself does.
    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        Museum/Museum.system.ps.md ~ - giveBack: send-reminder| ~ '' ~ 11: PS146 Library calls Payments.giveBack, and Museum does not offer it
        Museum/Museum.system.ps.md ~ ### Payments ~ ### Payment ~ 11: PS146 Museum does not offer Payments, which Library uses
        Library/Library.system.ps.md ~ from Museum ~ from Bank ~ 11: PS146 Library uses Payments from Bank, which is no system beside it
        Town.group.ps.md ~ - Letters, from outside ~ - Letter, from outside ~ 11: PS146 Library uses Letters from outside, and this file does not say where that is; add `- Letters, from outside` under `## Uses`
        Town.group.ps.md ~ - Letters, from outside ~ - Letter, from outside ~ 15: PS146 nothing here calls Letter
        Town.group.ps.md ~ from outside| ~ from outside||## Change drivers||### Town|- known as: Library.TownCouncil, Library.Council| ~ 19: PS147 Town is known as Library.Council, and there is no such change driver below
        Museum/Museum.system.ps.md ~ - giveBack: send-reminder ~ - giveBack: send-remainder ~ PS146 Payments is answered by send-remainder, which is no process here
        Museum/Museum.system.ps.md ~ - giveBack: send-reminder ~ - calls: giveBack ~ PS146 `calls` is for a system that is known from outside only
        Museum/Museum.system.ps.md ~ - take: send-reminder|- return: send-reminder|- giveBack: send-reminder ~ - from: send-reminder ~ PS146 a system offers calls; for each call of Payments say which process answers it
        Library/Library.system.ps.md ~ |- Letters, from outside ~ '' ~ PS148 who is behind Letters? Something here calls Letters.remind
        Library/Letters.subsystem.ps.md ~ - Loan, from Lending| ~ - Loan, from Lending||## Keeps|- letters: Letters| ~ PS148 Letters is kept here, and does not come from outside
        Library/Workshop.subsystem.ps.md ~ : Workshop ~ : Workshop, Loans ~ PS148 Loans is kept in two places; say once who keeps it
        Library/Workshop.subsystem.ps.md ~ : Workshop ~ : Workshop, Bench ~ PS148 Workshop keeps Bench, and nothing calls it
        Library/Workshop.subsystem.ps.md ~ : Workshop ~ : the workshop ~ PS148 `the workshop` is no name of an adapter
        """)
    void read_saysWhatIsWrong_aboutAdapters(String file, String right, String wrong, String message) throws IOException {
        var files = changed(town(), file, right, wrong);

        assertThat(readTown(files).fold(Cause::message, _ -> "")).contains(message);
    }

    @Test
    void division_tells_whoAsksInTwoSystemsUnderTwoNames() throws IOException {
        var files = changed(town(), "Museum/Museum.system.ps.md", "from outside\n", "from outside\n\n## Change drivers\n\n### Council\n- decides: what it costs\n- is: followed\n- told by: itself\n- asks for:\n  - send-reminder: yearly\n");

        files = changed(files, "Town.group.ps.md", "from outside\n", "from outside\n\n## Change drivers\n\n### Council\n- known as: Library.TownCouncil, Museum.Council\n");

        assertThat(readTown(files).unwrap().division().unwrap().boundaries().getFirst().crossings())
            .contains(Crossing.Asks.asks("Council", "followed", List.of("lend-book", "return-book", "send-reminder", "send-reminder")));
    }

    @Test
    void read_accepts_aSystemThatIsKnownFromOutsideOnly() {
        var text = "---\nps: 1.0-pre.1\nkind: system\nstate: final\norigin: authored\n---\n# Bank\n\n## Offers\n\n### Payments\n- calls: take, giveBack\n";

        assertThat(messages("Bank.system.ps.md", Map.of("Bank.system.ps.md", text))).isEmpty();
    }

    private static List<String> questions(Map<String, String> files) {
        return readTown(files).unwrap().division().unwrap().questions();
    }

    @Test
    void division_asks_aboutWhatIsBegunAndNotFinished() throws IOException {
        var classSet = "Library: lend-class-set changes which copies are in a box with Desk.pack, which can be undone, and no process ends it; when does it end?";
        var unread = changed(town(), "Library/Workshop.subsystem.ps.md", ", read by the bookbinder", "");
        var council = "from outside\n\n## Change drivers\n\n### TownCouncil\n- decides: what it costs\n- is: followed\n- told by: itself\n- asks for:\n  - send-reminder: yearly\n";
        var sameName = changed(town(), "Museum/Museum.system.ps.md", "from outside\n", council);
        var silent = changed(town(), "Town.group.ps.md", "\n\n## Uses\n- Letters, from outside\n", "\n");

        silent.put("Museum/Museum.system.ps.md", level("kind: system", "- send-reminder\n"));
        silent.put("Library/Library.system.ps.md", silent.get("Library/Library.system.ps.md").replace("## Uses\n- Payments, from Museum\n- Letters, from outside\n\n", ""));
        for (var name : List.of("Lending", "Workshop")) {
            silent.computeIfPresent("Library/" + name + ".subsystem.ps.md", (_, text) -> text.substring(0, text.indexOf("\n## Keeps")));
        }

        assertThat(questions(town())).containsExactly(classSet);
        assertThat(questions(unread)).contains("Library: copies under repair: filled by repair-copy, and nobody reads it; who works with it?");
        assertThat(questions(sameName)).contains("TownCouncil asks for changes in Library and in Museum; is that the same one? If so, say it here, with `- known as: Library.TownCouncil, Museum.TownCouncil`");
        assertThat(questions(silent)).contains("Museum: who is behind Letters? No file says it, under `## Keeps` or `## Uses`", classSet);
    }

    @Test
    void read_asks_whatAGroupIsCalled() {
        assertThat(messages("Town.group.ps.md", Map.of("Town.group.ps.md", level("kind: group", "- Library\n"))))
            .contains("Town.group.ps.md:3: PS003 which level is this group? Add `level: <word>`, as in `level: company`");
        assertThat(messages("Town.system.ps.md", Map.of("Town.system.ps.md", level("kind: system\nlevel: town", "- Library\n"))))
            .contains("Town.system.ps.md:3: PS003 only a group has `level`");
    }

    /// Nobody has counted yet: what crosses is known all the same.
    @Test
    void division_isKnown_withoutChangeDrivers() throws IOException {
        var text = Files.readString(CORPUS.resolve(SYSTEM));
        var spec = read(SYSTEM, Map.of(SYSTEM, text.substring(0, text.indexOf("## Change drivers")))).unwrap();
        var division = spec.division().unwrap();

        assertThat(division.groups()).isEmpty();
        assertThat(division.boundaries()).hasSize(2);
        assertThat(Tree.tree(spec).unwrap()).contains("├─ lending\n│  ├─ lend book\n");
    }

    @Test
    void division_tells_whatCrosses() throws IOException {
        var letters = division(Map.of()).boundaries().getFirst();

        assertThat(letters.one() + " " + letters.other()).isEqualTo("Lending Letters");
        assertThat(letters.crossings()).containsExactly(Crossing.Uses.uses("Letters", "Loan", List.of("lend-book"), Option.none(), Option.none()),
                                                        Crossing.Runs.runs("copy-of-a-book", "send-reminder"),
                                                        Crossing.Asks.asks("TownCouncil", "followed", List.of("lend-book", "return-book", "send-reminder")));
    }

    @Test
    void division_tells_whenAnOfferEnds() throws IOException {
        var files = changed(Map.of(), "Lending.subsystem.ps.md", "### Loan\n- from: lend-book\n", "### Loan\n- from: lend-book\n- ends: 2027-06-30\n- instead: ClassLoan\n\n### ClassLoan\n- from: lend-class-set\n");

        assertThat(Tree.tree(read(SYSTEM, files).unwrap()).unwrap()).contains("(ends 2027-06-30,").contains("offers class loan, which nobody uses");
    }

    @Test
    void division_tells_whatBothSidesChange() throws IOException {
        var files = changed(changed(Map.of(), "send-reminder.ps.md", "Letters.remind", "Loans.remind"), "send-reminder.ps.md", "### Adapter Letters", "### Adapter Loans");

        files = changed(files, "Letters.subsystem.ps.md", "\n## Keeps\n- letters that were sent: Letters, read by member service\n", "");

        assertThat(division(files).boundaries().getFirst().crossings()).contains(Crossing.Changes.changes("Loans"));
    }

    /// Two thirds is enough, and a little less is not.
    @Test
    void groups_areDrawn_atTwoThirds() {
        var two = Map.of("A", often("yearly"), "B", often("yearly"));
        var one = Map.of("A", often("yearly"));

        assertThat(groups(Map.of("p-one", Map.of("A", 2L, "B", 1L), "p-two", one))).containsExactly(List.of("p-one", "p-two"));
        assertThat(groups(Map.of("p-one", Map.of("A", 199L, "B", 101L), "p-two", one))).containsExactly(List.of("p-one"), List.of("p-two"));
        assertThat(groups(Map.of("p-one", two, "p-two", one))).containsExactly(List.of("p-one"), List.of("p-two"));
    }

    /// `p-one` and `p-three` have only half in common, and both belong to `p-two`.
    @Test
    void groups_joinWhatIsConnectedThroughOthers() {
        assertThat(groups(Map.of("p-one", Map.of("A", 1L), "p-two", Map.of("A", 3L, "B", 1L), "p-three", Map.of("A", 1L, "B", 1L)))).containsExactly(List.of("p-one", "p-two", "p-three"));
        assertThat(groups(Map.of("p-one", Map.of("A", 1L), "p-three", Map.of("A", 1L, "B", 1L)))).hasSize(2);
        assertThat(groups(Map.of("p-one", Map.of()))).containsExactly(List.of("p-one"));
    }

    private static long often(String word) {
        return Together.inThreeYears(word);
    }

    private static List<List<String>> groups(Map<String, Map<String, Long>> asked) {
        return Together.together(asked).groups(List.of("p-one", "p-two", "p-three").stream().filter(asked::containsKey).toList()).stream().map(Group::processes).toList();
    }

    private static Division division(Map<String, String> files) {
        return read(SYSTEM, files).unwrap().division().unwrap();
    }

    private static Map<String, String> changed(Map<String, String> files, String name, String right, String wrong) throws IOException {
        var changed = new HashMap<>(files);
        var text = files.containsKey(name) ? files.get(name) : Files.readString(CORPUS.resolve(name));
        var old = right.replace('|', '\n');

        assertThat(text).contains(old);
        changed.put(name, text.replaceFirst(Pattern.quote(old), Matcher.quoteReplacement(wrong.replace('|', '\n'))));

        return changed;
    }

    private static Option<String> file(String name, Map<String, String> instead) {
        return Option.option(instead.get(name))
                     .orElse(() -> Option.some(CORPUS.resolve(name)).filter(Files::exists).map(path -> Result.lift(() -> Files.readString(path)).unwrap()));
    }

    private static Result<Spec> read(String name, Map<String, String> files) {
        return LANGUAGE.read(name, file(name, files).unwrap(), other -> file(other, files));
    }

    private static String messages(String name, Map<String, String> files) {
        return read(name, files).fold(Cause::message, _ -> "");
    }
}
