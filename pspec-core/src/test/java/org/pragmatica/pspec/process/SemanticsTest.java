package org.pragmatica.pspec.process;

import org.junit.jupiter.api.condition.EnabledIfEnvironmentVariable;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Action;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.reading.Language;
import org.pragmatica.pspec.refusal.Refused;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Arrays;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.MatchResult;
import java.util.regex.Pattern;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// Answers for the specifications that `semantics/Compare.lean` writes, and lets it compare the answers with the meaning
/// that the proofs are about. PSPEC_SEMANTICS says where that program is: `semantics/.lake/build/bin/compare`.
@EnabledIfEnvironmentVariable(named = "PSPEC_SEMANTICS", matches = ".+")
class SemanticsTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final Pattern CODE = Pattern.compile("PS\\d{3}");
    /// A draft that is run (PS115), what cannot be undone and comes too early (PS137), and that nobody is told what is left (PS138).
    private static final Set<String> ASKED = Set.of("PS115", "PS137", "PS138");
    private static final String COUNT = Option.option(System.getenv("PSPEC_SEMANTICS_COUNT")).or("400");
    private static final String FIRST = Option.option(System.getenv("PSPEC_SEMANTICS_FIRST")).or("0");

    @ParameterizedTest
    @ValueSource(strings = {"likely", "wild", "transactions", "nested", "each", "runs"})
    void read_saysTheSame_asTheMeaningThatIsProved(String kind) throws IOException, InterruptedException {
        var directory = Files.createTempDirectory("semantics");
        var specifications = directory.resolve("specifications");
        var answers = directory.resolve("answers");
        var verdict = directory.resolve("verdict");

        assertThat(compare("write", kind, Path.of("/dev/null"), specifications)).isZero();
        Files.writeString(answers, Arrays.stream(Files.readString(specifications).split("(?m)^=== ")).skip(1).parallel()
                                         .map(SemanticsTest::answer).collect(Collectors.joining("\n")));

        int result = compare("check", kind, answers, verdict);

        System.out.println(Files.readString(verdict));
        assertThat(result).as(Files.readString(verdict)).isZero();
    }

    private static int compare(String act, String kind, Path in, Path out) throws IOException, InterruptedException {
        return new ProcessBuilder(System.getenv("PSPEC_SEMANTICS"), act, kind, COUNT, FIRST).redirectInput(in.toFile())
                                                                                            .redirectOutput(out.toFile())
                                                                                            .redirectError(ProcessBuilder.Redirect.INHERIT)
                                                                                            .start()
                                                                                            .waitFor();
    }

    /// The number of the case stands in the first line, and the specification after it.
    private static String answer(String numbered) {
        var parts = numbered.split("\n", 2);
        var files = Arrays.stream(("case\n" + parts[1]).split("(?m)^--- ")).map(file -> file.split("\n", 2)).collect(Collectors.toMap(file -> file[0] + ".ps.md", file -> file[1]));

        var draft = files.entrySet().stream().collect(Collectors.toMap(Map.Entry::getKey, file -> file.getValue().replaceFirst("(?m)^state: final$", "state: draft")));
        var codes = draft.keySet().stream().sorted().flatMap(name -> codes(read(name, draft))).distinct().toList();

        return "=== " + parts[0] + "\n" + (codes.isEmpty() ? accepted(read("case.ps.md", draft).unwrap()) : refused(codes));
    }

    private static Result<Spec> read(String file, Map<String, String> files) {
        return LANGUAGE.read(file, files.get(file), name -> Option.option(files.get(name)));
    }

    /// Everything that is wrong, but not what is only asked of an author: the comparison is about what a process means.
    private static Stream<String> codes(Result<Spec> read) {
        return CODE.matcher(read.fold(Cause::message, spec -> Refused.refused(spec.questions()).message())).results().map(MatchResult::group).filter(code -> !ASKED.contains(code));
    }

    /// One of another file is quoted in the refusal of the step that runs it (PS208).
    private static String refused(List<String> codes) {
        return "refused|" + codes.stream().filter(code -> codes.size() == 1 || !code.equals("PS208")).collect(Collectors.joining(" "));
    }

    private static String accepted(Spec spec) {
        var process = spec.process().unwrap();
        var scope = Scope.scope(process);

        return Stream.concat(Stream.of(order("order", process)),
                             process.order().steps().stream().flatMap(step -> told("", step, scope)))
                     .collect(Collectors.joining("\n"));
    }

    private static String order(String what, Process process) {
        return what + "|" + process.order().steps().stream().flatMap(SemanticsTest::withItems).map(Step::name).collect(Collectors.joining(","));
    }

    private static Stream<Step> withItems(Step step) {
        return step.action() instanceof Action.ForEach each ? each.steps().steps().stream() : Stream.of(step);
    }

    /// What is said of a step that can fail, or of those of the `For each` or the specification that it runs.
    private static Stream<String> told(String runner, Step step, Scope scope) {
        if (step.action() instanceof Action.ForEach each) {
            return each.steps().steps().stream().flatMap(inner -> told(runner, inner, scope.inside(step, each)));
        }

        return step.opened().fold(() -> Stream.of(step).filter(Step::canFailBeforeItStarts).map(one -> fails(runner + one.name(), one, scope)),
                                  inner -> Stream.concat(Stream.of(order("inner", inner)),
                                                         inner.order().steps().stream().flatMap(one -> told(runner + step.name() + "/", one, scope.inside(step, inner)))));
    }

    private static String fails(String name, Step step, Scope scope) {
        return "fails|" + name + "|" + said(scope.undo(step));
    }

    private static String said(Undo undo) {
        return switch (undo) {
            case Undo.Fixed.NOTHING_TO_UNDO -> "nothing";
            case Undo.Fixed.RECORDED_FOR_A_PERSON -> "recorded";
            case Undo.Reversed(List<Undo.Part> parts, List<String> unlessDone) -> Stream.concat(Stream.of("undo|" + String.join(",", unlessDone)), parts.stream().flatMap(SemanticsTest::part)).collect(Collectors.joining("\n"));
        };
    }

    private static Stream<String> part(Undo.Part part) {
        return switch (part) {
            case Undo.ForEach(_, List<Undo.Part> parts) -> parts.stream().flatMap(SemanticsTest::part);
            case Undo.Reversal reversal -> Stream.of(String.join("|", "part", reversal.name(), String.valueOf(reversal.certain()), ways(reversal.unlessDone()), ways(reversal.unlessNotUndone())));
        };
    }

    private static String ways(List<List<String>> ways) {
        return ways.stream().map(way -> String.join(",", way)).collect(Collectors.joining(";"));
    }
}
