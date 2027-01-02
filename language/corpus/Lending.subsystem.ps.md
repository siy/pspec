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
- copies on the shelf: Shelf
- loans: Loans
- boxes for classes: Desk
- unfinished work: FrontDesk, read by the desk team
