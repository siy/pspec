---
ps: 1.0-pre.1
kind: workflow
state: final
---
# A copy of a book, from nobody knows where

What happens to one copy, from one reader to the next. A member who forgets the book hears of it on the day after it was due.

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
- return-book: overdue to available, when Returned.condition is good
- return-book: overdue to damaged, when Returned.condition is bad
- repair-copy: damaged to available

## Named values
- LibraryZone: zone, configured
