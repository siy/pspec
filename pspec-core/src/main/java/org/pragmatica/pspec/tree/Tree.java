package org.pragmatica.pspec.tree;

import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Spec;


/// The reader's view of a specification.
public interface Tree {
    /// The process as text. It fails when the order of the steps is not known.
    static Result<String> tree(Spec spec) {
        return ProcessTree.draw(spec);
    }
}
