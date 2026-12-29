package org.pragmatica.pspec.tree;

import java.util.List;
import java.util.Locale;
import java.util.stream.Collectors;

import org.pragmatica.pspec.model.Condition;


/// Names as a person reads them: `DepositHold` is "deposit hold".
final class Words {
    private Words() {}

    static String words(String name) {
        return name.replaceAll("(?<=[a-z0-9])(?=[A-Z])",
                               " ")
                   .replaceAll("(?<=\\w)\\.(?=\\w)",
                               " ")
                   .toLowerCase(Locale.ROOT);
    }

    /// `lend-book` is "lend book".
    static String process(String name) {
        return words(name.replace('-', ' '));
    }

    static String words(List<String> names, String between) {
        return names.stream()
                    .map(Words::words)
                    .collect(Collectors.joining(between));
    }

    static String words(Condition condition) {
        return condition.text()
                        .contains("`")
               ? condition.text()
                          .replace("`", "")
               : words(condition.text());
    }
}
