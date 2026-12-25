---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Lend a book

A member borrows a book at the desk. The library sets one copy aside, takes the deposit and hands the copy over.

## Trigger
- gives: RequestedAt

## Input
- member: text, required else MemberMissing becomes MemberId
- title: text, required else TitleMissing becomes Title

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Loan

## Failures
- InvalidInput: carries problems
- NoCopyLeft
- DepositDeclined

## Steps

### holdCopy
- does: Shelf.hold

### takeDeposit
- does: Payments.take
- needs: CopyHold

### recordLoan
- does: Loans.record

## Facts
- RequestedAt: value date and time in UTC
- MemberId: value text
- Title: value text
- CopyHold: reference, one copy, set aside for this loan
- Deposit: reference, the deposit that was taken for this loan
- Loan: record of id LoanId, lentOn date, dueOn date
- LoanId: value text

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

## Invariants

### TwoWeeks
- must hold: `Loan.dueOn = Loan.lentOn + 14 days`
