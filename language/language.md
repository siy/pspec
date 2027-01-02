# The language of Process Specifications

Language version 1.0-pre.1. Everything here may still change; a file states the version it is written in.

A Process Specification (PS) is a Markdown file that says what a business process does, completely enough that nobody
has to guess: what starts it, what it needs, which steps it takes, how each can fail, and what is undone when one does.
A person reads it as a document. A tool reads the same file, checks it, and works out what follows from it.

The name of the file ends in `.ps.md`: it is Markdown wherever Markdown is shown, and in a list of files anybody sees what it is.

What a tool reads out of such a file is described in [the model](model.md).

To write one step by step, start with [your first specification](first-specification.md).

Complete examples: [buy a ticket](corpus/buy-ticket.ps.md), [issue an invoice](corpus/issue-invoice.ps.md),
[reimburse an expense claim](corpus/reimburse-expense-claim.ps.md). The smallest one is [rent a bike](corpus/rent-bike.ps.md), and
[book a trip](corpus/book-trip.ps.md) runs another specification.

## 1. Three ideas

**Order comes from facts.** A step says which facts it takes and gives. A step runs after the steps that give what it
takes, and two steps with no fact between them may run at the same time. The order of the headings means nothing. A step
cannot take the fact that it gives; what comes out needs a name of its own. When only an effect requires an order, the
earlier step gives a fact and the later one lists it under `needs`.

**Undo comes from the contract.** Each call that changes something names the call that undoes it, or says that it cannot
be undone. Nobody writes recovery steps.

**What is not said is asked, not assumed.** Defaults exist only where forgetting is safe. A missing effect, failure or
time zone is a question to the author.

## 2. Lines

1. **Normative lines** are headings, `- key: value` items under a heading that allows that key, and tables. Everything
   else is commentary: it is for people, and no tool reads it. What looks like a normative line and is not written as one
   (a heading that does not exist, an item without its dash or with `*`, a key without its colon) is refused, never taken
   for commentary. So there are no lists in commentary.
2. **A `- word:` line is always an item** and starts at the beginning of the line. Only the cases of a choice
   and what a change driver `asks for` stand in indented items. Any other indented line that does not continue a value is commentary.
3. **A list that ends in a comma goes on on the next, indented line.** Nothing else wraps: a prose value (`guarantee`,
   `mechanism`, `carries`, `from`) stays on one line.
4. **Operators are ASCII**: `+ - * / < > = <= >= !=`.
5. **A key stands once** under its heading; only a trigger may have several `aspect` lines, and an input several `fact`
   lines.
6. **A fact is declared before it counts**: every fact that is used stands under `## Facts`, here or in the guarantees file.
   Only an output's own name needs no declaration, neither in its specification nor in one that runs it.
7. **A field may not be named `fact`.** Any other name will do, for a field as for facts, rules, calls and steps.

## 3. Frontmatter

Flat `key: value` lines: `ps` (language version), `kind`, `state`, `origin`, `confirmed-by`, `driver`, `guarantees`, `level`. The
first four are required, in a draft too.

| `kind` | Body |
|---|---|
| `use case` | the sections of section 4 |
| `workflow` | the same, or `## States`, `## Transitions` and `## Named values` (section 10) |
| `guarantees` | `## Facts`, `## Contract`, `## Entries` (section 8) |
| `subsystem` | `## Parts`, `## Offers`, `## Uses`, `## Keeps` (section 11) |
| `system` | `## Parts`, `## Offers`, `## Uses`, `## Keeps`, `## Change drivers` (section 11) |
| `group` | the same, and `level` in the frontmatter says what it is called (section 11) |

`state` is `draft` or `final`. A draft is refused only for faults of the file itself: text that does not parse, an
unknown or misplaced section or key, a missing frontmatter key. Anything else is an open question.

## 4. Sections and keys

A specification is read from the top: what comes in, what goes out, what can go wrong, and what is done. What the facts are, how
the rules work and what each call promises stands below, to be looked up.

Sections stand in this order; one with nothing to say is left out. A use case always has steps, and a request that can have a
problem always has `## On invalid input` with both of its keys.

What comes in with the request stands under `## Input`: every field with its type, and whether it is required. A specification
has one form of request, whoever sends it. `started by` is for people; no tool reads it.

| `##` section | Items | Keys and forms |
|---|---|---|
| Trigger | attributes | `started by`, `gives`, `aspect: <Name> gives <Name>` |
| Input | one per field; `### Each <Item> of <field>` for list fields | `- field: <type>, required\|optional[, <check>, ...] becomes <Fact or Fact.field>`; or one `- fact: <Name>` for each fact that comes in as it is |
| On invalid input | attributes | `fails with`, `problems reported` |
| Output | `- fact: <Name>` first, then fields | `- field: <Fact or Fact.field>`, or `- field: <Fact>, optional` when it may be missing |
| Failures | one per failure the caller can get, and no other | `- Name` or `- Name: carries <what>` |
| Steps | `### <step>`, or `### For each <Item> of <List>[, collected as <Name>]` with `####` steps | `runs when`, `does`, `needs`, `if it fails`; in a draft also `must follow` |
| Undo | attributes | `inverse: <spec> \| cannot be undone`, `at most once per` |
| States | one per state, the first is where it begins | `- <State>` |
| Transitions | one per process, state and result | `- <spec>: <State> to <State>`, then `, after <time>` and `, when <Fact> is <case>` where needed |
| Facts | one per fact | `value <type>`, `record of [optional] <field type>, ...`, `list of <Name>`, `choice of <case>, ...` (cases explained as indented items), `reference, <what it is>`, `permission` |
| Named values | one per name | `- Name: <value>`, or `- Name: <type>, configured` |
| Rules | `### <Rule>` | `kind` (`exclusive table`, `first-match table`, `formulas`), `gives`, `chosen by`, `driver`, `from`; formulas as `` - name: `expr`, <rounding> ``; a table, or `#### valid <from> to <to>` versions each with its table; one `#### Examples` |
| Contract | `reconciliation`, `relies on`; then `### Adapter <Name>`, `### Company rule <Name>`, `### Transaction <Name>` | a call (`#### <name>`): `takes`, `can do without`, `gives`, `can fail with`, `effect`, `inverse`, `replaces`, `restores`, `at most once per`, `driver`; a transaction: `of`, `inverse` |
| Adapter guarantees | `### <a sentence>` | `after`, `calling`, `with the same`, `must` |
| Parts | one per process or level below | `- <spec>`, `- <Name>` |
| Offers | `### <Fact>` | `from`, `ends`, `instead`; of a system `- <call>: <process>` or `calls` |
| Uses | one per fact of another part, or per adapter | `- <Fact>, from <Part>`, `- <Adapter>, from <System>`, `- <Adapter>, from outside` |
| Keeps | one per store | `- <what>: <Adapter>, <Adapter>`, `, read by <whom>` |
| Change drivers | `### <Name>` | `decides`, `is`, `told by`, `asks for`, `known as` with an indented `- <spec>: <how often>` for each process |
| Invariants | `### <Name>` | `for`, `when`, `must hold`, `else: fails with <Failure>` or `else: problem <Problem>` |

**Defaults:** `runs when: always`, `if it fails: the process fails`, `needs` nothing, `for: the process`, `when: always`,
`driver:` the one in the frontmatter.

## 5. Words

| Word | Means |
|---|---|
| fact | something the process knows: given by the request, by a rule, or by a call |
| reference | stands for something that nobody looks inside; having it is what counts. A few words say what it is: `- CopyHold: reference, one copy, set aside for this loan` |
| permission | a fact that a rule grants, or refuses with a failure |
| adapter | a system outside the process that the company provides; its calls are listed under it |
| company rule | a decision the company makes in its own way; the spec fixes only its results for the examples |
| call | one operation of an adapter or a company rule |
| can do without | what a call takes when it is there, and works without when it is not |
| effect | whether a call changes something outside the process: `none`, or `changes` and what it changes: `changes the copies on the shelf` |
| inverse | the call that undoes a change |
| replaces, restores | this call uses up facts that were in place; this inverse puts them back |
| at most once per | repeating the call with the same facts has no second effect; these facts must be there before the call |
| invariant | something that must hold |
| exclusive table | exactly one row fits |
| first-match table | the first row that fits, from the top, decides |
| change driver | somebody who can ask for a change of a process: a team of the company, a partner, a law |
| reconciliation | the call that records what could not be undone, for a person to finish. It takes `Unfinished`, a built-in fact: what failed, and every change still in place |

## 6. Failing and undoing

**A call states its failures, its effect, and how it is undone.** `can fail with: none` is a promise that it does not fail. A
reported failure means its change is not in place. A step cannot make a change whose call names no `inverse`; `inverse: cannot be
undone` is an answer. Only an inverse itself, and the call for the reconciliation, need none.

**A step without `if it fails` fails the process** when it fails. `if it fails: try <step>` runs another step instead,
one that has `runs when: as fallback`; the failure then goes no further. What is tried goes on as if the step had never run.

**A fallback may be for some failures only:** `if it fails: try sendInvoice, only for ProviderUnavailable`. With any other failure
the process fails and is undone, as without a fallback: [this order](corpus/pay-on-credit.ps.md) is not sent on credit to somebody whose
card was declined. Without `only for`, it is for every failure. A failure that the step cannot have is refused.

**When the step runs another specification**, a failure in there must leave nothing behind: no change that cannot be undone,
and nothing used up that its undo does not surely bring back. Such a fallback is for every failure; `only for` is refused.

**Two good endings** need the same. When there is no place, somebody goes on the waiting list, and that is no failure of the process.
The step that holds the place says `if it fails: try joinWaitingList`, and every step that is only for those with a place says
`runs when: PlaceHold is present`.

**A fallback stands in for one step.** Some step must try it, or it never runs. Two steps can share a fallback only when never
both run: otherwise both could fail, and it would have to run twice.

**What a rule works out from something that a change gave can be used up only if it surely comes back**: the inverse `restores`
it and cannot fail. A rule may leave out some of a list, or make one of two, so otherwise nobody knows what is left of the change.

**When the process fails, the changes in place are undone**, by position in the step order, latest first, each by its
`inverse`. Position is by facts first, then by the order of the headings, so parallel work is undone in a fixed order
too.

**The calls of a transaction happen together or not at all**, and are undone as one, by the transaction's inverse. When one of them
fails, or the process fails before all of them are done, none of them is in place. So

- no call of it names an `inverse` of its own;
- each call is done by one step, all with the same `runs when`, and none is a fallback or has one;
- what one of them gives is there only when all are done. A step that uses it waits for all, and none can stand between them;
- a later step may use up what they gave only if its inverse `restores` all of that. Otherwise nothing whole would be left to undo.

**What runs when a step fails may end; nothing new starts**, not even a fallback or the next item. What ends well by then is
undone like everything else, or counts as a change that cannot be undone. The process fails only when nothing runs any more.

**Undoing goes on when an inverse fails.** A person is told of the change it was for. What that inverse would have restored
stays gone, so it is not undone either: in [take a place](corpus/take-place.ps.md), when an offer cannot be returned, there is no place
in the queue to give up.

**Whatever may stay in place, somebody is told.** That is so when an inverse can fail, or when something fails after a change
that cannot be undone. Then the contract begins with `reconciliation`, the call that records it for a person. That call takes
`Unfinished` and cannot fail: otherwise nobody would hear of it. A guarantees file can name it once for several processes.

**A change that was used up is not in place**, until the inverse of the step that used it up `restores` it. In
[take a place](corpus/take-place.ps.md) the place in the queue is gone only when the offer was accepted and also confirmed:
a confirmed place is cancelled as a whole, while returning an offer gives the place in the queue back.

**A call says one thing of itself.** One without an effect uses up nothing, restores nothing and has no inverse. A call takes
what it `replaces`, and its inverse has an effect and restores only what the call replaced.

**No fact is given twice in one run, and no change is used up twice.** Two steps may give the same fact, or use up the same
one, only when never both run: their conditions exclude each other, or one is the fallback of the other. `Source is queue and
Kind is new` excludes `Source is open`: one part that cannot hold with the other is enough. It must be the same fact: that
`Loan is present` and `Refusal is present` never meet is not seen, but `Loan is present` and `Loan is missing` is. A fallback runs only where the step
that tries it was to run.

**What a step uses is there whenever the step runs**, and what the output uses is always there, unless it says
`optional`. A fact that is given only under a condition needs another step that gives it otherwise, or a user that runs
only when it is there: `runs when: VatNumberStatus is present`. This is refused only when it is certain: when one
answer, such as `VatNumber is missing`, is enough to leave the fact out. Two conditions on different facts may depend on
each other, and two expressions are not compared.

The same holds for an `optional` input. A step that uses it runs only when it is there: `runs when: Note is present`. An
invariant without `when` can also demand it: `must hold: Note is present`. A call that works either way says `can do without:
Note`, and then it may be missing, whoever gives it.

**Whoever compares a fact that may be missing asks first whether it is there.** Nothing says whether `` `Amount > 3` `` holds without an
amount, so it is refused, and `` Amount is present and `Amount > 3` `` is not. This goes for `runs when`, where a case such as
`Kind is gift` is a comparison too, and for an invariant, which says `when: Amount is present`. A condition that is only there
together with the fact is enough: when the fee is given only for `Tier is gold`, `` Tier is gold and `Fee > 3` `` asks nothing more.
What `at most once per` names is always there when the call is made. Here a step or an invariant is refused as soon as it may
meet the fact missing, not only when that is certain: [this one](corpus/compares-what-may-be-missing.refuse.ps.md).

**A record says which of its fields may be missing:** `SentParcel: record of label Label, optional note DriverNote`. The rest
follows from that:

- Whoever uses such a field asks for it first: `runs when: SentParcel.note is present`, or the call says `can do
  without: SentParcel.note`. An invariant without `when` can demand it here too. Whoever compares it asks first, as
  for a whole fact. All of this is refused as soon as a step may run without the field, not only when that is certain.
  A call that takes the whole record needs to ask nothing.
- An `optional` input becomes only a field that the record marks `optional`. A record that the input puts together field by
  field gets every other field: [this](corpus/optional-input-into-record.refuse.ps.md) is refused.
- No total is taken over such a field of a list, and no list is grouped by it, because nothing says what counts for an item
  without it: [this](corpus/latest-of-some.refuse.ps.md) is refused.
- A table of examples has no way to leave a field out. Every value of the record is written there.

A field may be called like a key, such as `kind`, `from` or `when`; only `fact` is taken, and `optional` in a record.

A field of the output that may be missing says `optional`: `- note: Note, optional`. That holds for an optional input that is
passed on, and for a fact that a step gives only under a condition. A field that is always there does not say it. The output
itself is always there.

**Once a change that cannot be undone is in place, nothing more is undone.** Everything in place is recorded for a person.

**So a step that cannot be undone waits for every step that can still fail.** Otherwise the bike is gone when the deposit is
declined, only because nobody said which comes first; [this](corpus/too-early.refuse.ps.md) is refused. The step says `needs`
and names what the other one gives. If that is given only under a condition, its call takes it and says `can do without`. Inside
`For each`, one item is done when another one fails, so what cannot be undone stands in a `For each` of its own, after the
first. It is not refused where waiting does not help: when the other step needs what this one gives, or when both can fail and
neither can be undone.

**`For each` counts once for every item**, in the order of the list, so what was done for the last item is undone first.
When a step fails for one item, the process fails, and what was done for every other item is undone too. One change that
cannot be undone, for any item, and nothing more is undone. A step that uses up the item takes only that item out of place:
in [book a group](corpus/book-group.ps.md) a seat that was confirmed is cancelled, and one that was only held is released.

`, collected as <Name>` gathers what the steps give for the items into a list, for the steps after it. The list is declared, and
some step inside gives its items. A `For each` that gives nothing, such as one that sends messages, leaves it out.

A step inside it can run for some items only, by its `runs when`; then the collected list has fewer items.

Each item has its own facts. So inside `For each`

- `replaces` can only name the item, or what was given for it. A fact from outside belongs to all items, and the first one
  would leave nothing for the second;
- the item can be used up only if the items were given one by one too, by another `For each`, or if it comes back: the inverse
  `restores` it, and so does the inverse of whatever uses up what was given for it. When one call gave the whole list, its
  change can only be undone as a whole, and the other items would stay behind. A step that cannot be undone may use up the
  item, because then everything is left to a person;
- the list may not come from a step that itself used up what another `For each` gave;
- the calls of a transaction are all in the same `For each`, once for each item, or all outside;
- no other `For each` can stand. A step can run a specification that has one.

Several `For each` can go over the same list, one after another or at the same time, as in
[invite guests](corpus/invite-guests.ps.md). What one of them gives for an item, the other sees only as the collected list.
Their steps have different names, and only one of them can use up the items.

**Failures** lists what the caller can get, no more and no less. A failure that some `try` handles, or that only an inverse
can have, is not in it.

## 7. Values

**Input checks.** `else <Problem>` names the problem that is reported when a check fails, and covers every check since the
previous `else`:

    - number: whole number, required else SeatNumberMissing, at least 1 else SeatNumberNotPositive becomes SeatLocation.number

In a final spec every check has one; only `text, optional` has nothing to fail. A rule across several input fields is an
invariant with `- else: problem <Problem>`. An invariant over the request alone must have an `else`. One that uses a later
fact cannot be a problem of the input; it says `fails with <Failure>`, and refuses before each step that lists it under `needs`.
Some step must, or it would never refuse anything: every step that must not run without it, not only the first. An invariant with no `else` never refuses a request: the rules
and calls are tested against it. An invariant is named after what must hold (`TotalsAddUp`).

**Expressions** are in backticks: `count of`, `sum of`, `min of`, `max of`, `any of`, `all of`, `min(a, b)`, `max(a, b)`,
`position of X`, `X where f is over v` (no other comparison stands there), numbers with a unit (`0.00 EUR`), text in double quotes.

An expression must fit together. Amounts are added and compared only in one currency, and with other amounts: `Deposit >= 0.00
EUR`, not `Deposit >= 0`. An amount times a number or a rate is an amount; divided by an amount, it is a number. A number or an
amount times an `exchange rate to EUR` is an amount in EUR. A duration is added to a date or a point in time, but hours never
to a date. Two dates are not subtracted; `days between` counts. A formula gives what its fact or field is, and a whole number
only when it is one or is rounded to 1. A condition is yes or no; a case is asked for with `X is <case>`.

**Dates and points in time** are written in an expression as in the table below, without quotes: `InvoiceDate >= 2026-03-01`.

**Table cells** hold a value, or one of these: `any`; `not <value>`; `over <value>`; `at least <value>`; `granted` or
`fails with <Failure>`, for a permission; `empty`; a list as `(a, b), (c, d)`, each item written as the values of its
fields. The first column of a rule's table, `#`, numbers the rows. The line of dashes under the names is required, and
so is at least one row. Every row has as many cells as there are columns, and no two columns have one name.

**A table leaves nothing open.** Whatever comes, some row fits. In an exclusive table only one fits, and in a first-match table
every row decides something that the rows above it do not. The versions of a rule leave no day out between them, and no two are
valid on the same day. A combination that cannot come still needs a row; `any`, or `fails with`, is enough. A table that
compares with a fact or a configured value is not checked, because what fits is known only when the process runs.

**An example says what its rule says.** In `#### Examples` the answer is the one that the table gives, in the version valid on
the day of the example, or the one that the formula works out to. Formulas are worked out exactly and rounded only where they
say so. An example that leaves out something the rule needs is not checked. Neither is a formula with a configured value, one
that rounds a rate or a duration, or one that adds months or years to a point in time.

**Of an empty list**, `sum of` is zero, `any of` is `no` and `all of` is `yes`. It has no `min of` and no `max of`. So
these two are refused unless the list has an item for certain: it comes in with `at least one`, an invariant says
`count of Bids > 0`, the step that uses it `runs when` that is so, or it is collected from such a list by a step that always
runs. Of a list of records they need the field: `max of Bids.price`.

**Conditions** (`runs when`, `when`, `must hold`): an expression, or `X is [not] a [or b ...]`, `X is present`,
`X is missing`, joined by `and`. **Scopes** (`for`): `the process`, `each <Item> of <List>`,
`<List> [in place] grouped by <field>, ...`. The field is written with the list,
`RefundLines.article`; for a list that comes in with the request also with its item, `ReturnedItem.article`.

**Rounding** is always stated: `exact`, or `rounded` with `half up`, `half even`, `up` or `down`, then `to <n>`
(`rounded half up to 0.01`). `half up` and `up` round away from zero, `down` towards zero.

**Versions of a rule** are chosen by a business date: `chosen by` names a fact or field of type `date`, never the clock.

**Types.** Every fact, field and input has one of these, or the name of a declared fact, or is a `list of` one:

| Type | Literal |
|---|---|
| `text`, `currency` | `"Ruritania"`, `"EUR"` |
| `whole number`, `decimal number` | `15`, `1.50` |
| `rate` | `5%` |
| `amount in <currency>` | `50.00 EUR` |
| `exchange rate to <currency>` | `4.3215` |
| `yes or no` | `yes` |

A value stands only where its type does: `0.00 USD` is no value for `amount in EUR`, and text without quotes is no text. A
choice has only its cases. An input field may say just `choice` or `list`; the fact it becomes says of what. `over` needs a
type with an order: a number, an amount, a rate, or a time. An answer is one value, never `any`, `not` or `over`.

**Time:**

| Type | Means | Literal |
|---|---|---|
| `date` | a calendar date, no time, no zone | `2026-03-01` |
| `date and time in <zone>` | a point in time, read on the clock of `<zone>` | `2026-03-01T14:30:00Z` |
| `time of day` | a wall-clock time, no date, no zone | `18:00` |
| `zone` | a time zone | `"Europe/Madrid"` |
| `duration` | a length of time | `24 hours`, `7 days` |

`<zone>` is `UTC`, a zone name in quotes, or a fact, field or named value of type `zone`. Points in time compare as
instants, whatever their zones. `day of X in <zone>`, `time of X in <zone>` and `weekday of X in <zone>` read a point in
time on a clock; `weekday of` a `date` needs no zone. `days between A and B` counts calendar days, and is negative when `B`
is earlier. Days, weeks, months and years added to a `date` are calendar units (a day past the end of a month becomes its
last day); added to a point in time, a day is 24 hours.

**Configured values.** `- BusinessZone: zone, configured` is supplied by whoever runs the application. The spec gives its
type and never a value.

## 8. Guarantees files

Calls and facts that several processes share are declared once, in `<Name>.guarantees.ps.md`. A spec names the file in its
frontmatter (`guarantees: Shop`), uses what it declares, and never declares it again. Example:
[Shop](corpus/Shop.guarantees.ps.md).

`## Entries` holds the promises of the shared systems. Each `### <Entry>` has `- operations:`, `- guarantee:` and
`- mechanism:`, and its invariants as `####` headings. `guarantee` and `mechanism` are prose that no tool checks. How a system
keeps its promise when a machine or a network fails is a matter of its implementation, and is not said here.

## 9. Running another specification

A step may run a whole specification: `- does: take-payment` runs the one in `take-payment.ps.md`, in the same folder. Such a
file has a name of at least two words joined by hyphens; that is how it is told from a call or a rule. Example:
[book a trip](corpus/book-trip.ps.md) runs [take payment](corpus/take-payment.ps.md), which is undone by
[refund payment](corpus/refund-payment.ps.md).

**From outside it is like a call.** Everything the outer one needs to know stands in the other file:

| As a call | In the other specification |
|---|---|
| takes | the facts of its `## Input` and `## Trigger` |
| gives | the fact of its `## Output` |
| can fail with | its `## Failures` |
| changes something | when one of its steps does |
| inverse | `inverse` under its `## Undo`: another specification, or `cannot be undone` |

**Facts are matched by name.** Whoever runs it must have every fact it takes. A fact that goes in or out must be
declared the same in both, and so must the facts in its type (the words after `reference` may differ); a shared
guarantees file is the easy way. An output is a record too. Whoever declares it has the same fields, of the same types,
with the same ones `optional`: [shipping a gift](corpus/ship-gift.ps.md) knows that a parcel may have gone out without a
note, and [this one](corpus/record-differs-from-output.refuse.ps.md) does not. Whoever does not declare it knows it as
it is there. A name for a plain value is that value, so `label Label` and `label text` are the same. All other names are
its own: two specifications may each have a `SeatHold`, or a step `hold`, and mean different things.

**When it fails inside, everything is undone.** Its own changes come first and then the outer ones, exactly as if its steps
stood in the place of the step that runs it. If that step says `if it fails: try <step>`, only its own changes are undone, and
the other step runs. When it has finished and the outer process fails later, it is undone as one, by its `inverse`.

**What is refused:**

- a final specification that runs a draft, or one that runs itself, directly or through others;
- `if it fails: try <step>` when the other one can fail after a change that cannot be undone: a person must finish that;
- one that `replaces` a fact it was given on some ways through and not on others;
- using up its output when it has used that up itself. It may still give it, because the number of a sold seat is worth knowing.

## 10. States, and what time starts

A thing that lives longer than one process has states. A `workflow` lists them, and says which process leads from which
state to which: [a copy of a book](corpus/copy-of-a-book.ps.md) is lent, comes back, and may have to be repaired.

```
## States
- available
- lent
- overdue
- damaged

## Transitions
- lend-book: available to lent
- send-reminder: lent to overdue, after Loan.dueOn in LibraryZone
- return-book: lent to available, when Returned.condition is good
- return-book: lent to damaged, when Returned.condition is bad
```

**A transition runs a specification**, a file beside this one, with everything that section 9 asks of it. The first
state is where it begins, and some way must lead from there to every other. A name that goes in or out of two of these
specifications is declared alike in both.

**A failure leads nowhere.** A process that fails undoes what it did, so the state stays as it was, apart from what is
left for a person. That is why failures are not written here.

**`when` says which result leads where.** It asks for cases of what the process gives, as `runs when` does:
`Returned.condition is good`, or `is present` and `is missing` for an output that is `optional`. Every result must lead
to one state and not to two, so a forgotten case is refused. An expression between backticks cannot stand here: whether
two of them leave something out could not be told for certain. Let a rule of the process turn it into a choice. A result
that changes nothing is written `lent to lent`.

**`after` says that time starts it.** It takes a date and time, or a date with a zone, and then the end of that day
there is meant. `` after `Loan.dueOn + 3 days` in LibraryZone `` counts on from it.

- What it counts from must be known in that state: the output of a process on every way that leads there. The same goes
  for every fact the process needs, because nobody is there to supply it. What its own `## Trigger` gives comes with the
  start.
- It never starts before that time, nor when the state was left before. How soon after that it starts is not promised
  here.
- When it fails, the state is as it was and the time has passed, so it is started again.
- When somebody returns the book just as the reminder starts, only one of them may make its change.

The last three are demands on whatever runs the specification. `pspec check` cannot see whether they are met.

`after` comes before `when` if a transition has both. A repeated start, such as every night, cannot be said yet.

## 11. Levels above the process

A company has more processes than one group of people can look after. Two more kinds of file say how they are divided:
[a subsystem](corpus/Lending.subsystem.ps.md) lists its processes, and [a system](corpus/Library.system.ps.md) its subsystems.
Their names are one word that begins with a capital letter, and the files are `<Name>.subsystem.ps.md` and
`<Name>.system.ps.md`. A system can list processes directly, when it is small.

**Who needs more levels adds them**: a company of several systems, or a region. Such a file is `<Name>.group.ps.md` with
`kind: group` and `level: company`. The word after `level` is for people; `pspec` takes any. All levels follow the same rules.

The files of a part stand beside the file that lists it, or all of them in a folder of its name. A name means something within
one system only: two systems can each have a `Booking`, and nothing compares them. So each system has a folder of its own, unless
it is the only one.

```
## Parts
- lend-book
- return-book

## Offers

### Loan
- from: lend-book
```

**A part** is a use case or a workflow. One with `## States` is a part too: its subsystem looks after that thing.

**What a subsystem offers, others may rely on.** The process under `from` gives the fact. A promise that ends says so:
`- ends: 2027-06-30`, and `- instead: <Fact>` names the other offer that takes its place. Nothing here has a version number: a
fact in a new form is a new fact, with a name of its own.

**Uses** lists the facts that its processes need and none of them gives, each with the part it comes from.

**Who is behind an adapter** is one of three: a store that is kept here, a system beside this one, or somebody outside.

```
## Uses
- Ledger, from Accounting
- Messages, from outside

## Keeps
- seats: Seats, Sales
- unfinished work: Office, read by CustomerCare
```

- **Keeps** stands in the file of the level that looks after the store. One store can have several adapters, and `read by` names
  people who work with it.
- **Uses** of a system names adapters, and not facts. What comes from outside for one system comes from outside for the level above
  it too, or from a part beside it, and that file says so again.
- Nobody has to say this. Once a system says it for one adapter, it says it for all that its processes call.

**What a system offers is calls**, and each names the process that answers it. Here the names of two systems meet, and nowhere else:

```
## Offers

### Ledger
- sale: record-entry
- refund: record-entry
```

A system of somebody else has no `## Parts`, and its calls no process: `- calls: setAside, take, refund`. Whether the facts that are
sent and received fit each other is not checked.

**A change driver** is somebody who can ask for a change. A system lists them, also those whom it can only follow:

```
### TownCouncil
- decides: fees and deposits
- is: followed
- told by: its decisions since 2020
- asks for:
  - lend-book: every few years
  - return-book: every few years
```

- `is` says what can be done about it: `ours`, `negotiable` or `followed`.
- `told by` says how anybody knows. It is for people.
- `asks for` says how often a change of each process is asked for: `weekly`, `monthly`, `quarterly`, `yearly` or `every few years`.

**One change driver with two names.** The level above two systems says when they mean the same one:
`- known as: Ticketing.FinanceControl, Accounting.FinancialController`. It needs no other key, because the systems say the rest.

`## Change drivers` can be left out while nobody has counted. Once it is there, somebody asks for every process, and everybody
whom a process names as its `driver` is there and asks for it.

**What is refused**, besides a part or a subsystem without a file, and a final file that lists a draft:

- a process that is a part of two subsystems of one system;
- one that a part runs, or a change driver asks for, and that is a part of none;
- an offer that its process does not give, a use that no process needs or nobody offers, and one that is not said;
- an adapter that is kept twice, kept or used and never called, or called with nobody behind it;
- a call that the other system does not offer, and an offered one that is answered by no process there;
- a fact that is declared one way where it is given, and another way where it is used.

**What follows is worked out and never written.** `pspec tree` draws it, and it is no mistake, whatever it shows:

- **Which processes belong together.** Two do when at least two thirds of who asks for their changes is the same, counted by how
  often: a week counts 52 times a year, a month 12, a quarter 4, a year once, and every few years a third. For each process
  these are shares of a whole; for each change driver the smaller of the two shares counts, and the sum must reach two thirds.
  Processes that belong to the same third one are in one group too.
- **What crosses from one part of a system to another:** the facts, the processes that the other side runs, the change drivers that ask on
  both sides, and what both sides change through an adapter of the same name. Between two systems: the calls, and the change drivers that are known to be the same.

A subsystem with two groups, or a group in two subsystems, is a question to those who divide the system. There can be a good
reason for it.

**What may be missing is asked.** `pspec check` of a system, or of a level above it, shows lines with `to ask:`. The file stays
valid, because only people know the answer:

- a file in the folders of the level that nothing lists;
- a store that is filled and nobody reads, or read and nobody fills;
- something that can be undone, and that no process ends;
- adapters, as long as no file says who is behind them;
- one name for a change driver in two systems.

No question is no proof that nothing is missing. One process that ends something hides another one that does not, and nobody asks
who fills a store for the first time.

## 12. Versions of the language

`ps` in the frontmatter names the version a file is written in, so a new version never breaks an old file. A major version
changes how specs are written. A minor version changes one element incompatibly. A patch is compatible. Something that goes
away is first warned about in a released patch, and refused only in a later minor version. This is the language's own
policy, not semantic versioning.
