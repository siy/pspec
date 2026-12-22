package org.pragmatica.pspec.model;

import java.util.List;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.refusal.Refusal;


/// A specification that was not refused. A draft may have open `questions`; a final one has none. `process` is absent
/// when there are no steps, or when an open question hides their order.
public record Spec(String title, boolean draft, List<Refusal> questions, Option<Process> process) {
    public static Spec spec(String title, boolean draft, List<Refusal> questions, Option<Process> process) {
        return new Spec(title, draft, questions, process);
    }
}
