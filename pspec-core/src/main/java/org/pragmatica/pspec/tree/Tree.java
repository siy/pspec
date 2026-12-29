package org.pragmatica.pspec.tree;

import org.pragmatica.lang.Result;
import org.pragmatica.pspec.model.Spec;


/// The reader's view of a specification.
public interface Tree {
    /// The process as text, the states and what leads from each to the next, or a system and what crosses between its
    /// subsystems. It fails when the order of the steps is not known, or a file of the system cannot be read.
    static Result<String> tree(Spec spec) {
        if (!spec.content().items("states").isEmpty()) {
            return Result.success(StateTree.draw(spec));
        }

        return isSaid(spec, "parts") || isSaid(spec, "subsystems")
               ? spec.division()
                     .map(division -> SystemTree.draw(spec, division))
                     .toResult(isSaid(spec, "parts")
                               ? TreeError.ONE_SUBSYSTEM
                               : TreeError.NOT_WHOLE)
               : ProcessTree.draw(spec);
    }

    private static boolean isSaid(Spec spec, String key) {
        return ! spec.content()
                     .items(key)
                     .isEmpty();
    }
}
