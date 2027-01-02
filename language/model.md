# The model: a specification as JSON

Model version 0.1. It may still change; the first key, `model`, says which version a file has.

`pspec model <file>` writes everything a specification says as one JSON document. It is meant for tools that build
something from a specification (code, tests, diagrams) and for tools that read a specification back from code. Such a
tool needs no parser of its own. A complete example: [rent a bike](corpus/rent-bike.json), made from
[this text](corpus/rent-bike.ps.md).

## 1. What to expect

- **Only checked specifications have a model.** A refused file has none. A draft has one, with its `openQuestions`.
- **What is not said is left out.** There is no `null`. A list is empty only where that says something:
  `canFailWith: []` is the promise that a call does not fail, `undo: []` says that there is nothing to undo, and
  `list: []` is an empty list in a table.
- **Defaults are filled in** where leaving them out would make a reader guess: `for`, `ifItFails`, `driver`, and the
  adapter in the name of an inverse.
- **Nothing is hidden in a second file.** What a specification uses of its guarantees file is included. Another
  specification that a step runs has a model of its own; only its steps are here too, under `derived`.
- **Commentary is not included.** Six things are there only to inform a person: `about`, `driver`, `toldBy`, `basis` (the `from` of
  a rule), the `meaning` of a case or a reference, what a call `changes`, and `declaredIn`, the guarantees file an item comes from. `source` is the text an expression was read from.
- **Numbers are strings**, exactly as written but without spaces, so that `0.10` stays `0.10`.
- **`unread` marks a value that the tool did not understand** and passes on as it stands. It is found only in drafts: a
  final specification with such a value is refused. A tool that meets one should stop and ask.

## 2. The parts

| Key | Holds |
|---|---|
| `title`, `kind`, `about` | the heading and the frontmatter |
| `trigger` | `startedBy`, `gives`, `aspects` |
| `input` | `facts`; `fields`; `each` with the fields of list items |
| `onInvalidInput` | `failsWith`, `problemsReported` |
| `output` | `fact`; `fields`, each `from` a fact or a field of one, and `optional` when it may be missing |
| `failures` | `name`, `carries` |
| `facts` | `name`; `is`: `value` (`type`), `record` (`fields`, each with `optional` when it may be missing), `list` (`of`), `choice` (`cases`), `reference` (`meaning`), `permission` |
| `namedValues` | `value`; or `type` with `value`, `smallestAmount` or `configured` |
| `rules` | `kind`, `gives`, `chosenBy`, `formulas`, `versions`, `examples` |
| `contract` | `reconciliation`, `reliesOn` |
| `calls` | `name` (`Payments.hold`), `of` (`adapter` or `company rule`), `takes`, `canDoWithout`, `gives`, `canFailWith`, `effect` (`none` or `changes`), `changes` (what), `inverse`, `replaces`, `restores`, `atMostOncePer`, `examples` |
| `transactions` | `of`, `inverse` |
| `adapterGuarantees` | `after`, `calling`, `withTheSame`, `must` |
| `invariants` | `for`, `when`, `mustHold`, `else` |
| `steps` | `when` or `fallback`, `does`, `needs`, `ifItFails` (`process: fails`, or `try` with `onlyFor` when it is for some failures only); a repetition has `each`, `of`, `collectedAs` (if it collects something) and its own `steps` |
| `undo`, `states` | the sections of that name |
| `transitions` | `name`, `from`, `to`; `after` with `time` and `zone`; `when`, the tests of the result |
| `guarantees` | the entries of a guarantees file |
| `parts` | the processes and levels that the file lists |
| `offers` | `name`, `from`, `ends`, `instead`; of a system `calls`, or `answers` with `call` and `process` |
| `uses` | `name`, `from`, the part, or `outside` |
| `keeps` | `name`, `adapters`, `readBy` |
| `changeDrivers` | `name`, `decides`, `is`, `toldBy`, `asksFor` with `name` and `howOften` |
| `derived` | what follows from the rest; see section 6 |

An input field has a list of `checks`, in order, each with the `problem` it reports (a draft may not say it). `of its type` and `present` are
checks like the others.

## 3. Values and types

A value has one key that says what it is:

| Value | Means |
|---|---|
| `{"number": "0.50", "unit": "EUR"}` | a number; `unit` is a currency, `%`, or a unit in the plural (`days`) |
| `{"text": "RR"}` | a text |
| `{"date": …}`, `{"instant": …}`, `{"time": …}`, `{"weekday": …}` | a time literal |
| `{"case": "gold"}` | a case of a choice; `yes` and `no` are cases too |
| `{"fact": "Deposit"}`, `{"named": "Par"}` | a fact, or a field of one (`InvoiceLine.quantity`); a named value |
| `{"formula": "net"}` | another formula of the same rule |

A type is `{"fact": "TicketId"}` or `{"type": …}`, with a parameter where it has one: `amount` with `currency`,
`date and time` with `zone`, `exchange rate` with `to`, `list` with `of`.

## 4. Expressions and conditions

An operation is `{"op": …, "args": […]}`, so an expression is a tree and precedence is settled. Operators work from left
to right: `a - b - c` is `(a - b) - c`.

| `op` | `args` and other keys |
|---|---|
| `+ - * /`, `= != < > <= >=` | two |
| `min`, `max` | one or more |
| `count of`, `sum of`, `min of`, `max of`, `any of`, `all of` | a list, or a field of its items |
| `day of`, `time of`, `weekday of` | one, and the `zone` it is read in |
| `days between` | two dates |
| `position of` | the item of a repetition; the first is 1 |
| `where` | a list; its items whose `field` is over `over` |
| `is`, `is not` | a fact, and the `cases` one of which it is |
| `is present`, `is missing` | a fact, or a field of one |

`when` and `mustHold` are lists of tests, and all of them must hold. `for` is `{"the": "process"}`,
`{"each": …, "of": …}`, or `{"groupsOf": …, "by": […]}`, with `inPlace` when only what is in place counts.

## 5. Tables

A rule has one `version` for each span of dates; a missing `validFrom` or `validTo` is an open end, and a rule without
versions in its text has one with neither. A row says what it asks (`when`) and what it answers (`then`), by column. In a
`first-match table` the order of the rows decides; in an `exclusive table` it says nothing.

A cell is a value, or `{"any": true}`, `{"not": value}`, `{"over": value}`, `{"atLeast": value}`, `{"granted": true}`, `{"failsWith": …}`, or
`{"list": […]}`. An item of a list that is a record is `{"record": […]}`: the values of its fields, in the order in which
the fact declares them.

## 6. What is derived

`derived` holds nothing new: it follows from the facts the steps take and give, and from the inverses of the calls. It is
here so that no two tools work it out differently.

`steps` stand in position: by facts first, then by the order of the headings. Each has

- `after`: every step that is finished before this one starts. Steps that are in neither's `after` may run at the same
  time;
- `uses`: the facts that what it does takes, those it `needs`, and those its condition and its checks ask about;
- `gives`, `failures`: what it leaves behind, and how it can fail;
- `checksFirst`: the invariants that must hold before it runs;
- `whenTheProcessFailsHere`: absent when it cannot. `undo` names the steps and transactions to undo, in this order.
  `onlyIfDone` marks one that may not have run yet, and `unlessDone` the steps that take its change away for good.
  `{"all": ["acceptOffer", "confirmPlace"]}` in it means that these steps do so together: once all of them are done.
  `unlessNotUndone` names steps that give the change back when they are undone: when such a step is done and undoing it
  fails, the change stays gone. In `{"all": [...]}` it is the last one whose undoing fails, and the others must be done too. `mayFail` has the failures of the inverse itself.
  `recordedForAPerson` says that nothing is undone; `recordedForAPersonIfDone` names steps after which nothing is.
- `steps`: for a repetition, what is done for each item; for a step that runs another specification, the steps of that one.

A failure inside another specification belongs to the step inside that has it, and its `undo` goes on to the outer steps. The
outer step has `whenTheProcessFailsHere` only for failing before anything inside has run: when it refuses its input, or when
an invariant does not hold. In `undo`, `hold of takePayment` is the step `hold` inside `takePayment`, where the outer
process has a `hold` too; the plain name is then the outer one.

In `undo`, `{"forEach": "Seat", "undo": […]}` is done for each item, the last one first. What it says of a step is true of
each item by itself: with `onlyIfDone` the step may have run for some items and not for others, and with `unlessDone` the
change is gone for the items for which the other step has run. `hold of this Seat` is a step of another specification that
was running for the item that failed, and is undone for that item only. A step in `recordedForAPersonIfDone` counts when it
is done for any item.

For a system it holds `groups`, the `processes` that belong together because the same change drivers ask for them (missing when
the system lists none), and `boundaries`. Each boundary is `between` two parts and has a list of `crossings`:

| Keys | Means |
|---|---|
| `fact`, `usedBy`, `givenBy`, `ends`, `instead` | a fact that the part `usedBy` takes from processes of the other one |
| `process`, `runs` | a process that runs one of the other side |
| `changeDriver`, `is`, `asksFor` | somebody who asks for changes on both sides |
| `bothChange` | an adapter through which both sides change something |

A pair of parts that share nothing has no boundary here. Between two systems a crossing is `adapter`, `calledBy`, `calls` and
`answeredBy`. `questions` are what `pspec check` asks about processes that may be missing, as text. A draft with a file that cannot be used has no `derived`.

## 7. Comparing two specifications

`pspec diff <a> <b>` compares two models by what they mean. It writes each place where they differ, with `-` for the first
and `+` for the second. It exits with 0 when they mean the same, 1 when they differ, and 2 when one of them is refused.

- Things with a name are matched by name. A renamed step is one step gone and one step new.
- Order counts only where it says something: the rows of a first-match table, the operands of an operation, the order of
  undoing. The order of the headings counts only through the order of undoing.
- What only informs a person (section 1) is not compared. Promises in prose (`guarantee`, `mechanism`, `must`, what a failure
  carries) are compared as text.
- Expressions are compared as they are built, not by algebra: `a + b` and `b + a` differ.

## 8. From a model back to a specification

`pspec write <model>` writes the specification that a model describes, for tools that make a model: from code, for example,
or from answers in a form. Then it reads its own text again. It prints nothing, and exits with 1, when something in the model
did not arrive in the text, such as a key that does not exist. A specification that is refused is printed with the reasons,
which name its lines, and the exit is 1 too.

- **`write` after `model` gives a specification that means the same.** `pspec diff` finds nothing. The commentary is gone,
  because the model does not have it.
- **The text is always laid out the same way**, so a change in the model changes only the lines it is about.
- **Defaults may be left out**, and so may `source` and `derived`. An expression is written from its `op` and `args`;
  `source` is not looked at.
- **What has `declaredIn` is not written.** It stays in the guarantees file that `about` names, and that file must stand
  beside the model, like every other specification that a step runs.
