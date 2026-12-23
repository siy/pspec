package org.pragmatica.pspec.reading;

import java.util.Comparator;
import java.util.List;
import java.util.Locale;

import org.pragmatica.lang.Option;


/// Finds the word somebody probably meant.
final class Likeness {
    private Likeness() {}

    /// The closest known word, if it is close: one letter in three may be wrong, and capitals do not count.
    static Option<String> closest(String word, List<String> known) {
        return Option.from(known.stream()
                                .filter(name -> distance(word, name) * 3 <= Math.max(word.length(),
                                                                                     name.length()))
                                .min(Comparator.comparingInt(name -> distance(word, name))));
    }

    /// How many letters must be added, dropped or changed.
    private static int distance(String left, String right) {
        var from = left.toLowerCase(Locale.ROOT);
        var to = right.toLowerCase(Locale.ROOT);
        var row = new int[to.length() + 1];

        for (int j = 0; j <= to.length(); j++) {
            row[j] = j;
        }

        for (int i = 1; i <= from.length(); i++) {
            int diagonal = row[0];

            row[0] = i;
            for (int j = 1; j <= to.length(); j++) {
                int changed = diagonal + (from.charAt(i - 1) == to.charAt(j - 1)
                                          ? 0
                                          : 1);

                diagonal = row[j];
                row[j] = Math.min(changed, 1 + Math.min(row[j], row[j - 1]));
            }
        }

        return row[to.length()];
    }
}
