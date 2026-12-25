package org.pragmatica.pspec.reading;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;


/// A part of the values of one column that no cell of the table tells apart.
sealed interface Region {
    /// A value in a cell. `rank` orders it among the values of its type, when they have an order.
    record Constant(String text, Option<BigDecimal> rank) {
        static Constant constant(String text, Option<BigDecimal> rank) {
            return new Constant(text, rank);
        }

        boolean isSame(Constant other) {
            return rank.flatMap(mine -> other.rank.map(its -> mine.compareTo(its) == 0))
                       .or(() -> text.equals(other.text));
        }

        boolean isOver(Constant other) {
            return rank.flatMap(mine -> other.rank.map(its -> mine.compareTo(its) > 0))
                       .or(false);
        }
    }

    /// What a cell asks.
    sealed interface Question {
        record Any() implements Question {}

        record Is(Constant value) implements Question {
            static Is is(Constant value) {
                return new Is(value);
            }
        }

        record Not(Constant value) implements Question {
            static Not not(Constant value) {
                return new Not(value);
            }
        }

        record Over(Constant value) implements Question {
            static Over over(Constant value) {
                return new Over(value);
            }
        }

        record AtLeast(Constant value) implements Question {
            static AtLeast atLeast(Constant value) {
                return new AtLeast(value);
            }
        }

        static Question any() {
            return new Any();
        }

        /// Whether it asks for an order, so that what lies between two values matters.
        default boolean isOrdered() {
            return this instanceof Over || this instanceof AtLeast;
        }

        default Stream<Constant> constants() {
            return switch (this) {
                case Any _ -> Stream.empty();
                case Is(Constant value) -> Stream.of(value);
                case Not(Constant value) -> Stream.of(value);
                case Over(Constant value) -> Stream.of(value);
                case AtLeast(Constant value) -> Stream.of(value);
            };
        }
    }

    record Point(Constant value) implements Region {
        static Point point(Constant value) {
            return new Point(value);
        }
    }

    /// Between two values, without them. An end that is missing is open.
    record Between(Option<Constant> low, Option<Constant> high) implements Region {
        static Between between(Option<Constant> low, Option<Constant> high) {
            return new Between(low, high);
        }
    }

    /// Everything that is not named in the column.
    record Other(List<Constant> named) implements Region {
        static Other other(List<Constant> named) {
            return new Other(named);
        }
    }

    default boolean fits(Question question) {
        return switch (question) {
            case Question.Any _ -> true;
            case Question.Is(Constant value) -> isAt(value);
            case Question.Not(Constant value) -> !isAt(value);
            case Question.Over(Constant value) -> isOver(value);
            case Question.AtLeast(Constant value) -> isAt(value) || isOver(value);
        };
    }

    private boolean isAt(Constant value) {
        return this instanceof Point(Constant mine) && mine.isSame(value);
    }

    private boolean isOver(Constant value) {
        return switch (this) {
            case Point(Constant mine) -> mine.isOver(value);
            case Between(Option<Constant> low, _) -> low.filter(bound -> !value.isOver(bound)).isPresent();
            case Other _ -> false;
        };
    }

    default String of(String column) {
        return column + switch (this) {
            case Point(Constant value) -> " is " + value.text();
            case Between(Option<Constant> low, Option<Constant> high) -> low.map(bound -> " is over " + bound.text()).or("") + high.map(bound -> (low.isPresent()
                                                                                                                                                  ? " and"
                                                                                                                                                  : " is")
                                                                                                                                                + " under " + bound.text()).or("");
            case Other(List<Constant> named) -> " is not " + String.join(" or ",
                                                                         named.stream().map(Constant::text).toList());
        };
    }

    // ---- all regions of a column
    /// `cases` has every value there is, for a choice. `isWhole` says that nothing lies between two neighbours.
    static List<Region> regions(List<Question> questions, List<String> cases, boolean isWhole) {
        if (!cases.isEmpty()) {
            return cases.stream()
                        .<Region> map(name -> Point.point(Constant.constant(name,
                                                                            Option.none())))
                        .toList();
        }

        var constants = new ArrayList<Constant>();

        questions.stream()
                 .flatMap(Question::constants)
                 .filter(value -> constants.stream()
                                           .noneMatch(value::isSame))
                 .forEach(constants::add);
        if (constants.isEmpty()) {
            return List.of(Between.between(Option.none(), Option.none()));
        }

        return questions.stream()
                        .anyMatch(Question::isOrdered)
               ? ordered(constants.stream().sorted((one, other) -> one.isOver(other)
                                                                   ? 1
                                                                   : -1).toList(),
                         isWhole)
               : Stream.<Region> concat(constants.stream().map(Point::point),
                                        Stream.of(Other.other(List.copyOf(constants))))
                       .toList();
    }

    private static List<Region> ordered(List<Constant> constants, boolean isWhole) {
        var regions = new ArrayList<Region>();
        var last = Option.<Constant> none();

        for (var constant : constants) {
            var before = last;

            if (! (isWhole && before.filter(low -> isNext(low, constant)).isPresent())) {
                regions.add(Between.between(before, Option.some(constant)));
            }

            regions.add(Point.point(constant));
            last = Option.some(constant);
        }

        regions.add(Between.between(last, Option.none()));

        return List.copyOf(regions);
    }

    private static boolean isNext(Constant low, Constant high) {
        return low.rank()
                  .flatMap(one -> high.rank()
                                      .map(other -> other.subtract(one)
                                                         .compareTo(BigDecimal.ONE) <= 0))
                  .or(false);
    }
}
