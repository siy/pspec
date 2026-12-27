package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;

import java.util.Map;
import java.util.stream.Collectors;

import static org.assertj.core.api.Assertions.assertThat;

/// A field that a record marks `optional`: whoever uses it asks for it first, and everybody who knows the record marks it so.
class OptionalFieldTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String HEAD = "---\nps: 1.0-pre.1\nkind: use case\nstate: final\norigin: authored\n---\n# Probe\n\n";
    private static final String PROBE = HEAD + """
        ## Input
        - id: text, required else IdMissing becomes Id
        ## On invalid input
        - fails with: InvalidInput
        - problems reported: all of them
        ## Output
        - fact: Done
        - name: Person.name
        ## Failures
        - InvalidInput: carries problems
        ## Steps
        ### find
        - does: Desk.find
        ### use
        - does: Desk.use
        ## Facts
        - Id: value text
        - Person: record of name text, optional nick text, optional age whole number, home Home, optional kind Kind
        - Home: record of street text, optional floor whole number
        - Kind: choice of new, old
        - Pet: record of name text, optional age whole number
        - Pets: list of Pet
        - Total: value whole number
        - Seen: reference, what it is
        ## Rules
        ### Sum
        - kind: formulas
        - gives: Total
        - Total: `Person.age + 1`, exact
        ## Contract
        ### Adapter Desk
        #### find
        - takes: Id
        - gives: Person
        - can fail with: none
        - effect: none
        #### pets
        - takes: Id
        - gives: Pets
        - can fail with: none
        - effect: none
        #### use
        - takes: Person.nick
        - gives: Seen
        - can fail with: none
        - effect: none
        ## Invariants
        ### Small
        - must hold: Person is present
        """;

    /// `right` becomes `wrong`; `|` stands for a line break.
    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        ' ' ~ ' ' ~ step use uses Person.nick, which its record may leave out
        - does: Desk.use ~ - runs when: Person.nick is present|- does: Desk.use ~ ''
        - does: Desk.use ~ - runs when: Person.nick is not missing|- does: Desk.use ~ ''
        - does: Desk.use ~ - runs when: Person.nick is missing|- does: Desk.use ~ step use uses Person.nick, which its record may leave out
        - does: Desk.use ~ - runs when: Person.age is present|- does: Desk.use ~ step use uses Person.nick, which its record may leave out
        - does: Desk.use ~ - runs when: Person is present|- does: Desk.use ~ step use uses Person.nick, which its record may leave out
        - does: Desk.use ~ - runs when: Person.nick is present and Person.kind is new|- does: Desk.use ~ step use asks about Person.kind, which may be missing; say `runs when: Person.kind is present and ...`
        - does: Desk.use ~ - runs when: Person.nick is present and `Person.age > 3`|- does: Desk.use ~ step use asks about Person.age, which may be missing
        - does: Desk.use ~ - runs when: Person.nick is present and Person.age is present and `Person.age > 3`|- does: Desk.use ~ ''
        - takes: Person.nick ~ - takes: Person.nick|- can do without: Person.nick ~ ''
        - takes: Person.nick ~ - takes: Person.nick, Person.age|- can do without: Person.nick ~ step use uses Person.age, which its record may leave out
        - takes: Person.nick ~ - takes: Person.name|- can do without: Person.nick ~ PS126
        - takes: Person.nick ~ - takes: Person ~ ''
        - takes: Person.nick ~ - takes: Person.name ~ ''
        - takes: Person.nick ~ - takes: Person.home.street ~ ''
        - takes: Person.nick ~ - takes: Person.home.floor ~ step use uses Person.home.floor, which its record may leave out
        - does: Desk.use ~ - does: Sum ~ step use uses Person.age, which its record may leave out
        - does: Desk.use ~ - runs when: Person.age is present|- does: Sum ~ ''
        - effect: none|## Invariants ~ - effect: changes the desk|- inverse: cannot be undone|- at most once per: Id, Person.age|## Invariants ~ Desk.use happens at most once per Person.age, which may be missing when step use runs
        - must hold: Person is present ~ - must hold: Person.nick is present ~ ''
        - must hold: Person is present ~ - when: Person.kind is present|- must hold: Person.nick is present ~ step use uses Person.nick, which its record may leave out
        """)
    void read_asksFirst(String right, String wrong, String message) {
        var said = messages(changed(PROBE, right, wrong));

        if (message.isEmpty()) {
            assertThat(said).doesNotContain("PS133").doesNotContain("PS126").doesNotContain("PS118");
        } else {
            assertThat(said).containsOnlyOnce(message);
        }
    }

    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        Person.nick ~ the output uses Person.nick, and Person.nick may be missing; say `, optional` after it
        Person.nick, optional ~ ''
        Person.name, optional ~ is always there
        Person.home.floor ~ the output uses Person.home.floor, and Person.home.floor may be missing
        """)
    void read_theOutputSaysOptional(String shown, String message) {
        var text = changed(changed(PROBE, "name: Person.name\n## F", "name: " + shown + "\n## F"), "- does: Desk.use", "- runs when: Person.nick is present\n- does: Desk.use");
        var said = messages(text);

        if (message.isEmpty()) {
            assertThat(said).doesNotContain("PS133");
        } else {
            assertThat(said).containsOnlyOnce(message);
        }
    }

    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        sum of Pets.age ~ not every item has Pets.age
        max of Pets.age ~ not every item has Pets.age
        count of Pets ~ ''
        """)
    void read_noTotalOverAFieldThatSomeItemsLack(String expression, String message) {
        var text = changed(changed(PROBE, "`Person.age + 1`", "`" + expression + "`"), "### use\n- does: Desk.use", "### pets\n- does: Desk.pets\n### use\n- does: Sum");
        var said = messages(text);

        if (message.isEmpty()) {
            assertThat(said).doesNotContain("not every item");
        } else {
            assertThat(said).containsOnlyOnce(message);
        }
    }

    private static final String BUILT = HEAD + """
        ## Input
        - name: text, required else NameMissing becomes Person.name
        - nick: text, optional becomes Person.nick
        ## Facts
        - Person: record of name text, %s
        """;

    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        optional nick text ~ ''
        nick text ~ the input may leave out Person.nick, and its record says that it is always there; write `optional nick` there
        optional nick text, age whole number ~ the input puts Person together, and no field of it becomes Person.age
        optional nick text, optional age whole number ~ ''
        """)
    void read_theInputAndTheRecordAgree(String fields, String message) {
        var said = messages(BUILT.formatted(fields));

        if (message.isEmpty()) {
            assertThat(said).doesNotContain("PS133");
        } else {
            assertThat(said).containsOnlyOnce(message);
        }
    }

    @Test
    void read_aPartOfAPartIsAPart() {
        var text = BUILT.formatted("optional nick text, home Home\n- Home: record of street text").replace("## Facts", "- street: text, required else StreetMissing becomes Person.home.street\n## Facts");

        assertThat(messages(text)).doesNotContain("PS133");
    }

    private static final String INNER = HEAD.replace("Probe", "Inner") + """
        ## Input
        - fact: Id
        ## Output
        - fact: Sent
        - label: Label
        - note: Note, optional
        ## Steps
        ### print
        - does: Desk.print
        ### write
        - runs when: `Label != "x"`
        - does: Desk.write
        ## Facts
        - Id: value text
        - Label: value text
        - Note: value text
        ## Contract
        ### Adapter Desk
        #### print
        - takes: Id
        - gives: Label
        - can fail with: none
        - effect: none
        #### write
        - takes: Id
        - gives: Note
        - can fail with: none
        - effect: none
        """;
    private static final String OUTER = HEAD.replace("Probe", "Outer") + """
        ## Trigger
        - gives: Id
        ## Steps
        ### send
        - does: send-note
        ### tell
        - does: Desk.tell
        ## Facts
        - Id: value text
        - Sent: record of label text, optional note text
        ## Contract
        ### Adapter Desk
        #### tell
        - takes: Sent.note
        - can fail with: none
        - effect: none
        """;

    @ParameterizedTest
    @CsvSource(delimiter = '~', textBlock = """
        ' ' ~ ' ' ~ step tell uses Sent.note, which its record may leave out
        - does: Desk.tell ~ - runs when: Sent.note is present|- does: Desk.tell ~ ''
        optional note text ~ note text ~ Sent is not the same there: here it has `note text`, and there `optional note text`
        optional note text ~ optional note whole number ~ here it has `optional note whole number`, and there `optional note text`
        label text, optional ~ optional ~ there it has a field `label text`, and here it has none of that name
        label text, optional ~ label text, age date, optional ~ here it has a field `age date`, and there it has none of that name
        - Sent: record of label text, optional note text| ~ '' ~ step tell uses Sent.note, which its record may leave out
        """)
    void read_theCallerAndTheOutputAgree(String right, String wrong, String message) {
        var said = messages(changed(OUTER, right, wrong), Map.of("send-note.ps.md", INNER));

        if (message.isEmpty()) {
            assertThat(said).doesNotContain("PS133").doesNotContain("PS118");
        } else {
            assertThat(said).containsOnlyOnce(message);
        }
    }

    /// Whoever names a plain value, such as `Label: value text`, may be used as `Label` or as `text`.
    @Test
    void read_aNameForAPlainValueIsThatValue() {
        var text = OUTER.replace("label text, optional note text", "label Tag, optional note text\n- Tag: value text");

        assertThat(messages(text, Map.of("send-note.ps.md", INNER))).doesNotContain("PS118");
    }

    @Test
    void read_theOutputAndItsOwnDeclarationAgree() {
        assertThat(messages(INNER.replace("- Note: value text", "- Note: value text\n- Sent: record of label text, note text")))
            .containsOnlyOnce("Sent is not one thing: under `## Facts` it has `note text`, and in the output `optional note text`");
        assertThat(messages(INNER.replace("- Note: value text", "- Note: value text\n- Sent: record of label Label, optional note Note")))
            .doesNotContain("PS118");
    }

    private static String changed(String text, String right, String wrong) {
        var from = right.replace("|", "\n");

        assertThat(text).contains(from);
        return text.replace(from, wrong.replace("|", "\n"));
    }

    private static String messages(String text) {
        return messages(text, Map.of());
    }

    private static String messages(String text, Map<String, String> others) {
        var said = LANGUAGE.read("probe.ps.md", text, name -> Option.option(others.get(name)))
                           .fold(Cause::message, spec -> spec.questions().stream().map(Cause::message).collect(Collectors.joining("\n")));

        assertThat(said).doesNotContain("PS00").doesNotContain("PS2").doesNotContain("PS114");
        return said;
    }
}
