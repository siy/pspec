package org.pragmatica.pspec.process;

/// A step stands inside `loop`, which goes through a list of `item`. `own` marks the copy for the item that fails; the
/// other copy stands for every other item, or for all of them.
record Repeat(String loop, String item, boolean own) {
    static Repeat repeat(String loop, String item, boolean own) {
        return new Repeat(loop, item, own);
    }
}
