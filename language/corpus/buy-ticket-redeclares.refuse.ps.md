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
- NotificationNotSent
- VoidNotConfirmed

## Steps
### checkEventSelling
- does: EventCatalog.selling

### checkCustomerEligibility
- does: CustomerDirectory.eligible

### reserveSeat
- does: ReservationStore.claim
- needs: EventNotStarted, SeatWithinVenue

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
- CustomerId: value text
- EventId: value text
- SeatLocation: record of section text, row text, number whole number
- SellingEvent: record of id EventId, startsAt date and time in SellingEvent.venueZone, venueZone zone, capacity whole number
  The event, confirmed to be on sale.
- EligibleCustomer: reference, the customer may buy this ticket
  The customer, confirmed to be allowed to buy.
- SeatHold: record of id HoldId, event EventId, seat SeatLocation
- PaymentAuthorization: record of receipt ReceiptId
- SeatConfirmation: reference, the seat is taken for good
- LoyaltyAward: reference, the points given for this ticket
- IssuedTicket: record of id TicketId
- HoldId: value text
- ReceiptId: value text
- TicketId: value text

## Contract
- reconciliation: ReconciliationLog.record
- relies on: NotificationRetryDelivery, SeatStoreLimits

### Adapter EventCatalog
#### selling
- takes: EventId
- gives: SellingEvent
- can fail with: EventNotSelling
- effect: none

### Adapter CustomerDirectory
#### eligible
- takes: CustomerId
- gives: EligibleCustomer
- can fail with: CustomerIneligible
- effect: none

### Adapter ReservationStore
#### claim
- takes: SeatLocation, SellingEvent, EligibleCustomer
- gives: SeatHold
- can fail with: SeatUnavailable
- effect: changes which seats are held
- inverse: release
#### confirm
- takes: SeatHold, PaymentAuthorization
- gives: SeatConfirmation
- can fail with: ConcurrentBooking
- effect: changes which seats are sold
- inverse: unconfirm
- replaces: SeatHold
#### release
- takes: SeatHold
- can fail with: none
- effect: changes which seats are held
#### unconfirm
- takes: SeatConfirmation
- gives: SeatHold
- can fail with: none
- effect: changes which seats are sold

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

### Adapter NotificationOutbox
#### record
- takes: EligibleCustomer, IssuedTicket
- can fail with: none
- effect: changes the messages that wait to be sent
- inverse: cannot be undone
- at most once per: IssuedTicket

### Adapter ReconciliationLog
#### record
- takes: Unfinished
- can fail with: none
- effect: changes the list of what a person has to finish

## Adapter guarantees
### a held and paid seat can always be confirmed
- after: ReservationStore.claim, PaymentProvider.authorize
- calling: ReservationStore.confirm
- with the same: SeatHold, PaymentAuthorization
- must: succeed

## Invariants
### EventNotStarted
- must hold: `RequestedAt < SellingEvent.startsAt`
- else: fails with EventAlreadyStarted

No ticket is sold for an event that has started.

### SeatWithinVenue
- must hold: `SeatLocation.number <= SellingEvent.capacity`
- else: fails with SeatOutsideVenue
