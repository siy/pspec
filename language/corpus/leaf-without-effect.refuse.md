---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Probe

## Facts
- SeatLocation: value text
- SeatHold: handle

## Contract
### Adapter ReservationStore
#### claim
- takes: SeatLocation
- gives: SeatHold
- can fail with: SeatUnavailable
