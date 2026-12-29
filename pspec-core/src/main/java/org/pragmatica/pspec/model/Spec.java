package org.pragmatica.pspec.model;

import java.util.List;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.process.Process;
import org.pragmatica.pspec.refusal.Refusal;


/// A specification that was not refused. A draft may have open `questions`; a final one has none. `process` is absent
/// when there are no steps, or when an open question hides their order. `division` is there
/// for a system all of whose files can be read. `content` is everything the text says, with what it uses of a guarantees file.
public record Spec(String title,
                   boolean draft,
                   List<Refusal> questions,
                   Option<Process> process,
                   Option<Division> division,
                   Fields content) {
    public static Spec spec(String title,
                            boolean draft,
                            List<Refusal> questions,
                            Option<Process> process,
                            Option<Division> division,
                            Fields content) {
        return new Spec(title, draft, questions, process, division, content);
    }
}
