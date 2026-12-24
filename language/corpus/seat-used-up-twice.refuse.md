---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Move seat

The specification that is run gives the hold of the seat, but has used it up already: the seat is sold. So it cannot be
used up again here.

## Input
- fact: SeatId

## Output
- fact: SeatMove

## Failures
- SeatTaken
- HoldExpired
- NotMoved

## Facts
- SeatId: value text
- SeatHold: handle
- SeatMove: handle

## Contract

### Adapter Seats
#### move
- takes: SeatHold
- gives: SeatMove
- can fail with: NotMoved
- effect: changes
- replaces: SeatHold
- inverse: cannot be undone

## Steps

### confirm
- does: confirm-seat

### move
- does: Seats.move
