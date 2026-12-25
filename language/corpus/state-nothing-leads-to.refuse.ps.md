---
ps: 1.0-pre.1
kind: workflow
state: final
origin: authored
---
# A copy of a book, with a state that nothing leads to

A copy can be lost, but no process says so.

## States
- available
- lent
- overdue
- damaged
- lost

## Transitions
- lend-book: available to lent
- send-reminder: lent to overdue, after Loan.dueOn in LibraryZone
- return-book: lent to available, when Returned.condition is good
- return-book: lent to damaged, when Returned.condition is bad
- return-book: overdue to available, when Returned.condition is good
- return-book: overdue to damaged, when Returned.condition is bad
- repair-copy: damaged to available

## Named values
- LibraryZone: zone, configured
