---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
guarantees: Travel
---
# Book group

A group books one flight. A seat is held for each traveller, one of them pays for all, and each hold is then turned into
a seat. The group flies together or not at all: when one traveller cannot get a seat, nobody keeps one.

## Trigger
- started by: request

## Input
- payer: text, required, not empty else PayerMissing becomes TravellerId
- price: amount in EUR, required, at least 0.01 EUR else PriceNotPositive becomes TripPrice
- flight: text, required, not empty else FlightMissing becomes FlightId
- passengers: list of text, required, at least one else PassengersMissing becomes Passengers

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: GroupTrip
- seats: Seats
- receipt: Payment.receipt

## Failures
- InvalidInput: carries problems
- FlightFull
- PaymentDeclined
- TravellerSuspected
- CaptureFailed
- SeatNotConfirmed
- TicketsNotSent

## Steps

### For each Passenger of Passengers, collected as SeatHolds

#### holdSeat
- does: Airline.hold

### takePayment
- does: take-payment
- needs: SeatHolds

### For each SeatHold of SeatHolds, collected as Seats

#### confirmSeat
- does: Airline.confirm
- needs: Payment

### sendTickets
- does: Mail.sendTickets

Confirming uses up the hold. A seat that is confirmed is cancelled, and one that is not is released.

## Facts
- FlightId: value text
- Passengers: list of Passenger
- Passenger: value text
- SeatHolds: list of SeatHold
- SeatHold: reference, the seat, kept for this customer
- Seats: list of Seat
- Seat: record of number SeatNumber
- SeatNumber: value text
- TicketsSent: reference, the tickets are on their way to the group

## Named values
- EUR: currency, smallest amount 0.01

## Contract
- reconciliation: ReconciliationLog.record
- relies on: Payments

### Adapter Airline
#### hold
- takes: FlightId, Passenger
- gives: SeatHold
- can fail with: FlightFull
- effect: changes which seats are held
- inverse: release
#### release
- takes: SeatHold
- can fail with: none
- effect: changes which seats are held
#### confirm
- takes: SeatHold
- gives: Seat
- can fail with: SeatNotConfirmed
- effect: changes which seats are sold
- inverse: cancel
- replaces: SeatHold
#### cancel
- takes: Seat
- can fail with: none
- effect: changes which seats are sold

### Adapter Mail
#### sendTickets
- takes: TravellerId, Seats
- gives: TicketsSent
- can fail with: TicketsNotSent
- effect: changes which tickets were sent
- inverse: cannot be undone

### Adapter ReconciliationLog
#### record
- takes: Unfinished
- can fail with: none
- effect: changes the list of what a person has to finish
