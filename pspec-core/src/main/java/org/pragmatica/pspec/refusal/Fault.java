package org.pragmatica.pspec.refusal;

/// What can be wrong with a specification. The code is stable: tools and people may refer to it.
public enum Fault {
    SYNTAX("PS001", Reach.FILE),
    OPERATOR("PS002", Reach.FILE),
    FRONTMATTER("PS003", Reach.FILE),
    HEADING("PS004", Reach.FILE),
    LINE("PS005", Reach.FILE),
    ZONE("PS101", Reach.CONTENT),
    CONFIGURED_VALUE("PS102", Reach.CONTENT),
    PROBLEM_NAME("PS103", Reach.CONTENT),
    MUST_FOLLOW("PS104", Reach.CONTENT),
    RULE_DATE("PS105", Reach.CONTENT),
    REDECLARED("PS106", Reach.CONTENT),
    CALL_INCOMPLETE("PS107", Reach.CONTENT),
    INPUT_RULE("PS109", Reach.CONTENT),
    FAILURES_LIST("PS110", Reach.CONTENT),
    OUTPUT_SOURCE("PS111", Reach.CONTENT),
    TABLE_SHAPE("PS112", Reach.CONTENT),
    REPEATED_KEY("PS113", Reach.CONTENT),
    UNDECLARED("PS114", Reach.CONTENT),
    NOT_FINAL("PS115", Reach.CONTENT),
    CANNOT_TRY("PS116", Reach.CONTENT),
    MAY_USE_UP("PS117", Reach.CONTENT),
    DECLARED_OTHERWISE("PS118", Reach.CONTENT),
    USED_UP_BY_EACH("PS119", Reach.CONTENT),
    USED_UP_IN_PARTS("PS120", Reach.CONTENT),
    TRANSACTION_SPLIT("PS121", Reach.CONTENT),
    WRONG_VALUE("PS122", Reach.CONTENT),
    UNKNOWN_TYPE("PS123", Reach.CONTENT),
    KEY_NOT_THERE("PS124", Reach.CONTENT),
    WRONG_OPERATION("PS125", Reach.CONTENT),
    CALL_CONTRADICTS("PS126", Reach.CONTENT),
    GIVEN_TWICE("PS127", Reach.CONTENT),
    USED_UP_TWICE("PS128", Reach.CONTENT),
    TABLE_GAP("PS129", Reach.CONTENT),
    ROWS_OVERLAP("PS130", Reach.CONTENT),
    ROW_NEVER_DECIDES("PS131", Reach.CONTENT),
    EXAMPLE_CONTRADICTS("PS132", Reach.CONTENT),
    NOT_ALWAYS_THERE("PS133", Reach.CONTENT),
    WRONG_FALLBACK("PS134", Reach.CONTENT),
    NEVER_ASKED("PS135", Reach.CONTENT),
    NO_STEPS("PS136", Reach.CONTENT),
    TOO_EARLY("PS137", Reach.CONTENT),
    NOBODY_TOLD("PS138", Reach.CONTENT),
    MAY_BE_EMPTY("PS139", Reach.CONTENT),
    UNKNOWN_STATE("PS140", Reach.CONTENT),
    UNCLEAR_RESULT("PS141", Reach.CONTENT),
    CANNOT_START("PS142", Reach.CONTENT),
    NOT_ITS_FAILURE("PS143", Reach.CONTENT),
    NEVER_FILLED("PS144", Reach.CONTENT),
    PLACE("PS145", Reach.CONTENT),
    PROMISE("PS146", Reach.CONTENT),
    CHANGE_DRIVER("PS147", Reach.CONTENT),
    KEEPS("PS148", Reach.CONTENT),
    GUARANTEES_FILE("PS201", Reach.ORDER),
    UNKNOWN_ACTION("PS202", Reach.ORDER),
    UNKNOWN_FACT("PS203", Reach.ORDER),
    UNKNOWN_STEP("PS204", Reach.ORDER),
    UNKNOWN_INVERSE("PS205", Reach.ORDER),
    DUPLICATE_STEP("PS206", Reach.ORDER),
    CYCLE("PS207", Reach.ORDER),
    SPECIFICATION("PS208", Reach.ORDER);
    /// How far a fault goes. A fault of the file refuses any specification. A fault of the content refuses a final one
    /// and is an open question of a draft. A fault that hides the order of the steps also leaves a draft without a tree.
    public enum Reach {
        FILE,
        CONTENT,
        ORDER
    }
    private final String code;
    private final Reach reach;
    Fault(String code, Reach reach) {
        this.code = code;
        this.reach = reach;
    }
    public String code() {
        return code;
    }
    public Reach reach() {
        return reach;
    }
}
