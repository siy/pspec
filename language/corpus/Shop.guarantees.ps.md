---
ps: 1.0-pre.1
kind: guarantees
state: final
origin: authored
confirmed-by: nobody, design example
---
# Shop

The promises of the shop's shared stores, stated once for every process that uses them. A spec names this file in
its frontmatter (`guarantees: Shop`) and lists the entries it relies on under `relies on:` in its Contract.

## Facts
- CustomerId: value text
- EligibleCustomer: reference, the customer may buy this ticket
  The customer, confirmed to be allowed to buy.
- EventId: value text
- HoldId: value text
- IssuedTicket: record of id TicketId
- PaymentAuthorization: record of receipt ReceiptId
- ReceiptId: value text
- SeatConfirmation: reference, the seat is taken for good
- SeatHold: record of id HoldId, event EventId, seat SeatLocation
- SeatLocation: record of section text, row text, number whole number
- SellingEvent: record of id EventId, startsAt date and time in SellingEvent.venueZone, venueZone zone, capacity whole number
  The event, confirmed to be on sale.
- TicketId: value text

## Contract

### Adapter CustomerDirectory
#### eligible
- takes: CustomerId
- gives: EligibleCustomer
- can fail with: CustomerIneligible
- effect: none

### Adapter NotificationOutbox
#### record
- takes: EligibleCustomer, IssuedTicket
- can fail with: none
- effect: changes the messages that wait to be sent
- inverse: cannot be undone

### Adapter ReservationStore
#### claim
- takes: SeatLocation, SellingEvent, EligibleCustomer
- gives: SeatHold
- can fail with: SeatUnavailable, SeatOutsideVenue
- effect: changes which seats are held
- inverse: release

It gives SeatHold with event from SellingEvent.id and seat from SeatLocation. The store knows which seats exist, and refuses any
other with SeatOutsideVenue.
#### confirm
- takes: SeatHold, PaymentAuthorization
- gives: SeatConfirmation
- can fail with: ConcurrentBooking
- effect: changes which seats are sold
- inverse: unconfirm
- replaces: SeatHold

A hold can expire while the payment runs; the seat may then be gone, and confirming fails with ConcurrentBooking.
#### release
- takes: SeatHold
- can fail with: none
- effect: changes which seats are held
- replaces: SeatHold
#### unconfirm
- takes: SeatConfirmation
- gives: SeatHold
- can fail with: none
- effect: changes which seats are sold
- restores: SeatHold

## Entries

### NotificationRetryDelivery
- operations: NotificationOutbox.record
- guarantee: Every recorded message is sent to the customer at least once within 24 hours of recording while the notifier accepts messages; duplicates are possible.
- mechanism: The outbox row is durable before record returns; a retry worker resends until the notifier acknowledges, then deletes the row.

#### Under failure
- process crash: A message recorded before the crash stays in the outbox and is sent after restart.
- node loss: Recording waits until the outbox's node is back; a recorded message is sent once it is back.
- network partition: Recording waits on the minority side; sending waits until the notifier is reachable.
- message loss: An unacknowledged message is sent again.
- message duplication: The customer may receive a message more than once.
- message reordering: Messages may reach the customer in any order.
- clock skew: The 24 hours are measured on the worker's clock.
- storage unavailable: Recording waits, and nothing is sent until the storage is back.

### SeatStoreLimits
- operations: ReservationStore.claim, ReservationStore.confirm, ReservationStore.release, ReservationStore.unconfirm
- guarantee: Per event, at most one SeatHold is in place per seat. A claim of a held or sold seat fails with SeatUnavailable.
- mechanism: A uniqueness constraint on (event, seat) over holds and sales in the store, written by the single leader of that event's partition.

#### SeatHeldOnce
- for: SeatHold in place grouped by SeatHold.event, SeatHold.seat
- must hold: `count of SeatHold <= 1`

#### Under failure
- process crash: A hold written before the crash stays in place.
- node loss: Claims fail and unconfirms wait until the partition has a leader.
- network partition: Claims fail and unconfirms wait until the partition has a leader.
- message loss: A claim whose answer was lost is looked up by seat.
- message duplication: A repeated claim fails with SeatUnavailable.
- message reordering: does not apply: one leader orders every write of an event.
- clock skew: does not apply: no write of the store reads a clock.
- storage unavailable: Claims fail and unconfirms wait until the storage is back.
