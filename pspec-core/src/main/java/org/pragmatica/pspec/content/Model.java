package org.pragmatica.pspec.content;

import java.util.List;
import java.util.stream.Stream;

import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Text;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.refusal.Refusal;


/// A checked specification as one document for other tools. `language/model.md` describes it.
public final class Model {
    public static final String VERSION = "0.1";

    private Model() {}

    public static Fields model(Spec spec) {
        return Fields.fields(Stream.of(List.of(Field.field("model",
                                                           Text.text(VERSION))),
                                       spec.content().fields(),
                                       Fields.NONE.withTexts("openQuestions",
                                                             spec.questions().stream().map(Refusal::message))
                                                  .with("derived",
                                                        spec.process()
                                                            .map(Derived::derived)
                                                            .orElse(() -> spec.division()
                                                                              .map(Derived::derived)))
                                                  .fields())
                                   .flatMap(List::stream)
                                   .toList());
    }
}
