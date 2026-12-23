package org.pragmatica.pspec.proving;

import java.math.BigDecimal;
import java.util.List;


/// A piece of a formula for the solver.
record Term(String text, Sort sort) {
    /// Time, text and cases are whole numbers for the solver, and never mixed.
    enum Sort {
        NUMBER,
        DAYS,
        SECONDS,
        LENGTH,
        CLOCK,
        WEEKDAY,
        WORD,
        TRUTH
    }

    static final Term YES = truth("true");
    static final Term NO = truth("false");

    static Term term(String text, Sort sort) {
        return new Term(text, sort);
    }

    static Term truth(String text) {
        return term(text, Sort.TRUTH);
    }

    static Term number(BigDecimal value) {
        var plain = value.abs().toPlainString();
        var text = plain.contains(".")
                   ? plain
                   : plain + ".0";

        return term(value.signum() < 0
                    ? "(- " + text + ")"
                    : text,
                    Sort.NUMBER);
    }

    static Term whole(long value, Sort sort) {
        return term(value < 0
                    ? "(- " + Math.abs(value) + ")"
                    : String.valueOf(value),
                    sort);
    }

    static String apply(String operator, String... operands) {
        return "(" + operator + " " + String.join(" ", operands) + ")";
    }

    static String all(List<String> tests) {
        return tests.isEmpty()
               ? "true"
               : tests.size() == 1
                 ? tests.getFirst()
                 : apply("and", tests.toArray(String[]::new));
    }

    static String any(List<String> tests) {
        return tests.isEmpty()
               ? "false"
               : tests.size() == 1
                 ? tests.getFirst()
                 : apply("or", tests.toArray(String[]::new));
    }
}
