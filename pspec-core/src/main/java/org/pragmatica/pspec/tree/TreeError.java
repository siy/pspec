package org.pragmatica.pspec.tree;

import org.pragmatica.lang.Cause;


/// Why a specification that was not refused has no tree.
public enum TreeError implements Cause {
    NO_ORDER("there is no tree: the specification has no steps, or an open question hides their order"),
    CHANGE_AROUND_LOOP("there is no tree: the undo of changes made inside `For each`, or before one that can fail, is not supported yet");
    private final String message;
    TreeError(String message) {
        this.message = message;
    }
    @Override
    public String message() {
        return message;
    }
}
