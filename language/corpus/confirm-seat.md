---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Confirm seat

A seat is held and then sold. The hold is used up by the sale, but whoever runs this still learns its number.

## Input
- fact: SeatId

## Output
- fact: SeatHold
- ticket: TicketId

## Failures
- SeatTaken
- HoldExpired

## Facts
- SeatId: value text
- SeatHold: handle
- TicketId: handle

## Contract

### Adapter Seats
#### hold
- takes: SeatId
- gives: SeatHold
- can fail with: SeatTaken
- effect: changes
- inverse: release
#### release
- takes: SeatHold
- can fail with: none
- effect: changes
#### sell
- takes: SeatHold
- gives: TicketId
- can fail with: HoldExpired
- effect: changes
- replaces: SeatHold
- inverse: cannot be undone

## Steps

### hold
- does: Seats.hold

### sell
- does: Seats.sell

## Undo
- inverse: cannot be undone
