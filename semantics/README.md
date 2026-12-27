# What a process does, in Lean

The [language](../language/language.md) says in words what a process does and what is undone when it fails. This is the same
as definitions that a computer can run and prove things about.

- `Process.lean`: steps, conditions, fallbacks, the order that facts give, what can have happened, and how a failed process
  ends, also when an inverse fails.
- `Derive.lean`: the undo that `pspec tree` shows a reader, worked out before anything runs; and `wellFormed`, what `pspec`
  refuses otherwise (PS126, PS127, PS128, PS134, and the order of the steps).
- `Right.lean`: the proof that a reader is told what is done, whichever step ends the process: one without a fallback, or one that
  fails with something its fallback is not for.
- `Each.lean`: `For each`, also one in another. A plan names each step once; it does what the process does that has the steps
  written out for every item. How many items a list has can depend on the item that it belongs to. A reader is told of each step once, and the text holds for every item. `losesNoItem` is what `pspec` refuses with PS120.
- `EachRight.lean`: the proof that this is so.
- `RandomPlans.lean` makes random plans, and `TryEach.lean` compares the two for them, with random lists and ways through them.
- `EachRuns.lean`: a step that runs another specification, where the step stands in a `For each`, or the specification has one, or
  both.
- `EachTransactions.lean`: transactions in a `For each`, one for each item.
- `Transactions.lean`: transactions. Each is written out as its calls, which leave nothing by themselves, and a commit behind
  the last of them, which makes the whole change. `pspec` refuses what does not fit that (PS120, PS121).
- `TryTransactions.lean`: compares the two for random processes with transactions.
- `Nested.lean`: a step that runs another specification. From outside it is like a call. When a step inside fails, the inner
  steps stand in the place of the one that runs them.
- `TryNested.lean`: compares the two for random processes that run another one, and asks whether both are right together when
  each is right alone.
- `Compare.lean`: asks whether the Java code of `pspec` says the same. It writes random processes as specifications, `pspec`
  reads them, and its answers are compared with the meaning defined here. The test `SemanticsTest` runs it.
- `Try.lean`: compares the two for random processes, in every world, after everything that can have happened.

**Proved:**

- `derivation_is_right`: what a reader takes from the undo that was worked out in advance is what undoing does: the same
  steps, in the same order, and the same ones left to a person. This holds for every well-formed process, in every world,
  after everything that can have happened, also when steps failed and their fallbacks ran, and whichever inverse fails.
- `plan_is_right`: the same for plans with `For each`, one in another to any depth, whatever the length of the lists, also when they
  are empty. A list can be
  given item by item or by one call, and either way be used up item by item.
- `no_item_stays_behind`: when one call gave the whole list and items were used up one by one, the call is undone after all,
  unless something was done that cannot be undone, or undoing something fails.
- `failed_gives_back`: what a step used up is there again after the process failed, when undoing it cannot fail and whatever uses
  up what it gave surely gives that back too. `pspec` asks this of a specification that has a fallback (PS116). So a fallback
  can go on as if it had never run.
- `transactions_are_right`: the same for processes with transactions. One change may give several facts, and different steps
  may use them up and give them back; it is whole again only when all of them are back.
- `half_is_nothing`: as long as one call of a transaction has not ended, nothing of the transaction is in place, undone, or
  left to a person.
- `each_transactions_are_right`, `half_for_an_item_is_nothing`: the same for the transactions of a `For each`, item by item.
- `nested_is_right`: the same when a step fails inside another specification, across the steps of both.
- `each_run_is_right`: the same when a step fails inside a specification that has a `For each`, or that runs in one, or both.
- `inner_waits`, `outer_waits`: no inner step starts before what the step that runs them waits for has ended, and nothing
  that waits for that step starts before every inner step that runs has ended.
- `inner_keeps_order`: inside, everything stands in the order that the specification has when it runs by itself.
- `not_either`: two steps that the tool takes for never both, because their conditions exclude each other or one is tried only
  when the other has failed, never both succeed.
- `accepted_is_clean_or_recorded`: however a well-formed process fails, and whichever inverse fails, every change is undone,
  or a person is told of it. It takes for granted that an inverse that succeeds does what it says, and that one that fails
  leaves the change in place.
- `running_may_end`: when a step fails while others run, letting them end is the same as if they had ended before. So
  everything said about undoing holds for them too.

**Left out so far**: `must follow`, and what rules work out.

**Compared but not proved**: `nested_is_right` takes for granted that the steps of both specifications are well-formed
together. `pspec` looks at each file alone, and at what goes in and out. In every random process so far that was enough.

**What this does not say.** The proof is about the derivation written here, not about the Java code of `pspec`, which also
shortens what it says. CI compares the two for random processes, with conditions, fallbacks, transactions, steps that run
another specification, and `For each`; every run takes new ones. Whatever `pspec` accepts must be well-formed here, in the order
that `pspec` gives it, and what it tells a reader must be what undoing does. That is a test and no proof.

To check the proofs and run the comparison, with [Lean](https://lean-lang.org) installed:

    cd semantics
    lake build
    .lake/build/bin/try 5000
    .lake/build/bin/try-each 2000
    .lake/build/bin/try-transactions 500
    .lake/build/bin/try-nested 500

To compare the Java code with it, from the main folder:

    PSPEC_SEMANTICS=$PWD/semantics/.lake/build/bin/compare mvn test -pl pspec-core -Dtest=SemanticsTest
