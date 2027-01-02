package org.pragmatica.pspec.tree;

import org.pragmatica.lang.Cause;


/// Why a specification that was not refused has no tree.
public enum TreeError implements Cause {
    NO_ORDER("there is no tree: the specification has no steps, or an open question hides their order"),
    ONE_SUBSYSTEM("there is no tree of one subsystem; draw the system that lists it"),
    NOT_WHOLE("there is no tree: a file of this level or below it cannot be used, as an open question says");
    private final String message;
    TreeError(String message) {
        this.message = message;
    }
    @Override
    public String message() {
        return message;
    }
}
