package org.pragmatica.pspec.reading;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.time.DayOfWeek;
import java.time.Instant;
import java.time.LocalDate;
import java.time.LocalTime;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.IntStream;

import org.pragmatica.lang.Option;


/// What an expression works out to.
sealed interface Worth {
    String RATE = "%";
    String SECONDS = "seconds";
    String MONTHS = "months";
    String EXCHANGE = "to ";
    /// Units for which the language does not say what rounding means.
    Set<String> NEVER_ROUNDED = Set.of(RATE, SECONDS, MONTHS);

    /// `top / bottom`, so that nothing is lost before it is rounded; `bottom` is over zero. A rate of 5% is 0.05 with the
    /// unit `%`. A duration is in seconds or in months, and an exchange rate has the unit `to EUR`.
    record Quantity(BigDecimal top, BigDecimal bottom, String unit) implements Worth {
        static Quantity quantity(BigDecimal top, BigDecimal bottom, String unit) {
            return bottom.signum() < 0
                   ? new Quantity(top.negate(), bottom.negate(), unit)
                   : new Quantity(top, bottom, unit);
        }

        static Quantity of(BigDecimal value, String unit) {
            return quantity(value, BigDecimal.ONE, unit);
        }

        boolean isPlain() {
            return unit.isEmpty() || unit.equals(RATE);
        }

        boolean isDuration() {
            return unit.equals(SECONDS) || unit.equals(MONTHS);
        }

        boolean isExchange() {
            return unit.startsWith(EXCHANGE);
        }

        Quantity in(String other) {
            return quantity(top, bottom, other);
        }

        Quantity negated() {
            return quantity(top.negate(), bottom, unit);
        }

        Option<Quantity> plus(Quantity other) {
            return sumUnit(other).map(sum -> quantity(top.multiply(other.bottom).add(other.top.multiply(bottom)),
                                                      bottom.multiply(other.bottom),
                                                      sum));
        }

        private Option<String> sumUnit(Quantity other) {
            return unit.equals(other.unit)
                   ? Option.some(unit)
                   : Option.some("").filter(_ -> isPlain() && other.isPlain());
        }

        Option<Quantity> times(Quantity other) {
            return productUnit(other).orElse(() -> other.productUnit(this))
                              .map(product -> quantity(top.multiply(other.top),
                                                       bottom.multiply(other.bottom),
                                                       product));
        }

        /// The unit when the plain number, or else the amount, stands on the left.
        private Option<String> productUnit(Quantity other) {
            if (isPlain() && other.isPlain()) {
                return Option.some(unit.equals(other.unit)
                                   ? unit
                                   : "");
            }

            if (other.isExchange() && !unit.equals(RATE) && !isExchange() && !isDuration()) {
                return Option.some(other.unit.substring(EXCHANGE.length()));
            }

            return Option.some(other.unit).filter(_ -> isPlain());
        }

        Option<Quantity> over(Quantity other) {
            return quotientUnit(other).filter(_ -> other.top.signum() != 0)
                               .map(quotient -> quantity(top.multiply(other.bottom),
                                                         bottom.multiply(other.top),
                                                         quotient));
        }

        private Option<String> quotientUnit(Quantity other) {
            if (other.isPlain()) {
                return Option.some(isPlain()
                                   ? ""
                                   : unit);
            }

            return Option.some("").filter(_ -> unit.equals(other.unit) || other.unit.equals(EXCHANGE + unit));
        }

        Option<Integer> compared(Quantity other) {
            return sumUnit(other).orElse(() -> Option.some("").filter(_ -> isNumber() && other.isNumber()))
                          .map(_ -> top.multiply(other.bottom)
                                       .compareTo(other.top.multiply(bottom)));
        }

        private boolean isNumber() {
            return isPlain() || isExchange();
        }

        /// Up, and half up, round away from zero.
        Quantity rounded(RoundingMode mode, BigDecimal step) {
            return of(top.divide(bottom.multiply(step), 0, mode).multiply(step),
                      unit);
        }

        /// A whole number, when it is one.
        Option<Long> whole() {
            var parts = top.divideAndRemainder(bottom);

            return Option.some(parts[0])
                         .filter(whole -> parts[1].signum() == 0 && whole.abs()
                                                                         .compareTo(BigDecimal.valueOf(Integer.MAX_VALUE)) <= 0)
                         .map(BigDecimal::longValue);
        }

        @Override
        public String shown() {
            var shown = unit.equals(RATE)
                        ? of(BigDecimal.valueOf(100), "").times(in("")).or(this).digits() + RATE
                        : digits();

            return isNumber() || unit.equals(RATE)
                   ? shown
                   : shown + " " + unit;
        }

        private String digits() {
            var cut = top.divide(bottom, 10, RoundingMode.DOWN);
            var bare = cut.stripTrailingZeros();
            boolean isCut = cut.multiply(bottom).compareTo(top) != 0;

            return bare.setScale(Math.max(bare.scale(),
                                          isNumber()
                                          ? 0
                                          : 2),
                                 RoundingMode.UNNECESSARY)
                       .toPlainString() + (isCut
                                           ? "..."
                                           : "");
        }
    }

    record Day(LocalDate date) implements Worth {
        static Day day(LocalDate date) {
            return new Day(date);
        }

        @Override
        public String shown() {
            return date.toString();
        }
    }

    record Moment(Instant instant) implements Worth {
        static Moment moment(Instant instant) {
            return new Moment(instant);
        }

        @Override
        public String shown() {
            return instant.toString();
        }
    }

    record Clock(LocalTime time) implements Worth {
        static Clock clock(LocalTime time) {
            return new Clock(time);
        }

        @Override
        public String shown() {
            return time.toString();
        }
    }

    record Weekday(DayOfWeek day) implements Worth {
        static Weekday weekday(DayOfWeek day) {
            return new Weekday(day);
        }

        @Override
        public String shown() {
            return day.name()
                      .toLowerCase();
        }
    }

    record Quoted(String text) implements Worth {
        static Quoted quoted(String text) {
            return new Quoted(text);
        }

        @Override
        public String shown() {
            return "\"" + text + "\"";
        }
    }

    /// A case of a choice, or `yes` or `no`.
    record Case(String name) implements Worth {
        static final Case YES = new Case("yes");
        static final Case NO = new Case("no");

        static Case aCase(String name) {
            return new Case(name);
        }

        static Case yes(boolean is) {
            return is
                   ? YES
                   : NO;
        }

        @Override
        public String shown() {
            return name;
        }
    }

    /// Items with the values of their fields.
    record Listed(List<Map<String, Worth>> items, List<String> fields) implements Worth {
        static Listed listed(List<Map<String, Worth>> items, List<String> fields) {
            return new Listed(items, fields);
        }

        @Override
        public String shown() {
            return items.isEmpty()
                   ? "empty"
                   : String.join(", ",
                                 items.stream().map(this::item).toList());
        }

        private String item(Map<String, Worth> item) {
            return "(" + String.join(", ",
                                     fields.stream().map(field -> item.get(field)
                                                                      .shown()).toList()) + ")";
        }
    }

    String shown();

    /// Nothing, when they have no order between them.
    default Option<Integer> compared(Worth other) {
        return switch (this) {
            case Quantity mine when other instanceof Quantity its -> mine.compared(its);
            case Day(LocalDate mine) when other instanceof Day(LocalDate its) -> Option.some(mine.compareTo(its));
            case Moment(Instant mine) when other instanceof Moment(Instant its) -> Option.some(mine.compareTo(its));
            case Clock(LocalTime mine) when other instanceof Clock(LocalTime its) -> Option.some(mine.compareTo(its));
            case Weekday(DayOfWeek mine) when other instanceof Weekday(DayOfWeek its) -> Option.some(mine.compareTo(its));
            default -> Option.none();
        };
    }

    /// Nothing, when the two cannot be compared.
    default Option<Boolean> isSame(Worth other) {
        return switch (this) {
            case Quoted mine when other instanceof Quoted -> Option.some(mine.equals(other));
            case Case mine when other instanceof Case -> Option.some(mine.equals(other));
            case Listed mine when other instanceof Listed its -> isSame(mine, its);
            default -> compared(other).map(order -> order == 0);
        };
    }

    private static Option<Boolean> isSame(Listed one, Listed other) {
        if (one.items().size() != other.items().size()) {
            return Option.some(false);
        }

        var same = IntStream.range(0,
                                   one.items().size())
                            .boxed()
                            .flatMap(i -> one.fields()
                                             .stream()
                                             .map(field -> one.items()
                                                              .get(i)
                                                              .get(field)
                                                              .isSame(other.items().get(i).get(field))))
                            .toList();

        if (same.contains(Option.some(false))) {
            return Option.some(false);
        }

        return Option.some(true).filter(_ -> same.stream()
                                                 .allMatch(Option::isPresent));
    }
}
