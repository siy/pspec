---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Return a book

The fee is worked out when the book comes back. Nothing has to happen for it while the book is out.

## Trigger
- gives: ReturnedAt

## Input
- fact: Loan
- condition: choice, required else ConditionMissing becomes Condition

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Returned
- receipt: Receipt
- condition: Condition

## Failures
- InvalidInput: carries problems

## Steps

### workOutFee
- does: LateFee

### closeLoan
- does: Loans.close

## Facts
- ReturnedAt: value date and time in UTC
- Condition: choice of good, bad
  - good: the next reader can have it
  - bad: it must be repaired first
- Loan: record of id LoanId, lentOn date, dueOn date
- LoanId: value text
- DaysLate: value whole number
- Fee: value amount in EUR
- Receipt: reference, says that the book is back and what is owed

## Named values
- LibraryZone: zone, configured
- PerDay: 0.50 EUR

## Rules

### LateFee
- kind: formulas
- DaysLate: `max(0, days between Loan.dueOn and day of ReturnedAt in LibraryZone)`, exact
- Fee: `PerDay * DaysLate`, exact

## Contract

### Adapter Loans
#### close
- takes: Loan, Condition, Fee
- gives: Receipt
- can fail with: none
- effect: changes the list of loans, and what the member owes
- inverse: cannot be undone
- at most once per: Loan.id
