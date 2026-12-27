package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import org.pragmatica.lang.Option;


/// What `if it fails: try <step>, only for <Failure>, <Failure>` says. Without `only for`, it is for every failure.
record Fallback(String step, List<String> onlyFor) {
    private static final Pattern TRY = Pattern.compile("try\\s+([^,\\s]+)(?:\\s*,\\s*only\\s+for\\s+(.+))?");

    static Option<Fallback> fallback(String text) {
        return Option.some(TRY.matcher(text))
                     .filter(Matcher::matches)
                     .map(found -> new Fallback(found.group(1),
                                                Option.option(found.group(2)).map(Node.Pair::list).or(List.of())));
    }
}
