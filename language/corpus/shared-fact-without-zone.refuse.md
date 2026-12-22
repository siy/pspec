---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
guarantees: Shop
---
# Probe

## Invariants

### NoSundayEvent
- must hold: `weekday of SellingEvent.startsAt != sunday`
