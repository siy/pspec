package org.pragmatica.pspec.writing;

import java.util.List;
import java.util.regex.Pattern;
import java.util.stream.Collectors;

import org.pragmatica.lang.Functions.Fn1;
import org.pragmatica.lang.Option;
import org.pragmatica.lang.Result;
import org.pragmatica.lang.utils.Causes;
import org.pragmatica.pspec.content.Comparison;
import org.pragmatica.pspec.content.Difference;
import org.pragmatica.pspec.content.JsonText;
import org.pragmatica.pspec.content.Model;
import org.pragmatica.pspec.content.Value;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.model.Spec;
import org.pragmatica.pspec.reading.Language;


/// A specification written from its model. `read` is what the text says when it is read again: a specification, or the
/// reasons why it is refused.
public record Written(String text, Result<Spec> read) {
    /// Read as a draft it can be compared even if it is refused.
    private static final Pattern FINAL = Pattern.compile("(?m)^state: final$");

    /// `file` names the text in messages, and `sibling` finds the files beside it. Fails when the model cannot be read, or
    /// when something it says is not in the text: a key that does not exist, or a value in the wrong place.
    public static Result<Written> written(Language language,
                                          String file,
                                          String json,
                                          Fn1<Option<String>, String> sibling) {
        return JsonText.read(json)
                       .flatMap(Written::model)
                       .flatMap(model -> written(model,
                                                 text -> language.read(file, text, sibling)));
    }

    private static Result<Fields> model(Value value) {
        return value instanceof Fields fields && fields.text("model")
                                                       .equals(Option.some(Model.VERSION))
               ? Result.success(fields)
               : Causes.cause("this is no model of version " + Model.VERSION + ": `model` says which one it is").result();
    }

    private static Result<Written> written(Fields model, Fn1<Result<Spec>, String> reader) {
        var text = Sections.sections(model).written();
        var read = reader.apply(text);
        var lost = reader.apply(FINAL.matcher(text).replaceFirst("state: draft"))
                         .map(spec -> lost(model, spec))
                         .or(List.of());

        return lost.isEmpty()
               ? Result.success(new Written(text, read))
               : Causes.cause("this cannot be written, or is written elsewhere in a model:\n" + lost.stream()
                                                                                                    .map(Difference::message)
                                                                                                    .collect(Collectors.joining("\n"))).result();
    }

    /// What the reader adds is a default that the model left out.
    private static List<Difference> lost(Fields model, Spec spec) {
        return Comparison.comparison(stated(model),
                                     stated(Model.model(spec)))
                         .stream()
                         .filter(difference -> !difference.onlyFirst()
                                                          .isEmpty())
                         .toList();
    }

    private static Fields stated(Fields model) {
        return Fields.fields(model.fields().stream().filter(field -> !field.key()
                                                                           .equals("derived")).toList());
    }
}
