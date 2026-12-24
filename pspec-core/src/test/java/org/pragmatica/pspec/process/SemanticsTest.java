package org.pragmatica.pspec.process;

import org.junit.jupiter.api.condition.EnabledIfEnvironmentVariable;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;
import org.pragmatica.lang.Cause;
import org.pragmatica.lang.Option;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.model.Step;
import org.pragmatica.pspec.reading.Language;
import org.pragmatica.pspec.refusal.Refusal;
import org.pragmatica.pspec.refusal.Refused;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Arrays;
import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// Answers for the specifications that `semantics/Compare.lean` writes, and lets it compare the answers with the meaning
/// that the proofs are about. PSPEC_SEMANTICS says where that program is: `semantics/.lake/build/bin/compare`.
@EnabledIfEnvironmentVariable(named = "PSPEC_SEMANTICS", matches = ".+")
class SemanticsTest {
    private static final Language LANGUAGE = Language.language().unwrap();
    private static final String COUNT = Option.option(System.getenv("PSPEC_SEMANTICS_COUNT")).or("400");
    private static final String FIRST = Option.option(System.getenv("PSPEC_SEMANTICS_FIRST")).or("0");

    @ParameterizedTest
    @ValueSource(strings = {"likely", "wild", "transactions"})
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

        return "=== " + parts[0] + "\n" + LANGUAGE.read("case.md", parts[1], _ -> Option.none()).fold(SemanticsTest::refused, SemanticsTest::accepted);
    }

    private static String refused(Cause cause) {
        var codes = switch (cause) {
            case Refused refused -> refused.refusals().stream().map(refusal -> refusal.fault().code()).distinct().collect(Collectors.joining(" "));
            default -> cause.message();
        };

        return "refused|" + codes;
    }

    private static String accepted(Spec spec) {
        var process = spec.process().unwrap();
        var scope = Scope.scope(process);

        return Stream.concat(Stream.of("order|" + String.join(",", process.order().steps().stream().map(Step::name).toList())),
                             process.order().steps().stream().filter(Step::canFailBeforeItStarts).map(step -> "fails|" + step.name() + "|" + said(scope.undo(step))))
                     .collect(Collectors.joining("\n"));
    }

    private static String said(Undo undo) {
        return switch (undo) {
            case Undo.Fixed.NOTHING_TO_UNDO -> "nothing";
            case Undo.Fixed.RECORDED_FOR_A_PERSON -> "recorded";
            case Undo.Reversed(List<Undo.Part> parts, List<String> unlessDone) -> Stream.concat(Stream.of("undo|" + String.join(",", unlessDone)), parts.stream().map(SemanticsTest::part)).collect(Collectors.joining("\n"));
        };
    }

    private static String part(Undo.Part part) {
        return switch (part) {
            case Undo.ForEach each -> throw new AssertionError("no list here: " + each);
            case Undo.Reversal reversal -> String.join("|", "part", reversal.name(), String.valueOf(reversal.certain()), ways(reversal.unlessDone()), ways(reversal.unlessNotUndone()));
        };
    }

    private static String ways(List<List<String>> ways) {
        return ways.stream().map(way -> String.join(",", way)).collect(Collectors.joining(";"));
    }
}
