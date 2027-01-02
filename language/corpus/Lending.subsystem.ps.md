---
ps: 1.0-pre.1
kind: subsystem
state: final
origin: authored
confirmed-by: nobody, design example
---
# Lending

Everything that happens at the desk, and what becomes of a copy between two readers.

## Parts
- lend-book
- lend-class-set
- return-book
- copy-of-a-book

## Offers

### Loan
- from: lend-book

## Keeps
- copies on the shelf: Shelf, read by the desk team
- loans: Loans, read by the desk team
- boxes for classes: Desk, read by the desk team
- unfinished work: FrontDesk, read by the desk team
