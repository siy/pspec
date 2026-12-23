package org.pragmatica.pspec.proving;

import java.util.List;


/// What was found out about one invariant. `about` has the case in which it breaks, or what stood in the way.
public record Finding(String invariant, Verdict verdict, List<String> about) {
    public enum Verdict {
        /// The rules can give nothing else.
        PROVED("proved", true),
        /// The same, for lists of up to so many items.
        PROVED_FOR_FEW("proved for lists of up to " + Proofs.BOUND + " items", true),
        /// It refuses something, and so it always holds after it.
        REFUSES("refuses what breaks it", true),
        /// What it is about comes from calls; tests of those calls have to check it.
        RESTS_ON_CALLS("rests on what is called", true),
        BROKEN("can break", false),
        /// A case was found, but something that has no translation may rule it out.
        MAY_BREAK("may break", true),
        /// Nothing can break it, so what it says it refuses never comes.
        NEVER_REFUSES("never refuses anything", false),
        /// No case is ever as its `when` says.
        NEVER_ASKED("its condition never holds", false),
        /// Nothing at all can be as the invariants say, so anything could be proved from them.
        CONTRADICTION("cannot hold together with the others", false),
        UNKNOWN("not known", true);
        private final String text;
        private final boolean fine;
        Verdict(String text, boolean fine) {
            this.text = text;
            this.fine = fine;
        }
        public String text() {
            return text;
        }
        public boolean isFine() {
            return fine;
        }
    }

    public static Finding finding(String invariant, Verdict verdict, List<String> about) {
        return new Finding(invariant, verdict, List.copyOf(about));
    }

    public String message() {
        return invariant + ": " + verdict.text() + (about.isEmpty()
                                                    ? ""
                                                    : "\n    " + String.join("\n    ", about));
    }
}
