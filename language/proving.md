# What `pspec prove` proves

`pspec prove <file>` asks whether the invariants of a specification follow from its rules. It looks at every value the facts
can have, not at examples. It needs [Z3](https://github.com/Z3Prover/z3) on the path, or its place in `PSPEC_SOLVER`.

## 1. What is taken for granted

- the limits of numbers in the input (`at least 1`);
- every invariant with an `else`, because it refuses what breaks it;
- every invariant that is only about what calls give. Tests of those calls have to check it.

What remains is to be proved: every invariant about something that a rule works out. Only the rules are looked at, not whether
the step that uses them runs, so a case may be one in which the process has failed before.

## 2. The answers

| Answer | Means |
|---|---|
| `proved` | the rules can give nothing else |
| `proved for lists of up to 3 items` | the same, but something is counted or added up over a list, and longer lists were not looked at |
| `refuses what breaks it` | it has an `else`, and so it holds from then on |
| `rests on what is called` | no rule decides it; it is a requirement on the calls |
| `can break` | a case follows, the shortest that was found |
| `may break` | a case follows, but something was left out that may rule it out; it is named |
| `never refuses anything` | it has an `else`, and nothing can break it: the `else` is useless, or the condition is wrong |
| `its condition never holds` | nothing is ever as its `when` says |
| `cannot hold together with the others` | the invariants contradict each other. Everything would follow from them, so nothing is called proved |
| `not known` | with the reason |

The exit is 0 when nothing is wrong, 1 for `can break`, `never refuses anything`, `its condition never holds` and `cannot hold
together`, and 2 when the file is refused or there is no solver. `may break` and `not known` do not fail; read them.

## 3. What `prove` does not look at

This is about `pspec prove` alone. `pspec check` looks at all of it: that `max of Bids` names the field to compare, for example.
An invariant that rests on one of these is not proved, and the answer says so.

- groups of items (`for: ExpenseLines grouped by ...`), `min of` and `max of` over a list, and a repetition inside a repetition;
- clocks other than UTC: `day of X in "Europe/Madrid"` may be any day;
- months and years, and rounding a rate or a duration;
- which of several rules gives a fact. What a call can give may have any value anyway.

Leaving something out never makes a proof wrong. It can only make a case doubtful, and then the answer is `may break`.

## 4. Why it can be believed

The meaning that the solver is told and the one that `pspec check` uses for examples were written apart, and the tests compare
them. Other tests break a rule on purpose and ask for the case. A proof of the translation itself does not exist yet.
