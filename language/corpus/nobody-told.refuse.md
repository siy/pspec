---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Lend a book

A member borrows a book at the desk. When the loan cannot be recorded, the deposit goes back; that can fail too, and nothing
says who hears of it.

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
- LoanNotRecorded

## Facts
- RequestedAt: value date and time in UTC
- MemberId: value text
- Title: value text
- CopyHold: handle
- Deposit: handle
- Loan: handle

## Contract

### Adapter Shelf
#### hold
- takes: Title
- gives: CopyHold
- can fail with: NoCopyLeft
- effect: changes
- inverse: release
- at most once per: MemberId, Title, RequestedAt
#### release
- takes: CopyHold
- can fail with: none
- effect: changes

### Adapter Payments
#### take
- takes: MemberId
- gives: Deposit
- can fail with: DepositDeclined
- effect: changes
- inverse: return
- at most once per: MemberId, Title, RequestedAt
#### return
- takes: Deposit
- can fail with: DepositNotReturned
- effect: changes

### Adapter Loans
#### record
- takes: MemberId, CopyHold, Deposit
- gives: Loan
- can fail with: LoanNotRecorded
- effect: changes
- inverse: cannot be undone
- at most once per: MemberId, Title, RequestedAt

## Steps

### holdCopy
- does: Shelf.hold

### takeDeposit
- does: Payments.take
- needs: CopyHold

### recordLoan
- does: Loans.record
