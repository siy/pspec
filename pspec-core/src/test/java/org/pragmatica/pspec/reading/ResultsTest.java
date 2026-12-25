package org.pragmatica.pspec.reading;

import org.junit.jupiter.api.Test;
import org.pragmatica.pspec.reading.Results.Ask;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import static org.assertj.core.api.Assertions.assertThat;

/// What `Results` finds is what trying every result by hand finds.
class ResultsTest {
    /// `X.b.c` is inside `X.b`, so it is missing when that is.
    private static final Map<String, List<String>> ANSWERS = Map.of("X.a", List.of("one", "two", "three"),
                                                                    "X.b", List.of("present", "missing"),
                                                                    "X.b.c", List.of("yes", "no", "missing"),
                                                                    "X.d", List.of("red", "blue", "missing"));
    private static final List<String> PATHS = List.of("X.a", "X.b", "X.b.c", "X.d");

    @Test
    void unclear_findsWhatTryingEveryResultFinds() {
        var random = new Random(20261225);
        int clear = 0;

        for (int i = 0; i < 20_000; i++) {
            var conditions = conditions(random);
            var expected = all().stream().allMatch(result -> conditions.stream().filter(asks -> holds(asks, result)).count() == 1);

            assertThat(Results.results(conditions, ANSWERS::get).unclear().isEmpty()).as("%s", conditions).isEqualTo(expected);
            clear += expected ? 1 : 0;
        }
        assertThat(clear).isBetween(500, 19_000);
    }

    private static boolean holds(List<Ask> asks, Map<String, String> result) {
        return asks.stream().allMatch(ask -> ask.holds(result.get(ask.path())));
    }

    private static List<Map<String, String>> all() {
        return ANSWERS.get("X.a").stream()
                      .flatMap(a -> Stream.of(Map.of("X.b", "missing", "X.b.c", "missing"), Map.of("X.b", "present", "X.b.c", "yes"), Map.of("X.b", "present", "X.b.c", "no"))
                                          .flatMap(b -> ANSWERS.get("X.d").stream().map(d -> Map.of("X.a", a, "X.b", b.get("X.b"), "X.b.c", b.get("X.b.c"), "X.d", d))))
                      .toList();
    }

    /// Splits all results again and again, so that many cases are clear, and then may spoil one condition.
    private static List<List<Ask>> conditions(Random random) {
        var conditions = new ArrayList<List<Ask>>(List.of(List.of()));

        IntStream.range(0, random.nextInt(4)).forEach(_ -> split(conditions, random));
        if (random.nextInt(3) == 0) {
            conditions.remove(random.nextInt(conditions.size()));
        }
        return conditions.isEmpty() ? List.of(List.of()) : conditions;
    }

    private static void split(List<List<Ask>> conditions, Random random) {
        var whole = conditions.remove(random.nextInt(conditions.size()));
        var path = PATHS.get(random.nextInt(PATHS.size()));

        ANSWERS.get(path).forEach(answer -> conditions.add(Stream.concat(whole.stream(), Stream.of(new Ask(path, false, List.of(answer)))).toList()));
    }
}
