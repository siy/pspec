---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
guarantees: Travel
---
# Book trip

A seat is held, the money is taken, and the ticket is issued. Taking the money has a specification of its own, which
other processes use too.

## Trigger
- started by: request

## Input
- traveller: text, required, not empty else TravellerMissing becomes TravellerId
- price: amount in EUR, required, at least 0.01 EUR else PriceNotPositive becomes TripPrice
- flight: text, required, not empty else FlightMissing becomes FlightId

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Trip
- ticket: Ticket.id
- receipt: Payment.receipt

## Failures
- InvalidInput: carries problems
- FlightFull
- PaymentDeclined
- TravellerSuspected
- CaptureFailed
- TicketNotIssued

## Facts
- FlightId: value text
- SeatHold: handle
- Ticket: record of id TicketId
- TicketId: value text

## Named values
- EUR: currency, smallest amount 0.01

## Contract
- reconciliation: ReconciliationLog.record
- relies on: Payments

### Adapter Airline
#### hold
- takes: FlightId, TravellerId
- gives: SeatHold
- can fail with: FlightFull
- effect: changes
- inverse: release
#### issue
- takes: SeatHold, Payment
- gives: Ticket
- can fail with: TicketNotIssued
- effect: changes
- inverse: cannot be undone
#### release
- takes: SeatHold
- can fail with: none
- effect: changes

### Adapter ReconciliationLog
#### record
- takes: Unfinished
- can fail with: none
- effect: changes

## Steps

### holdSeat
- does: Airline.hold

### takePayment
- does: take-payment
- needs: SeatHold

### issueTicket
- does: Airline.issue
