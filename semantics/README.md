# What a process does, in Lean

The [language](../language/language.md) says in words what a process does and what is undone when it fails. This is the same
as definitions that a computer can run and prove things about.

- `Process.lean`: steps, conditions, the order that facts give, what can have happened, and how a failed process ends, also
  when an inverse fails.
- `Derive.lean`: the undo that `pspec tree` shows a reader, worked out before anything runs; and `wellFormed`, what `pspec`
  refuses otherwise (PS126, PS127, PS128, and the order of the steps).
- `Try.lean`: compares the two for random processes, in every world, after everything that can have happened.

**Proved:**

- `accepted_is_clean_or_recorded`: however a well-formed process fails, and whichever inverse fails, every change is undone,
  or a person is told of it. It takes for granted that an inverse that succeeds does what it says, and that one that fails
  leaves the change in place.
- `running_may_end`: when a step fails while others run, letting them end is the same as if they had ended before. So
  everything said about undoing holds for them too.

**Stated and tested, not proved** (`DerivationIsRight`): what the reader is told is what is done.

**Left out so far**: `For each`, steps that run another specification, fallbacks, transactions, `must follow`, and values. The Java code is not this code: it has its own tests, which compare it with a simulation.

To check the proofs and run the comparison, with [Lean](https://lean-lang.org) installed:

    cd semantics
    lake build
    .lake/build/bin/try 5000
