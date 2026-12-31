# Examples

A specification is written once and read many times. To read one, start with its tree, which `pspec tree` draws: what
happens in which order, what can fail (✗), and what is undone then. Nobody writes that; it follows from what each call takes,
gives and changes. The specification itself is where you look up a detail, or change one.

## Start here

### Lend a book

Three steps, one after another. The guide [your first specification](first-specification.md) writes this one.

```
Lend a book
├─ check the input: member, title  ✗ InvalidInput
├─ hold copy                       ✗ NoCopyLeft
├─ take deposit                    ✗ DepositDeclined
│  └─ when it fails, undo hold copy
├─ record loan  (cannot be undone)
└─ result: loan
```

[The specification](corpus/lend-book.ps.md)

### Send a parcel

Two steps at the same time, and one of them only when the sender left a note.

```
Send a parcel
├─ check the input: address, note                 ✗ InvalidInput
├─ at the same time:
│  ├─ print label ─────────────────────────────┐  ✗ PrinterBroken
│  └─ print card  (if driver note is present) ─┤  ✗ PrinterBroken
│                                              └─ gives label, note card
├─ call driver  (cannot be undone)                ✗ NoDriver
└─ result: sent parcel
```

[The specification](corpus/send-parcel.ps.md)

### Ship a gift

Runs the specification above, and tells the person who gets the parcel about the note, if one went out.

```
Ship a gift
├─ check the input: address, note                    ✗ InvalidInput
├─ send  (cannot be undone; see send-parcel)
│  ├─ check the input: address, note                 ✗ InvalidInput
│  ├─ at the same time:
│  │  ├─ print label ─────────────────────────────┐  ✗ PrinterBroken
│  │  └─ print card  (if driver note is present) ─┤  ✗ PrinterBroken
│  │                                              └─ gives label, note card
│  └─ call driver  (cannot be undone)                ✗ NoDriver
├─ tell about note  (if sent parcel note is present)
└─ result: shipped gift
```

[The specification](corpus/ship-gift.ps.md)

### Rent a bike

A price from a table, a deposit that is held first, and a step that cannot be undone.

```
Rent bike
├─ check the input: member, dock    ✗ InvalidInput
├─ find tier                        ✗ UnknownMember
├─ price deposit  (basic: 50.00 EUR, gold: 0.00 EUR)
├─ hold deposit                     ✗ DepositDeclined
├─ unlock bike  (cannot be undone)  ✗ NoBikeAvailable
│  └─ when it fails, undo hold deposit
└─ result: rental
```

[The specification](corpus/rent-bike.ps.md)

### Buy a ticket

A whole process: checks, a payment, an undo that can fail, and something else to try when a message cannot be sent.

```
Buy ticket
├─ check the input: customer, event, section, row, number  ✗ InvalidInput
├─ at the same time:
│  ├─ check event selling ────────┐                        ✗ EventNotSelling
│  └─ check customer eligibility ─┤                        ✗ CustomerIneligible
│                                 └─ gives selling event, eligible customer
├─ reserve seat                                            ✗ SeatUnavailable, SeatOutsideVenue
│  └─ only if: event not started                           ✗ EventAlreadyStarted
├─ authorize payment                                       ✗ PaymentDeclined, PaymentProviderUnavailable
│  └─ when it fails, undo reserve seat
├─ confirm seat                                            ✗ ConcurrentBooking
│  └─ when it fails, undo in this order: authorize payment (may fail:
│       VoidNotConfirmed), reserve seat
├─ award loyalty                                           ✗ LoyaltyUnavailable
│  └─ when it fails, undo in this order: confirm seat, authorize payment
│       (may fail: VoidNotConfirmed), reserve seat
├─ issue ticket  (cannot be undone)                        ✗ TicketNotIssued
│  └─ when it fails, undo in this order: award loyalty, confirm seat,
│       authorize payment (may fail: VoidNotConfirmed), reserve seat
├─ notify customer  (cannot be undone)                     ✗ NotificationNotSent
│  └─ if that fails, instead:
│     └─ record notification retry  (cannot be undone)
└─ result: purchase
```

[The specification](corpus/buy-ticket.ps.md)

### A copy of a book

Not one process but what happens to one copy over time: its states, which result of a process leads to which, and a reminder that
nobody asks for.

```
A copy of a book
├─ available
│  └─ lend book  → lent
├─ lent
│  ├─ after loan due on in library zone: send reminder  → overdue
│  └─ return book
│     ├─ returned condition is good  → available
│     └─ returned condition is bad  → damaged
├─ overdue
│  └─ return book
│     ├─ returned condition is good  → available
│     └─ returned condition is bad  → damaged
└─ damaged
   └─ repair copy  → available
```

[The specification](corpus/copy-of-a-book.ps.md)

## One thing at a time

- [Return a book](corpus/return-book.ps.md) ([tree](corpus/return-book.tree)): a fee for each day after the due date, the deposit back, and a good copy back on the shelf.
- [Lend a class set](corpus/lend-class-set.ps.md) ([tree](corpus/lend-class-set.tree)): a list, a step for some items only, a total. The guide [lists, conditions and totals](lists-and-totals.md) writes it.
- [Book a group](corpus/book-group.ps.md) ([tree](corpus/book-group.tree)): a seat for each traveller, or for nobody.
- [Invite guests](corpus/invite-guests.ps.md) ([tree](corpus/invite-guests.tree)): the same list twice: all rooms first, then the badges.
- [Cancel a class](corpus/cancel-class.ps.md) ([tree](corpus/cancel-class.tree)): refunds for everybody, a way out when payments are down, and messages that cannot be taken back.
- [Pay an order](corpus/pay-on-credit.ps.md) ([tree](corpus/pay-on-credit.tree)): an invoice when the payment provider is down, but not when the card is declined.
- [Book a trip](corpus/book-trip.ps.md) ([tree](corpus/book-trip.tree)): one step runs another specification, [take payment](corpus/take-payment.ps.md), which [refund payment](corpus/refund-payment.ps.md) undoes.
- [Take a place](corpus/take-place.ps.md) ([tree](corpus/take-place.tree)): a queue, two ways to a place, and an offer that may not be returned.
- [Issue an invoice](corpus/issue-invoice.ps.md) ([tree](corpus/issue-invoice.tree)): tax rules that change on a date, formulas, rounding and totals.
- [Price a parcel](corpus/price-parcel.ps.md) ([tree](corpus/price-parcel.tree)): a table with limits, where the limit itself counts.
- [Transaction](corpus/transaction.ps.md) ([tree](corpus/transaction.tree)): two calls that happen together or not at all.
- [Order for pickup](corpus/chrono.ps.md): dates, times, time zones and cut-offs.
- [Charge a late fee](corpus/late-fee.ps.md): days between two dates, and every way of rounding.

## Many processes

[The library](corpus/Library.system.ps.md) ([tree](corpus/Library.system.tree)) has three subsystems: [lending](corpus/Lending.subsystem.ps.md),
[letters](corpus/Letters.subsystem.ps.md) and the [workshop](corpus/Workshop.subsystem.ps.md). Different people ask for changes of
class sets and of the other loans, so lending has two groups.

## A large one

[Reimburse an expense claim](corpus/reimburse-expense-claim.ps.md) ([tree](corpus/reimburse-expense-claim.tree)) has currencies,
limits, a manager's approval and a payout.

## What is refused

Each file `corpus/<name>.refuse.ps.md` has one mistake. [refusals.tsv](corpus/refusals.tsv) says with which code `pspec check`
answers. The other files test one form of the language each.
