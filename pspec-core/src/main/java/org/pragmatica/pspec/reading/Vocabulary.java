package org.pragmatica.pspec.reading;

import java.util.Comparator;
import java.util.List;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;


/// The closed sets of the language that the grammar does not hold, from `vocabulary.tsv`.
record Vocabulary(List<String> frontmatter,
                  List<String> required,
                  List<Replaced> operators,
                  List<String> sections,
                  List<Key> keys,
                  List<Form> forms,
                  List<Place> places,
                  List<Kind> kinds) {
    private static final String INTRODUCTION = "-";

    record Replaced(String refused, String instead) {
        static Replaced replaced(List<String> cells) {
            return new Replaced(cells.get(1), cells.get(2));
        }
    }

    /// A kind of file, and the section that only this kind has, and has to have.
    record Kind(String name, Option<String> section) {
        static Kind kind(List<String> cells) {
            return new Kind(cells.get(1),
                            Option.some(cells.get(2)).filter(section -> !section.equals("-")));
        }
    }

    /// A key and the rule of the grammar that lists it.
    record Key(String rule, String name, String value) {
        static Key key(List<String> cells) {
            return new Key(cells.get(1), cells.get(2), cells.get(3));
        }
    }

    /// What a value looks like: an example that parses, and the words for a message.
    record Form(String value, String example, String text) {
        static Form form(List<String> cells) {
            return new Form(cells.get(1), cells.get(2), cells.get(3));
        }
    }

    /// What may stand under one heading of one section: keys, and list items of another form.
    record Place(String section, String heading, List<Key> keys, Option<Form> item) {
        static Place place(List<String> cells, List<Key> keys) {
            var rules = List.of(cells.get(3).split(" "));

            return new Place(cells.get(1),
                             cells.get(2).replace('_', ' '),
                             keys.stream().filter(key -> rules.contains(key.rule())).toList(),
                             Option.some(new Form("", cells.get(4), cells.get(5))).filter(form -> !form.example()
                                                                                                       .equals("-")));
        }

        Option<Key> key(String name) {
            return Option.from(keys.stream().filter(key -> key.name()
                                                              .equals(name)).findFirst());
        }

        List<String> keyNames() {
            return keys.stream()
                       .map(Key::name)
                       .distinct()
                       .toList();
        }

        boolean hasItems() {
            return ! keys.isEmpty() || item.isPresent();
        }
    }

    static Vocabulary vocabulary(String table) {
        var rows = table.lines()
                        .filter(line -> !line.isEmpty() && !line.startsWith("#"))
                        .map(line -> List.of(line.split("\t")))
                        .toList();
        var keys = of(rows, "key").map(Key::key).toList();

        return new Vocabulary(of(rows, "frontmatter").map(row -> row.get(1)).toList(),
                              of(rows, "frontmatter").filter(row -> row.get(2)
                                                                       .equals("required"))
                                .map(row -> row.get(1))
                                .toList(),
                              of(rows, "refused").map(Replaced::replaced).toList(),
                              of(rows, "section").map(row -> row.get(1)).toList(),
                              keys,
                              of(rows, "form").map(Form::form).toList(),
                              of(rows, "place").map(row -> Place.place(row, keys)).toList(),
                              of(rows, "kind").map(Kind::kind).toList());
    }

    Option<Form> form(Key key) {
        return Option.from(forms.stream().filter(form -> form.value()
                                                             .equals(key.value())).findFirst());
    }

    /// The place before the first section.
    Option<Place> introduction() {
        return place(INTRODUCTION, "# ");
    }

    /// `heading` is a whole line; the longest heading that it starts with decides (`### Adapter ` before `### `).
    Option<Place> place(String section, String heading) {
        return Option.from(places.stream()
                                 .filter(place -> place.section()
                                                       .equals(section) && heading.startsWith(place.heading()))
                                 .max(Comparator.comparingInt(place -> place.heading()
                                                                            .length())));
    }

    /// The headings that may stand inside a section.
    List<String> headings(String section) {
        return places.stream()
                     .filter(place -> place.section()
                                           .equals(section) && !place.heading()
                                                                     .equals("##"))
                     .map(Place::heading)
                     .toList();
    }

    private static Stream<List<String>> of(List<List<String>> rows, String kind) {
        return rows.stream()
                   .filter(row -> row.getFirst()
                                     .equals(kind));
    }
}
