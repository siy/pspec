---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Probe

## Facts
- DueOn: value date
- Return: record of id ReturnId,
  returnedAt date and time in UTC

## Invariants

### InTime
- must hold: `days between DueOn and Return.returnedAt <= 14`
