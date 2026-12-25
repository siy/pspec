---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
guarantees: Shop
---
# Buy ticket

A customer buys a ticket for one seat at an event. The seat is held first, then the payment is authorized, then the
seat is confirmed, loyalty points are awarded and the ticket is issued.

## Trigger
- started by: request
- gives: RequestedAt

## Input
- customer: text, required, not empty else CustomerMissing becomes CustomerId
- event: text, required, not empty else EventMissing becomes EventId
- section: text, required, not empty else SectionMissing becomes SeatLocation.section
- row: text, required, not empty else RowMissing becomes SeatLocation.row
- number: whole number, required else SeatNumberMissing, at least 1 else SeatNumberNotPositive becomes SeatLocation.number

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Purchase
- ticket: IssuedTicket.id
- seat: SeatLocation
- eventStartsAt: SellingEvent.startsAt
- receipt: PaymentAuthorization.receipt

## Failures
- InvalidInput: carries problems
- EventNotSelling: carries closure text, from the adapter
- EventAlreadyStarted
- SeatOutsideVenue
- CustomerIneligible: carries restriction text, from the adapter
- SeatUnavailable
- PaymentDeclined: carries reason text, from the adapter
- PaymentProviderUnavailable: carries category text, from the adapter
- ConcurrentBooking
- LoyaltyUnavailable
- TicketNotIssued

## Steps
A step without an `if it fails` line fails the process when it fails. The changes already made are then undone, the
latest first, each by its `inverse`. Once a change that cannot be undone is in place, nothing more is undone: what was done is
recorded for a person to finish.

### checkEventSelling
- does: EventCatalog.selling

### checkCustomerEligibility
- does: CustomerDirectory.eligible

### reserveSeat
- does: ReservationStore.claim
- needs: EventNotStarted

### authorizePayment
- does: PaymentProvider.authorize

The seat is held before the payment because this step takes SeatHold: the customer is charged only for a seat that
is already held. Nothing here says "after".

### confirmSeat
- does: ReservationStore.confirm

### awardLoyalty
- does: LoyaltyProgram.award

### issueTicket
- does: TicketIssuer.issue
- needs: LoyaltyAward

A ticket cannot be undone, so the loyalty points, which can still fail, are awarded first.

### notifyCustomer
- does: CustomerNotifier.ticketIssued
- if it fails: try recordNotificationRetry

### recordNotificationRetry
- runs when: as fallback
- does: NotificationOutbox.record

## Facts
- RequestedAt: value date and time in UTC
- LoyaltyAward: reference, the points given for this ticket

The other facts this process uses are declared in `Shop.guarantees.ps.md`.

## Contract
- reconciliation: ReconciliationLog.record
- relies on: NotificationRetryDelivery, SeatStoreLimits

### Adapter EventCatalog
#### selling
- takes: EventId
- gives: SellingEvent
- can fail with: EventNotSelling
- effect: none

### Adapter PaymentProvider
#### authorize
- takes: EligibleCustomer, SeatHold
- gives: PaymentAuthorization
- can fail with: PaymentDeclined, PaymentProviderUnavailable
- effect: changes how much of the customer's money is set aside
- inverse: void
- at most once per: SeatHold
#### void
- takes: PaymentAuthorization
- can fail with: VoidNotConfirmed
- effect: changes how much of the customer's money is set aside

### Adapter LoyaltyProgram
#### award
- takes: EligibleCustomer, SeatConfirmation
- gives: LoyaltyAward
- can fail with: LoyaltyUnavailable
- effect: changes the customer's points
- inverse: revoke
- at most once per: SeatConfirmation
#### revoke
- takes: LoyaltyAward
- can fail with: none
- effect: changes the customer's points

### Adapter TicketIssuer
#### issue
- takes: SeatConfirmation
- gives: IssuedTicket
- can fail with: TicketNotIssued
- effect: changes which tickets are issued
- inverse: cannot be undone
- at most once per: SeatConfirmation

### Adapter CustomerNotifier
#### ticketIssued
- takes: EligibleCustomer, IssuedTicket
- can fail with: NotificationNotSent
- effect: changes what the customer was told
- inverse: cannot be undone
- at most once per: IssuedTicket

### Adapter ReconciliationLog
#### record
- takes: Unfinished
- can fail with: none
- effect: changes the list of what a person has to finish

## Invariants
### EventNotStarted
- must hold: `RequestedAt < SellingEvent.startsAt`
- else: fails with EventAlreadyStarted

No ticket is sold for an event that has started.
