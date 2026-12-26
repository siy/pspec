package org.pragmatica.pspec.reading;

import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;


/// A record that one specification declares, and the Output of another one, or its own, that puts it together: both have the
/// same fields, of the same types, and the same ones may be missing.
final class Agreement {
    private static final String OPTIONAL = "optional ";
    private static final String NOTHING = "";

    private Agreement() {}

    /// The fields of an output as a record. A field is what its fact comes to, because the names of plain values are the
    /// specification's own business.
    static Option<Node.Pair> output(Map<String, String> types, Draft.Result result) {
        var names = names(types);

        return result.fact()
                     .filter(_ -> !result.uses()
                                         .isEmpty())
                     .map(fact -> new Node.Pair(fact,
                                                result.uses()
                                                      .stream()
                                                      .map(use -> (use.optional()
                                                                   ? OPTIONAL
                                                                   : NOTHING) + use.field()
                                                                 + " " + names.meant(use.path()))
                                                      .collect(Collectors.joining(", ", Kinds.RECORD_OF, NOTHING))));
    }

    /// Where `types` declares the record otherwise, in words that call the two places `here` and `there`. One that declares it
    /// as a reference looks at no field.
    static List<String> differences(Map<String, String> types, Node.Pair output, String here, String there) {
        var declared = Option.option(types.get(output.key())).or(NOTHING);

        if (!declared.startsWith(Kinds.RECORD_OF)) {
            return List.of();
        }

        var own = fields(declared);
        var built = fields(output.value());
        var names = names(types);

        return Stream.concat(own.keySet().stream(),
                             built.keySet().stream())
                     .distinct()
                     .flatMap(field -> Stream.of(Option.option(own.get(field))
                                                       .map(type -> shown(field,
                                                                          meant(names, type)))
                                                       .or(NOTHING))
                                             .filter(type -> !type.equals(Option.option(built.get(field))
                                                                                .map(other -> shown(field, other))
                                                                                .or(NOTHING)))
                                             .map(type -> difference(type,
                                                                     Option.option(built.get(field))
                                                                           .map(other -> shown(field, other))
                                                                           .or(NOTHING),
                                                                     here,
                                                                     there)))
                     .toList();
    }

    private static String difference(String own, String built, String here, String there) {
        return built.isEmpty()
               ? here + " it has a field `" + own + "`, and " + there + " it has none of that name"
               : own.isEmpty()
                 ? there + " it has a field `" + built + "`, and " + here + " it has none of that name"
                 : here + " it has `" + own + "`, and " + there + " `" + built + "`";
    }

    /// The type of each field, with `optional` before it where the field may be missing.
    private static Map<String, String> fields(String record) {
        return Kinds.items(record.substring(Kinds.RECORD_OF.length()))
                    .stream()
                    .map(Agreement::field)
                    .collect(Collectors.toMap(Map.Entry::getKey,
                                              Map.Entry::getValue,
                                              (first, _) -> first,
                                              LinkedHashMap::new));
    }

    private static Map.Entry<String, String> field(String text) {
        boolean isOptional = text.matches("optional \\w+ .*");
        var parts = (isOptional
                     ? text.substring(OPTIONAL.length())
                     : text).split(" ", 2);

        return Map.entry(parts[0],
                         (isOptional
                          ? OPTIONAL
                          : NOTHING) + parts[parts.length - 1]);
    }

    private static String meant(Names names, String type) {
        return type.startsWith(OPTIONAL)
               ? OPTIONAL + names.meant(type.substring(OPTIONAL.length()))
               : names.meant(type);
    }

    private static String shown(String field, String type) {
        return type.startsWith(OPTIONAL)
               ? OPTIONAL + field + " " + type.substring(OPTIONAL.length())
               : field + " " + type;
    }

    private static Names names(Map<String, String> types) {
        return new Names(Set.of(), Map.of(), Set.of()).with(types.entrySet()
                                                                 .stream()
                                                                 .map(type -> new Node.Pair(type.getKey(),
                                                                                            type.getValue()))
                                                                 .toList());
    }
}
