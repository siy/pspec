package org.pragmatica.pspec.content;

import java.util.List;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;


/// What a specification says, as plain data. `language/model.md` describes the keys.
public sealed interface Value {
    record Text(String text) implements Value {
        public static Text text(String text) {
            return new Text(text);
        }
    }

    record Flag(boolean on) implements Value {
        public static Flag flag(boolean on) {
            return new Flag(on);
        }
    }

    record Items(List<Value> items) implements Value {
        public static Items items(List<? extends Value> items) {
            return new Items(List.copyOf(items));
        }

        public static Items texts(Stream<String> texts) {
            return items(texts.map(Text::text).toList());
        }
    }

    record Field(String key, Value value) {
        public static Field field(String key, Value value) {
            return new Field(key, value);
        }
    }

    /// Keys in the order they were added. What is empty or not said is left out.
    record Fields(List<Field> fields) implements Value {
        public static final Fields NONE = new Fields(List.of());

        public static Fields fields(List<Field> fields) {
            return new Fields(List.copyOf(fields));
        }

        public static Fields one(String key, String text) {
            return NONE.with(key, text);
        }

        public Fields with(String key, Value value) {
            return fields(Stream.concat(fields.stream(),
                                        Stream.of(Field.field(key, value))).toList());
        }

        public Fields with(String key, String text) {
            return with(key, Text.text(text));
        }

        public Fields with(String key, Option<? extends Value> value) {
            return value.fold(() -> this, present -> with(key, present));
        }

        public Fields withText(String key, Option<String> text) {
            return with(key, text.map(Text::text));
        }

        public Fields withFlag(String key, boolean on) {
            return on
                   ? with(key, Flag.flag(true))
                   : this;
        }

        public Fields withItems(String key, List<? extends Value> items) {
            return items.isEmpty()
                   ? this
                   : with(key, Items.items(items));
        }

        public Fields withTexts(String key, Stream<String> texts) {
            return withItems(key,
                             Items.texts(texts).items());
        }

        public Option<Value> get(String key) {
            return Option.from(fields.stream().filter(field -> field.key()
                                                                    .equals(key)).map(Field::value).findFirst());
        }

        public Option<String> text(String key) {
            return get(key).filter(Text.class::isInstance)
                      .map(Text.class::cast)
                      .map(Text::text);
        }

        public List<Value> items(String key) {
            return get(key).filter(Items.class::isInstance)
                      .map(Items.class::cast)
                      .map(Items::items)
                      .or(List.of());
        }
    }

    /// Every text in this value, however deep.
    default Stream<String> texts() {
        return switch (this) {
            case Text(String text) -> Stream.of(text);
            case Flag _ -> Stream.empty();
            case Items(List<Value> items) -> items.stream().flatMap(Value::texts);
            case Fields(List<Field> fields) -> fields.stream().flatMap(field -> field.value()
                                                                                     .texts());
        };
    }
}
