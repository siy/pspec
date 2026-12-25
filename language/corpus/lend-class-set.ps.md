---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Lend a class set

A teacher borrows several books at once. The library sets a copy of each aside, packs the rare ones in a box, takes one
deposit for all of them and records the loan.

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
- NoBoxLeft
- DepositDeclined
- LoanNotRecorded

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

## Facts
- RequestedAt: value date and time in UTC
- TeacherId: value text
- BookRequests: list of BookRequest
- BookRequest: record of title text, kind BookKind
- BookKind: choice of ordinary, rare
- CopyHolds: list of CopyHold
- CopyHold: reference, one copy, set aside for this loan
- ClassLoan: reference, the record of what the class has borrowed
- Box: reference, the box with one rare copy
- BookDeposits: list of BookDeposit
- BookDeposit: record of amount amount in EUR
- DepositTotal: record of amount amount in EUR
- Deposit: reference, the deposit that was taken for this loan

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

## Contract
- reconciliation: FrontDesk.report

### Adapter Shelf
#### hold
- takes: BookRequest
- gives: CopyHold
- can fail with: NoCopyLeft
- effect: changes the copies on the shelf
- inverse: release
- at most once per: TeacherId, BookRequest.title, RequestedAt
#### release
- takes: CopyHold
- can fail with: none
- effect: changes the copies on the shelf

### Adapter Loans
#### record
- takes: TeacherId, CopyHolds, Deposit
- can do without: Deposit
- gives: ClassLoan
- can fail with: LoanNotRecorded
- effect: changes the list of loans
- inverse: cannot be undone
- at most once per: TeacherId, RequestedAt

### Adapter Desk
#### pack
- takes: CopyHold
- gives: Box
- can fail with: NoBoxLeft
- effect: changes which copies are in a box
- inverse: unpack
#### unpack
- takes: Box
- can fail with: none
- effect: changes which copies are in a box

### Adapter Payments
#### take
- takes: TeacherId, DepositTotal
- gives: Deposit
- can fail with: DepositDeclined
- effect: changes who has the deposit
- inverse: return
- at most once per: TeacherId, RequestedAt
#### return
- takes: Deposit
- can fail with: DepositNotReturned
- effect: changes who has the deposit

### Adapter FrontDesk
#### report
- takes: Unfinished
- can fail with: none
- effect: changes the list of what a person has to finish
