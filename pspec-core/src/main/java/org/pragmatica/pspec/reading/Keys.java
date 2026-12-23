package org.pragmatica.pspec.reading;

import java.util.List;
import java.util.stream.Stream;

import org.pragmatica.lang.Option;


/// The `- key: value` lines of one heading.
record Keys(List<Node> nodes) {
    static Keys keys(List<Node> nodes, String kind) {
        return new Keys(nodes.stream().filter(node -> node.kind()
                                                          .equals(kind)).toList());
    }

    Option<Node> node(String key) {
        return Option.from(all(key).findFirst());
    }

    Stream<Node> all(String key) {
        return nodes.stream()
                    .filter(node -> node.pair()
                                        .key()
                                        .equals(key));
    }

    Option<String> text(String key) {
        return node(key).map(node -> node.pair()
                                         .value());
    }

    Stream<String> list(String key) {
        return node(key).stream()
                   .flatMap(node -> node.pair()
                                        .list()
                                        .stream());
    }
}
