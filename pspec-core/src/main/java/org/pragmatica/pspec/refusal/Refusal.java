package org.pragmatica.pspec.refusal;

import org.pragmatica.lang.Cause;


/// One fault at one place of one file.
public record Refusal(Fault fault, String file, int line, String message) implements Cause {
    public static Refusal refusal(Fault fault, String file, int line, String text) {
        return new Refusal(fault, file, line, file + ":" + line + ": " + fault.code() + " " + text);
    }
}
