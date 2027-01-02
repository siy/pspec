---
ps: 1.0-pre.1
kind: system
state: final
origin: authored
confirmed-by: nobody, design example
---
# The library

Who asks for changes was counted over two years, from the list of changes that the library keeps.

## Parts
- Lending
- Letters
- Workshop

## Uses
- Payments, from outside

## Change drivers

### DeskTeam
- decides: how a member borrows a book and brings it back
- is: ours
- told by: head of the desk, 2026-12-01
- asks for:
  - lend-book: quarterly
  - return-book: quarterly

### SchoolService
- decides: what a class can borrow
- is: ours
- told by: the librarian for schools, 2026-12-01
- asks for:
  - lend-class-set: quarterly

### MemberService
- decides: what members hear from the library, and when
- is: ours
- told by: head of member service, 2026-12-02
- asks for:
  - send-reminder: quarterly

### Bookbinder
- decides: which damage is repaired, and how
- is: negotiable
- told by: the contract with the bindery
- asks for:
  - repair-copy: yearly

### TownCouncil
- decides: fees and deposits
- is: followed
- told by: its decisions since 2020
- asks for:
  - lend-book: every few years
  - return-book: every few years
  - send-reminder: every few years
