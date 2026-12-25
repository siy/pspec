package org.pragmatica.pspec.tree;

import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Spec;


/// The reader's view of a specification.
public interface Tree {
    /// The process as text, or the states and what leads from each to the next. It fails when the order of the steps is not
    /// known.
    static Result<String> tree(Spec spec) {
        return spec.content()
                   .items("states")
                   .isEmpty()
               ? ProcessTree.draw(spec)
               : Result.success(StateTree.draw(spec));
    }
}
