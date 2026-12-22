---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Probe

## Facts
- OrderedAt: value date and time in UTC

## Invariants

### NoSundayOrder
- must hold: `weekday of OrderedAt != sunday`
