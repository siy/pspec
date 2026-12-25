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

## Steps

### hold
- does: Seats.hold

### sell
- does: Seats.sell

## Undo
- inverse: cannot be undone

## Facts
- SeatId: value text
- SeatHold: reference, the seat, kept for this customer
- TicketId: reference, the ticket that was sold

## Contract

### Adapter Seats
#### hold
- takes: SeatId
- gives: SeatHold
- can fail with: SeatTaken
- effect: changes which seats are held
- inverse: release
#### release
- takes: SeatHold
- can fail with: none
- effect: changes which seats are held
#### sell
- takes: SeatHold
- gives: TicketId
- can fail with: HoldExpired
- effect: changes which seats are sold
- replaces: SeatHold
- inverse: cannot be undone
