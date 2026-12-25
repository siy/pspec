---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Send a reminder

Nobody asks for this. It starts when a book is due and not back.

## Input
- fact: Loan

## Output
- fact: LetterId

## Failures
- LetterNotSent

## Steps

### sendLetter
- does: Letters.remind

## Facts
- Loan: record of id LoanId, lentOn date, dueOn date
- LoanId: value text
- LetterId: value text

## Contract

### Adapter Letters
#### remind
- takes: Loan
- gives: LetterId
- can fail with: LetterNotSent
- effect: changes which letters were sent
- inverse: cannot be undone
- at most once per: Loan.id
