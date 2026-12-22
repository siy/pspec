package org.pragmatica.pspec.model;

import java.util.List;

import org.pragmatica.lang.Option;


/// What the process is given, by the names the caller uses, and the failure an invalid one ends in.
public record Request(List<String> fields, List<Items> items, Option<String> failure) {
    public record Items(String item, List<String> fields) {
        public static Items items(String item, List<String> fields) {
            return new Items(item, fields);
        }
    }

    public static Request request(List<String> fields, List<Items> items, Option<String> failure) {
        return new Request(fields, items, failure);
    }
}
