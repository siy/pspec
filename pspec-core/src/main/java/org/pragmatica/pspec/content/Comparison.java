package org.pragmatica.pspec.content;

import java.util.ArrayList;
import java.util.List;
import java.util.Set;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;
import org.pragmatica.pspec.content.Value.Field;
import org.pragmatica.pspec.content.Value.Fields;
import org.pragmatica.pspec.content.Value.Items;
import org.pragmatica.pspec.model.Spec;


/// Compares what two specifications mean. What only informs a person is ignored, and so is an order that says nothing.
/// Things with a name are compared under that name; everything else is compared whole.
public final class Comparison {
    static final String ROWS_IN_ORDER = "rows in order";
    private static final String ROWS = "rows";
    private static final String NAME = "name";
    private static final Set<String> NOT_COMPARED = Set.of("model", "about", "openQuestions");

    /// Values that make sense only as a whole.
    private static final Set<String> WHOLE = Set.of("type",
                                                    "value",
                                                    "smallestAmount",
                                                    "rounding",
                                                    "for",
                                                    "else",
                                                    "inverse",
                                                    "ifItFails");

    private Comparison() {}

    public static List<Difference> comparison(Spec first, Spec second) {
        return comparison(Model.model(first), Model.model(second));
    }

    public static List<Difference> comparison(Fields first, Fields second) {
        return compare(List.of(), compared(first), compared(second));
    }

    private static Fields compared(Fields model) {
        return Fields.fields(model.fields()
                                  .stream()
                                  .filter(field -> !NOT_COMPARED.contains(field.key()))
                                  .map(field -> field.key()
                                                     .equals("rules") && field.value() instanceof Items(List<Value> rules)
                                                ? Field.field("rules",
                                                              Items.items(rules.stream().map(Comparison::rule).toList()))
                                                : field)
                                  .toList());
    }

    // ---- a version of a rule is named by its dates, and the rows of a first-match table have an order
    private static Value rule(Value value) {
        if (! (value instanceof Fields rule)) {
            return value;
        }

        var rows = rule.text("kind").filter("first-match table"::equals).map(_ -> ROWS_IN_ORDER).or(ROWS);

        return Fields.fields(rule.fields()
                                 .stream()
                                 .map(field -> field.value() instanceof Items(List<Value> versions) && field.key()
                                                                                                            .equals("versions")
                                               ? Field.field(field.key(),
                                                             Items.items(versions.stream()
                                                                                 .map(version -> version(version, rows))
                                                                                 .toList()))
                                               : field)
                                 .toList());
    }

    private static Value version(Value value, String rows) {
        return value instanceof Fields version
               ? Fields.one(NAME,
                            "valid " + version.text("validFrom")
                                              .or("the beginning")
                           + " to " + version.text("validTo")
                                             .or("further notice"))
                       .with(rows,
                             version.get(ROWS))
                       .with("formulas",
                             version.get("formulas"))
                       .with("unread",
                             version.get("unread"))
               : value;
    }

    // ---- the comparison
    private static List<Difference> compare(List<String> place, Fields first, Fields second) {
        return Stream.concat(first.fields().stream(),
                             second.fields().stream())
                     .filter(field -> !Meaning.informs(field))
                     .map(Field::key)
                     .distinct()
                     .flatMap(key -> compare(below(place, key),
                                             key,
                                             first.get(key),
                                             second.get(key)).stream())
                     .toList();
    }

    private static List<Difference> compare(List<String> place, String key, Option<Value> first, Option<Value> second) {
        if (first.map(value -> Meaning.meaning(key, value)).equals(second.map(value -> Meaning.meaning(key, value)))) {
            return List.of();
        }

        var inside = WHOLE.contains(key)
                     ? List.<Difference> of()
                     : inside(place, key, first, second);

        return ! inside.isEmpty()
               ? inside
               : List.of(Difference.difference(place,
                                               first.map(Shown::shown).stream().toList(),
                                               second.map(Shown::shown).stream().toList()));
    }

    /// Empty when the difference is not inside, as between `can fail with: none` and not saying it.
    private static List<Difference> inside(List<String> place, String key, Option<Value> first, Option<Value> second) {
        if (isAll(Items.class, first, second)) {
            return compareItems(place, key, items(first), items(second));
        }

        return isAll(Fields.class, first, second)
               ? compare(place, fields(first), fields(second))
               : List.of();
    }

    private static boolean isAll(Class<? extends Value> kind, Option<Value> first, Option<Value> second) {
        return Stream.of(first, second)
                     .flatMap(Option::stream)
                     .allMatch(kind::isInstance);
    }

    private static List<Value> items(Option<Value> value) {
        return value.map(Items.class::cast)
                    .map(Items::items)
                    .or(List.of());
    }

    private static Fields fields(Option<Value> value) {
        return value.map(Fields.class::cast)
                    .or(Fields.NONE);
    }

    private static List<String> below(List<String> place, String key) {
        return Stream.concat(place.stream(),
                             Stream.of(key))
                     .toList();
    }

    private static List<Difference> compareItems(List<String> place,
                                                 String key,
                                                 List<Value> first,
                                                 List<Value> second) {
        return ! Meaning.isOrdered(key) && areNamed(first) && areNamed(second)
               ? compareNamed(place, first, second)
               : compareWhole(place, key, first, second);
    }

    /// Two things with one name cannot be told apart by it; a draft may have them.
    private static boolean areNamed(List<Value> items) {
        return items.stream()
                    .map(Comparison::name)
                    .filter(name -> !name.isEmpty())
                    .distinct()
                    .count() == items.size();
    }

    private static String name(Value value) {
        return value instanceof Fields fields
               ? fields.text(NAME)
                       .or("")
               : "";
    }

    private static List<Difference> compareNamed(List<String> place, List<Value> first, List<Value> second) {
        var here = missing(place, names(first, second), names(second, first));
        var inside = first.stream()
                          .flatMap(one -> second.stream()
                                                .filter(other -> name(other).equals(name(one)))
                                                .flatMap(other -> compare(below(place,
                                                                                name(one)),
                                                                          (Fields) one,
                                                                          (Fields) other).stream()));

        return Stream.concat(here.stream(),
                             inside)
                     .toList();
    }

    private static List<String> names(List<Value> of, List<Value> notIn) {
        var others = notIn.stream().map(Comparison::name).toList();

        return of.stream()
                 .map(Comparison::name)
                 .filter(name -> !others.contains(name))
                 .toList();
    }

    private static List<Difference> compareWhole(List<String> place,
                                                 String key,
                                                 List<Value> first,
                                                 List<Value> second) {
        var onlyFirst = without(first, second);
        var onlySecond = without(second, first);

        return onlyFirst.isEmpty() && onlySecond.isEmpty() && Meaning.isOrdered(key) && !meanings(first).equals(meanings(second))
               ? List.of(Difference.difference(below(place, "order"), shown(first), shown(second)))
               : missing(place, shown(onlyFirst), shown(onlySecond));
    }

    private static List<Difference> missing(List<String> place, List<String> onlyFirst, List<String> onlySecond) {
        return onlyFirst.isEmpty() && onlySecond.isEmpty()
               ? List.of()
               : List.of(Difference.difference(place, onlyFirst, onlySecond));
    }

    private static List<Value> meanings(List<Value> items) {
        return items.stream()
                    .map(Meaning::meaning)
                    .toList();
    }

    private static List<String> shown(List<Value> items) {
        return items.stream()
                    .map(Shown::shown)
                    .toList();
    }

    /// What is in `items` more often than in `others`.
    private static List<Value> without(List<Value> items, List<Value> others) {
        var left = new ArrayList<>(meanings(others));

        return items.stream()
                    .filter(item -> !left.remove(Meaning.meaning(item)))
                    .toList();
    }
}
