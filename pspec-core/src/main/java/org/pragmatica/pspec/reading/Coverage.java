package org.pragmatica.pspec.reading;

import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.stream.IntStream;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.reading.Region.Question;


/// Which rows of a table fit which values. The columns are split into regions one after another, and a branch ends as soon
/// as no row is left or one row takes everything, so not every combination is looked at.
record Coverage(List<String> columns, List<List<Region>> regions, List<List<Question>> rows) {
    static Coverage coverage(List<String> columns, List<List<Region>> regions, List<List<Question>> rows) {
        return new Coverage(columns, regions, rows);
    }

    /// Values that no row fits, in words.
    Option<String> gap() {
        return missed(Option.none(), rows);
    }

    /// Values that this row fits and none above it.
    Option<String> decided(int row) {
        return missed(Option.some(rows.get(row)),
                      rows.subList(0, row));
    }

    /// Values that both rows fit.
    Option<String> both(int one, int other) {
        var common = IntStream.range(0,
                                     columns.size())
                              .mapToObj(i -> Option.from(regions.get(i)
                                                                .stream()
                                                                .filter(region -> region.fits(rows.get(one).get(i)) && region.fits(rows.get(other)
                                                                                                                                       .get(i)))
                                                                .findFirst()))
                              .toList();

        return common.stream()
                     .allMatch(Option::isPresent)
               ? Option.some(words(common))
               : Option.none();
    }

    /// `within` keeps to what one row fits.
    private Option<String> missed(Option<List<Question>> within, List<List<Question>> taking) {
        return missed(within, taking, List.of(), new HashSet<>()).map(this::words);
    }

    private record Seen(int column, List<List<Question>> left) {
        static Seen seen(int column, List<List<Question>> left) {
            return new Seen(column, left);
        }
    }

    /// `seen` has what was looked at in vain.
    private Option<List<Option<Region>>> missed(Option<List<Question>> within,
                                                List<List<Question>> left,
                                                List<Option<Region>> chosen,
                                                Set<Seen> seen) {
        int column = chosen.size();

        if (column == columns.size()) {
            return left.isEmpty()
                   ? Option.some(chosen)
                   : Option.none();
        }

        if (left.stream().anyMatch(row -> takesAll(row, column)) || !seen.add(Seen.seen(column, left))) {
            return Option.none();
        }

        return Option.from(regions.get(column)
                                  .stream()
                                  .filter(region -> within.filter(row -> !region.fits(row.get(column)))
                                                          .isEmpty())
                                  .flatMap(region -> missed(within,
                                                            left.stream()
                                                                .filter(row -> region.fits(row.get(column)))
                                                                .toList(),
                                                            and(chosen,
                                                                region,
                                                                left.isEmpty() && within.isEmpty()),
                                                            seen).stream())
                                  .findFirst());
    }

    /// Once no row is left, the other columns do not matter and are not named.
    private static List<Option<Region>> and(List<Option<Region>> chosen, Region region, boolean isDecided) {
        return Stream.concat(chosen.stream(),
                             Stream.of(Option.some(region).filter(_ -> !isDecided)))
                     .toList();
    }

    private static boolean takesAll(List<Question> row, int from) {
        return row.stream()
                  .skip(from)
                  .allMatch(Question.Any.class::isInstance);
    }

    /// Columns that no row asks about are not named either.
    private String words(List<Option<Region>> chosen) {
        var words = IntStream.range(0,
                                    columns.size())
                             .filter(i -> regions.get(i)
                                                 .size() > 1)
                             .boxed()
                             .flatMap(i -> chosen.get(i)
                                                 .map(region -> region.of(columns.get(i)))
                                                 .stream())
                             .toList();

        return words.isEmpty()
               ? "always"
               : "when " + String.join(", and ", words);
    }
}
