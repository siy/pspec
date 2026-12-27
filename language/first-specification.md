# Your first specification

This guide writes one small specification from an empty file to the end. A library lends books: a member asks for a
title, the library sets a copy aside, takes a deposit and records the loan.

You do not have to know the language first. Write what you know, run `pspec check`, and it asks for what is missing.
Every answer of the tool on this page is a real one.

## 1. A draft

Make a file `lend-book.ps.md`:

```
---
ps: 1.0-pre.1
kind: use case
state: draft
origin: authored
---
# Lend a book

A member borrows a book at the desk. The library sets one copy aside, takes the deposit and hands the copy over.
```

The lines at the top say what kind of file this is. `state: draft` means that questions may be open. The text under the
title is for people; no tool reads it.

```
$ pspec check lend-book.ps.md
lend-book.ps.md: draft, open questions: 1
  lend-book.ps.md:3: PS136 nothing says what the process does; write its steps under `## Steps`
```

## 2. What is done

Write the steps, each with a name and what it does. `Shelf.hold` means: the shelf holds a copy. A system or a person
that does something for the process, like the shelf, is called an adapter.

```
## Steps

### holdCopy
- does: Shelf.hold

### takeDeposit
- does: Payments.take

### recordLoan
- does: Loans.record
```

```
$ pspec check lend-book.ps.md
lend-book.ps.md: draft, open questions: 3
  lend-book.ps.md:13: PS202 step holdCopy does Shelf.hold, which is neither a call nor a rule of this specification
  lend-book.ps.md:16: PS202 step takeDeposit does Payments.take, which is neither a call nor a rule of this specification
  lend-book.ps.md:19: PS202 step recordLoan does Loans.record, which is neither a call nor a rule of this specification
```

## 3. What each step takes and gives

Now say what the three calls take and give. These are facts: what the process knows, such as the title that was asked
for or the copy that is set aside.

```
## Contract

### Adapter Shelf
#### hold
- takes: Title
- gives: CopyHold

### Adapter Payments
#### take
- takes: MemberId
- gives: Deposit

### Adapter Loans
#### record
- takes: MemberId, CopyHold, Deposit
- gives: Loan
```

```
$ pspec check lend-book.ps.md
lend-book.ps.md: draft, open questions: 14
  lend-book.ps.md:13: PS203 step holdCopy uses Title, which nothing gives: no input, trigger, named value or step
  lend-book.ps.md:16: PS203 step takeDeposit uses MemberId, which nothing gives: no input, trigger, named value or step
  lend-book.ps.md:19: PS203 step recordLoan uses MemberId, which nothing gives: no input, trigger, named value or step
  lend-book.ps.md:25: PS107 Shelf.hold does not say `effect` (`none` is an answer)
  lend-book.ps.md:25: PS107 Shelf.hold does not say `can fail with` (`none` is an answer)
  lend-book.ps.md:26: PS114 Title is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:27: PS114 CopyHold is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:30: PS107 Payments.take does not say `effect` (`none` is an answer)
  lend-book.ps.md:30: PS107 Payments.take does not say `can fail with` (`none` is an answer)
  lend-book.ps.md:31: PS114 MemberId is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:32: PS114 Deposit is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:35: PS107 Loans.record does not say `effect` (`none` is an answer)
  lend-book.ps.md:35: PS107 Loans.record does not say `can fail with` (`none` is an answer)
  lend-book.ps.md:37: PS114 Loan is used here and declared nowhere; say what it is under `## Facts`
```

That is a long list, and it has three kinds of questions: what a call changes and how it can fail (PS107), what a fact
is (PS114), and where it comes from (PS203). Take them one after another.

## 4. What can go wrong

For each call, three things have to be said:

- `can fail with`: the failures it reports, or `none`;
- `effect`: `changes` and what is different outside the process afterwards, otherwise `none`;
- `inverse`: for a change, the call that undoes it, or `cannot be undone`.

This is where most of the thinking happens. What if the deposit is declined and a copy is already set aside? It must go
back to the shelf, so the shelf needs a call for that. `at most once per` says which facts make two calls the same call,
so that trying again takes no second deposit.

```
## Contract

### Adapter Shelf
#### hold
- takes: Title
- gives: CopyHold
- can fail with: NoCopyLeft
- effect: changes the copies on the shelf
- inverse: release
- at most once per: MemberId, Title, RequestedAt
#### release
- takes: CopyHold
- can fail with: none
- effect: changes the copies on the shelf

### Adapter Payments
#### take
- takes: MemberId
- gives: Deposit
- can fail with: DepositDeclined
- effect: changes who has the deposit
- inverse: return
- at most once per: MemberId, Title, RequestedAt
#### return
- takes: Deposit
- can fail with: none
- effect: changes who has the deposit

### Adapter Loans
#### record
- takes: MemberId, CopyHold, Deposit
- gives: Loan
- can fail with: none
- effect: changes the list of loans
- inverse: cannot be undone
- at most once per: MemberId, Title, RequestedAt
```

```
$ pspec check lend-book.ps.md
lend-book.ps.md: draft, open questions: 9
  lend-book.ps.md:13: PS203 step holdCopy uses Title, which nothing gives: no input, trigger, named value or step
  lend-book.ps.md:16: PS203 step takeDeposit uses MemberId, which nothing gives: no input, trigger, named value or step
  lend-book.ps.md:19: PS203 step recordLoan uses MemberId, which nothing gives: no input, trigger, named value or step
  lend-book.ps.md:26: PS114 Title is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:27: PS114 CopyHold is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:31: PS114 MemberId is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:31: PS114 RequestedAt is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:40: PS114 Deposit is used here and declared nowhere; say what it is under `## Facts`
  lend-book.ps.md:53: PS114 Loan is used here and declared nowhere; say what it is under `## Facts`
```

## 5. Where facts come from

The title and the member come in with the request, and the time of the request comes with the trigger. Then each fact
gets a type. What is known about the loan are fields. A `reference` stands for something that nobody looks inside; having
it is what counts, and a few words say what it is.

Sections have a fixed order, so that every file reads the same way. `## Trigger` and `## Input` go before `## Steps`, and
`## Facts` goes between `## Steps` and `## Contract`:

```
## Trigger
- gives: RequestedAt

## Input
- member: text, required else MemberMissing becomes MemberId
- title: text, required else TitleMissing becomes Title

## Facts
- RequestedAt: value date and time in UTC
- MemberId: value text
- Title: value text
- CopyHold: reference, one copy, set aside for this loan
- Deposit: reference, the deposit that was taken for this loan
- Loan: record of id LoanId, lentOn date, dueOn date
- LoanId: value text
```

A book is due after two weeks. That holds for every loan, so it is an invariant. It goes to the end of the file:

```
## Invariants

### TwoWeeks
- must hold: `Loan.dueOn = Loan.lentOn + 14 days`
```

```
$ pspec check lend-book.ps.md
lend-book.ps.md: draft, open questions: 2
  lend-book.ps.md:1: PS110 Failures leaves out DepositDeclined, NoCopyLeft, which the caller can get
  lend-book.ps.md:15: PS109 a request with a problem is refused; how does the caller hear of it? Write `- fails with: <Failure>` and `- problems reported: all of them` under `## On invalid input`
```

## 6. What the caller gets

Say how a wrong request is answered, and list everything that can go wrong. The tool compares that list with the steps,
so it can be neither too short nor too long. Say also what comes out. The tool does not ask for that, as some processes
give nothing back. All three sections go between `## Input` and `## Steps`:

```
## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Loan

## Failures
- InvalidInput: carries problems
- NoCopyLeft
- DepositDeclined
```

```
$ pspec check lend-book.ps.md
lend-book.ps.md: draft, open questions: 0
```

No question is open. Look at what you have written:

```
$ pspec tree lend-book.ps.md
Lend a book  (draft)
├─ check the input: member, title                     ✗ InvalidInput
├─ at the same time:
│  ├─ hold copy ───────────────────────────────────┐  ✗ NoCopyLeft
│  │  └─ when it fails, undo take deposit if done  │
│  └─ take deposit ────────────────────────────────┤  ✗ DepositDeclined
│     └─ when it fails, undo hold copy if done     │
│                                                  └─ gives copy hold, deposit
├─ record loan  (cannot be undone)
└─ result: loan
```

You wrote neither the order nor the undo. Both follow from what the steps take, give and change.

## 7. Read the tree

The tree shows something that nobody decided: a copy is set aside and the deposit is taken *at the same time*. Neither
step needs what the other gives, so nothing orders them. The library does not want to take money before it has a copy.
Say that the deposit waits for the copy:

```
## Steps

### holdCopy
- does: Shelf.hold

### takeDeposit
- does: Payments.take
- needs: CopyHold

### recordLoan
- does: Loans.record
```

```
$ pspec tree lend-book.ps.md
Lend a book  (draft)
├─ check the input: member, title  ✗ InvalidInput
├─ hold copy                       ✗ NoCopyLeft
├─ take deposit                    ✗ DepositDeclined
│  └─ when it fails, undo hold copy
├─ record loan  (cannot be undone)
└─ result: loan
```

Now a member whose title is not there is never asked for a deposit. Looking for such surprises is what the tree is for:
read it aloud to somebody who knows the business, and ask about every line.

## 8. Final

When nothing is open and the tree is right, change one line at the top:

```
state: final
```

```
$ pspec check lend-book.ps.md
lend-book.ps.md: valid
```

A final file with an open question is refused. The finished file is [lend a book](corpus/lend-book.ps.md).

## What next

- The same for each item of a list, tables and totals: [the second guide](lists-and-totals.md).
- A step can run only under a condition, and another can be tried when one fails: [send a parcel](corpus/send-parcel.ps.md),
  [buy a ticket](corpus/buy-ticket.ps.md).
- Prices and decisions belong in tables: [rent a bike](corpus/rent-bike.ps.md).
- One specification can run another: [book a trip](corpus/book-trip.ps.md).
- Everything else is in [the language](language.md).
