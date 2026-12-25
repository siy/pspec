# Lists, conditions and totals

This guide goes on where [your first specification](first-specification.md) ends. A teacher borrows several books for a
class: each copy is set aside, rare books are packed in a box, and one deposit is taken for all of them.

As before, every answer of the tool on this page is a real one. Three dots in a section mean that what stood there stays.

## 1. The same for each item

The request brings a list. `### Each BookRequest of books` says what every item of it holds, and the facts say that
`BookRequests` is a list of `BookRequest`.

```
---
ps: 1.0-pre.1
kind: use case
state: draft
origin: authored
---
# Lend a class set

A teacher borrows several books at once. The library sets a copy of each aside, packs the rare ones in a box, takes one
deposit for all of them and records the loan.
```

```
## Trigger
- gives: RequestedAt

## Input
- teacher: text, required else TeacherMissing becomes TeacherId
- books: list, required, at least one else BooksMissing becomes BookRequests

### Each BookRequest of books
- title: text, required else TitleMissing becomes BookRequest.title
- kind: choice, required else KindUnknown becomes BookRequest.kind

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: ClassLoan
- copies: CopyHolds

## Failures
- InvalidInput: carries problems
- NoCopyLeft
- LoanNotRecorded

## Facts
- RequestedAt: value date and time in UTC
- TeacherId: value text
- BookRequests: list of BookRequest
- BookRequest: record of title text, kind BookKind
- BookKind: choice of ordinary, rare
- CopyHolds: list of CopyHold
- CopyHold: handle
- ClassLoan: handle

## Contract

### Adapter Shelf
#### hold
- takes: BookRequest
- gives: CopyHold
- can fail with: NoCopyLeft
- effect: changes
- inverse: release
- at most once per: TeacherId, BookRequest.title, RequestedAt
#### release
- takes: CopyHold
- can fail with: none
- effect: changes

### Adapter Loans
#### record
- takes: TeacherId, CopyHolds
- gives: ClassLoan
- can fail with: LoanNotRecorded
- effect: changes
- inverse: cannot be undone
- at most once per: TeacherId, RequestedAt
```

The step stands under a heading that says for what it is done. Each run gives one `CopyHold`, and together they are the
list `CopyHolds`:

```
## Steps

### For each BookRequest of BookRequests, collected as CopyHolds
#### holdCopy
- does: Shelf.hold

### recordLoan
- does: Loans.record
```

```
$ pspec tree lend-class-set.md
Lend a class set  (draft)
├─ check the input: teacher, books  ✗ InvalidInput
│  └─ each book request: title, kind
├─ for each book request
│  └─ hold copy                     ✗ NoCopyLeft
│     └─ when it fails, undo for each book request from the last (hold
│          copy if done)
├─ record loan  (cannot be undone)  ✗ LoanNotRecorded
│  └─ when it fails, undo for each book request from the last (hold
│       copy)
└─ result: class loan
```

The loan is recorded when all copies are there, because `Loans.record` takes `CopyHolds`, the whole list. And when the third
copy cannot be had, the first two go back. Nobody had to write that.

## 2. For some items only

Rare books travel in a box. That is one more step for each book, with a condition:

```
## Failures
- InvalidInput: carries problems
- NoCopyLeft
- NoBoxLeft
- LoanNotRecorded

## Facts
...
- Box: handle

## Contract
...
### Adapter Desk
#### pack
- takes: CopyHold
- gives: Box
- can fail with: NoBoxLeft
- effect: changes
- inverse: unpack
#### unpack
- takes: Box
- can fail with: none
- effect: changes

## Steps

### For each BookRequest of BookRequests, collected as CopyHolds
#### holdCopy
- does: Shelf.hold
#### packCopy
- runs when: BookRequest.kind is rare
- does: Desk.pack

### recordLoan
- does: Loans.record
```

```
$ pspec tree lend-class-set.md
Lend a class set  (draft)
├─ check the input: teacher, books               ✗ InvalidInput
│  └─ each book request: title, kind
├─ for each book request
│  ├─ hold copy                                  ✗ NoCopyLeft
│  │  └─ when it fails, undo for each book request from the last (pack
│  │       copy if done, hold copy if done)
│  └─ pack copy  (if book request kind is rare)  ✗ NoBoxLeft
│     └─ when it fails, undo for each book request from the last (pack
│          copy if done, hold copy if done)
├─ record loan  (cannot be undone)               ✗ LoanNotRecorded
│  └─ when it fails, undo for each book request from the last (pack copy
│       if done, hold copy)
└─ result: class loan
```

`if done` stands where nobody can know: the other books may have come to any point, and an ordinary one has no box.

## 3. A decision belongs in a table

The deposit depends on the kind of the book. Only a rare one needs a deposit, so write down what the library told you:

```
## Facts
...
- BookDeposits: list of BookDeposit
- BookDeposit: record of amount amount in EUR

## Rules

### DepositPerBook
- kind: exclusive table
- gives: BookDeposit

| # | BookRequest.kind | amount    |
|---|------------------|-----------|
| 1 | rare             | 25.00 EUR |

## Steps

### For each BookRequest of BookRequests, collected as CopyHolds
#### holdCopy
- does: Shelf.hold
#### packCopy
- runs when: BookRequest.kind is rare
- does: Desk.pack

### For each BookRequest of BookRequests, collected as BookDeposits
#### priceBook
- does: DepositPerBook

### recordLoan
- does: Loans.record
```

```
$ pspec check lend-class-set.md
lend-class-set.md: draft, open questions: 1
  lend-class-set.md:56: PS129 no row of DepositPerBook fits when BookRequest.kind is ordinary
```

What was only in somebody's head has to be written: an ordinary book costs nothing. If the library adds a third kind of
book one day, the tool asks the same question again.

```
## Rules

### DepositPerBook
- kind: exclusive table
- gives: BookDeposit

| # | BookRequest.kind | amount    |
|---|------------------|-----------|
| 1 | ordinary         | 0.00 EUR  |
| 2 | rare             | 25.00 EUR |

### DepositForAll
- kind: formulas
- gives: DepositTotal
- amount: `sum of BookDeposits.amount`, exact

#### Examples
| BookDeposits             | amount    |
|--------------------------|-----------|
| (0.00 EUR), (25.00 EUR)  | 25.00 EUR |
| (25.00 EUR), (25.00 EUR) | 50.00 EUR |
```

The second rule adds the deposits up. An example is worked out by the tool: if somebody types `45.00 EUR` in the last
line, the file is refused.

## 4. Not always

One deposit is taken for all books, when all copies are there, and only if there is something to take:

```
## Failures
- InvalidInput: carries problems
- NoCopyLeft
- NoBoxLeft
- DepositDeclined
- LoanNotRecorded

## Facts
...
- DepositTotal: record of amount amount in EUR
- Deposit: handle

## Contract
...
### Adapter Payments
#### take
- takes: TeacherId, DepositTotal
- gives: Deposit
- can fail with: DepositDeclined
- effect: changes
- inverse: return
- at most once per: TeacherId, RequestedAt
#### return
- takes: Deposit
- can fail with: DepositNotReturned
- effect: changes

### Adapter Loans
#### record
- takes: TeacherId, CopyHolds, Deposit
- gives: ClassLoan
- can fail with: LoanNotRecorded
- effect: changes
- inverse: cannot be undone
- at most once per: TeacherId, RequestedAt

## Steps

### For each BookRequest of BookRequests, collected as CopyHolds
#### holdCopy
- does: Shelf.hold
#### packCopy
- runs when: BookRequest.kind is rare
- does: Desk.pack

### For each BookRequest of BookRequests, collected as BookDeposits
#### priceBook
- does: DepositPerBook

### totalDeposit
- does: DepositForAll

### takeDeposit
- runs when: `DepositTotal.amount > 0.00 EUR`
- does: Payments.take
- needs: CopyHolds

### recordLoan
- does: Loans.record
```

```
$ pspec check lend-class-set.md
lend-class-set.md: draft, open questions: 1
  lend-class-set.md:145: PS133 step recordLoan uses Deposit, which no step gives when `DepositTotal.amount > 0.00 EUR` does not hold; let a step give it then too, or run this one only when it is there, or say of Loans.record that it can do without
```

If all books are ordinary, there is no `Deposit`, and the loan is recorded all the same. The call says that it can do without:

```
## Contract
...
### Adapter Loans
#### record
- takes: TeacherId, CopyHolds, Deposit
- can do without: Deposit
- gives: ClassLoan
- can fail with: LoanNotRecorded
- effect: changes
- inverse: cannot be undone
- at most once per: TeacherId, RequestedAt
```

## 5. When undoing fails

```
$ pspec check lend-class-set.md
lend-class-set.md: draft, open questions: 1
  lend-class-set.md:146: PS138 when step recordLoan fails, undoing takeDeposit may fail, and nobody is told; begin `## Contract` with `- reconciliation: <Adapter.call>`, a call that takes `Unfinished` and records it for a person
```

A deposit was taken, the loan cannot be recorded, and giving the deposit back fails too: `DepositNotReturned`. No tool can
repair that. What a specification can do is make sure that somebody hears of it. `Unfinished` is what failed and what is
still in place:

```
## Contract
- reconciliation: FrontDesk.report
...
### Adapter FrontDesk
#### report
- takes: Unfinished
- can fail with: none
- effect: changes
```

```
$ pspec check lend-class-set.md
lend-class-set.md: draft, open questions: 0
```

## 6. Read it once more

```
$ pspec tree lend-class-set.md
Lend a class set  (draft)
├─ check the input: teacher, books                                      ✗ InvalidInput
│  └─ each book request: title, kind
├─ at the same time:
│  ├─ for each book request collected as copy holds ─────────────────┐
│  │  ├─ hold copy                                                   │  ✗ NoCopyLeft
│  │  │  └─ when it fails, undo for each book request from the last  │
│  │  │       (pack copy if done, hold copy if done)                 │
│  │  └─ pack copy  (if book request kind is rare)                   │  ✗ NoBoxLeft
│  │     └─ when it fails, undo for each book request from the last  │
│  │          (pack copy if done, hold copy if done)                 │
│  └─ in this order:                                                 │
│     ├─ for each book request collected as book deposits            │
│     │  └─ price book  (ordinary: 0.00 EUR, rare: 25.00 EUR)        │
│     └─ total deposit  (by rule deposit for all) ───────────────────┤
│                                                                    └─ gives copy holds, deposit total
├─ take deposit  (if DepositTotal.amount > 0.00 EUR)                    ✗ DepositDeclined
│  └─ when it fails, undo for each book request from the last (pack copy
│       if done, hold copy)
├─ record loan  (cannot be undone)                                      ✗ LoanNotRecorded
│  └─ when it fails, undo in this order: take deposit if done (may fail:
│       DepositNotReturned), for each book request from the last (pack
│       copy if done, hold copy)
└─ result: class loan
```

Read it aloud. The copies are set aside while the deposit is worked out, as neither needs the other. The money comes after
both, and what cannot be undone comes last. Then make it final:

```
state: final
```

```
$ pspec check lend-class-set.md
lend-class-set.md: valid
```

The finished file is [lend a class set](corpus/lend-class-set.md).

## What next

- What is done for each item can be used up for each item: [book a group](corpus/book-group.md).
- Tables with several questions, versions and rounding: [issue an invoice](corpus/issue-invoice.md).
- Everything else is in [the language](language.md).
