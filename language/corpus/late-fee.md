---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Charge late fee

The fee for a book that came back late. Every rounding mode, `days between`, a date plus a number of days, and a version chosen by a wrapped record's date.

## Input
- fact: ReturnedAt
- fact: Loan

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: LateFee

## Failures
- InvalidInput: carries problems

## Facts
- ReturnedAt: value date and time in UTC
- Loan: record of id LoanId, amount amount in EUR,
  dueOn date, startedAt date and time in UTC
- LateFee: record of lateBy whole number, daily amount in EUR, fee amount in EUR, tax amount in EUR, shown amount in EUR
- FeeRate: record of rate rate

## Named values
- LibraryZone: zone, configured

## Rules

### LateFee
- kind: formulas
- gives: LateFee
- lateBy: `days between Loan.dueOn and day of ReturnedAt in LibraryZone`, exact
- daily: `Loan.amount * 0.1%`, rounded half even to 0.01
- fee: `daily * lateBy`, rounded down to 0.01
- tax: `fee * 20%`, rounded up to 0.01
- shown: `fee + tax`, rounded half up to 1

### FeeRate
- kind: exclusive table
- gives: FeeRate
- chosen by: Loan.dueOn

#### valid 2026-01-01 to further notice
| # | Loan.amount | rate |
|---|-------------|------|
| 1 | any         | 5%   |

## Invariants

### ReturnedInTime
- must hold: `day of ReturnedAt in LibraryZone <= Loan.dueOn + 14 days`
- else: problem LostNotLate

## Steps

### findRate
- does: FeeRate

### workOutFee
- does: LateFee
