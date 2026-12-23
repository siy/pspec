package org.pragmatica.pspec.content;

import java.util.List;
import java.util.stream.Stream;


/// Where two specifications say something else. `onlyFirst` and `onlySecond` hold what one says and the other does not.
public record Difference(List<String> place, List<String> onlyFirst, List<String> onlySecond) {
    public static Difference difference(List<String> place, List<String> onlyFirst, List<String> onlySecond) {
        return new Difference(place, onlyFirst, onlySecond);
    }

    public String message() {
        return String.join("\n",
                           Stream.of(Stream.of(String.join(" / ", place)),
                                     onlyFirst.stream().map(text -> "  - " + text),
                                     onlySecond.stream().map(text -> "  + " + text))
                                 .flatMap(lines -> lines)
                                 .toList());
    }
}
