package org.pragmatica.pspec.proving;

import java.math.BigDecimal;
import java.math.BigInteger;
import java.math.RoundingMode;
import java.time.Instant;
import java.time.LocalDate;
import java.time.LocalTime;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.regex.Pattern;
import java.util.stream.IntStream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;


/// Reads the case that a solver found, and writes it the way a specification would.
record Example(Encoding encoding) {
    /// `((|A| 5) (|B| (- (/ 1.0 3.0))))`: a name, then a value without names.
    private static final Pattern VALUE = Pattern.compile("\\((\\|[^|]*\\|)\\s+((?:[^()|]|\\((?:[^()|]|\\([^()|]*\\))*\\))+)\\)");

    private static final Pattern FIELD = Pattern.compile("(\\w+)\\.([\\w.]+)((?: of item \\d+)?)");
    private static final Pattern NUMBER = Pattern.compile("\\d+(?:\\.\\d+)?");

    static Example example(Encoding encoding) {
        return new Example(encoding);
    }

    /// The fields of one record stand on one line.
    List<String> lines(String answer) {
        var records = new LinkedHashMap<String, List<String>>();

        VALUE.matcher(answer)
             .results()
             .forEach(found -> {
                          var name = found.group(1)
                                          .replace("|", "");
                          var parts = FIELD.matcher(name);
                          var value = " is " + value(encoding.facts().get(found.group(1)),
                                                     found.group(2).strip());

                          if (parts.matches()) {
                              records.computeIfAbsent(parts.group(1) + parts.group(3) + ": ",
                                                      _ -> new ArrayList<>())
                                     .add(parts.group(2) + value);
                          } else {
                              records.put(name,
                                          List.of(value));
                          }
                      });

        return records.entrySet()
                      .stream()
                      .map(record -> record.getKey() + String.join(", ",
                                                                   record.getValue()))
                      .toList();
    }

    private String value(Encoding.Shown fact, String text) {
        if (text.equals("true")) {
            return "yes";
        }

        if (text.equals("false")) {
            return "no";
        }

        var type = fact.type();
        var fraction = fraction(text);
        var whole = fraction.top().divide(fraction.bottom());

        return switch (type.text("type")
                           .or("a choice")) {
            case "a choice", "text", "zone", "currency" -> encoding.word(whole.intValue());
            case "date" -> LocalDate.ofEpochDay(whole.longValue()).toString();
            case "date and time" -> Instant.ofEpochSecond(whole.longValue()).toString();
            case "time of day" -> LocalTime.ofSecondOfDay(whole.longValue()).toString();
            case "duration" -> whole + " seconds";
            case "rate" -> fraction.times(BigDecimal.valueOf(100)).text(0) + "%";
            case "amount" -> fraction.times(encoding.smallest(fact.path(), type).or(BigDecimal.ONE)).text(2) + currency(type);
            default -> fraction.text(0);
        };
    }

    private static String currency(Fields type) {
        return Known.part(type, "currency")
                    .flatMap(currency -> currency.text("named")
                                                 .orElse(() -> currency.text("text"))
                                                 .orElse(() -> currency.text("fact")))
                    .map(name -> " " + name)
                    .or("");
    }

    private record Fraction(BigInteger top, BigInteger bottom) {
        static Fraction fraction(BigInteger top, BigInteger bottom) {
            return new Fraction(top, bottom);
        }

        Fraction times(BigDecimal value) {
            var plain = value.scale() < 0
                        ? value.setScale(0)
                        : value;

            return fraction(top.multiply(plain.unscaledValue()),
                            bottom.multiply(BigInteger.TEN.pow(plain.scale())));
        }

        String text(int places) {
            var value = new BigDecimal(top).divide(new BigDecimal(bottom),
                                                   10,
                                                   RoundingMode.HALF_EVEN)
                                           .stripTrailingZeros();

            return value.setScale(Math.max(places,
                                           value.scale()),
                                  RoundingMode.UNNECESSARY)
                        .toPlainString();
        }
    }

    /// A minus before everything, and one number over another.
    private static Fraction fraction(String text) {
        var parts = new ArrayList<>(NUMBER.matcher(text).results().map(part -> new BigDecimal(part.group())).toList());
        int scale = parts.stream().mapToInt(BigDecimal::scale).max().orElse(0);
        var whole = IntStream.range(0,
                                    parts.size())
                             .mapToObj(i -> parts.get(i)
                                                 .movePointRight(scale)
                                                 .toBigInteger())
                             .toList();
        var top = Option.from(whole.stream().findFirst()).or(BigInteger.ZERO);

        return Fraction.fraction(text.contains("-")
                                 ? top.negate()
                                 : top,
                                 whole.size() > 1
                                 ? whole.getLast()
                                 : BigInteger.TEN.pow(scale));
    }
}
