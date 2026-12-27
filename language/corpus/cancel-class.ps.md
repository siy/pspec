---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Cancel a class

A fitness studio cancels a class. Everybody who booked gets the credit back, gold members also get a bonus voucher, and
in the end everybody gets a message.

## Trigger
- started by: an employee
- gives: RequestedAt

## Input
- class: text, required else ClassMissing becomes ClassId
- reason: text, required, not empty else ReasonMissing becomes Reason

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: ClosedClass
- refunds: Refunds

## Failures
- InvalidInput: carries problems
- ClassUnknown
- ClassAlreadyStarted
- BookingNeverPaid

## Steps

### findClass
- does: Schedule.find

### closeClass
- does: Schedule.close
- needs: ClassNotStarted

### findBookings
- does: Schedule.bookings

### For each Booking of Bookings, collected as Refunds

#### refundCredit
- does: Payments.refund
- if it fails: try listRefund, only for PaymentsUnreachable

#### listRefund
- runs when: as fallback
- does: Office.listRefund

#### giveVoucher
- runs when: Booking.tier is gold
- does: Vouchers.issue
- needs: Refund

### For each Booking of Bookings

#### sendMessage
- does: Messages.send
- needs: Refunds
- if it fails: try noteUnsent

#### noteUnsent
- runs when: as fallback
- does: Office.noteUnsent

## Facts
- RequestedAt: value date and time in UTC
- ClassId: value text
- Reason: value text
- StudioClass: record of id ClassId, startsAt date and time in UTC
- ClosedClass: reference, the class, closed for new bookings
- Bookings: list of Booking
- Booking: record of member MemberId, tier Tier, cost whole number
- MemberId: value text
- Tier: choice of regular, gold
- Refunds: list of Refund
- Refund: reference, the credit given back, or its line on the list of the office
- Voucher: reference, the bonus voucher of one gold member

## Contract
- reconciliation: ReconciliationLog.record

### Adapter Schedule
#### find
- takes: ClassId
- gives: StudioClass
- can fail with: ClassUnknown
- effect: none
#### close
- takes: StudioClass, Reason
- gives: ClosedClass
- can fail with: none
- effect: changes whether the class can be booked
- inverse: reopen
- at most once per: ClassId
#### reopen
- takes: ClosedClass
- can fail with: none
- effect: changes whether the class can be booked
#### bookings
- takes: ClosedClass
- gives: Bookings
- can fail with: none
- effect: none

### Adapter Payments
#### refund
- takes: Booking
- gives: Refund
- can fail with: PaymentsUnreachable, BookingNeverPaid
- effect: changes the credit of the member
- inverse: chargeAgain
- at most once per: ClassId, Booking.member
#### chargeAgain
- takes: Refund
- can fail with: ChargeRefused
- effect: changes the credit of the member

### Adapter Office
#### listRefund
- takes: Booking
- gives: Refund
- can fail with: none
- effect: changes the list of refunds to do by hand
- inverse: unlistRefund
- at most once per: ClassId, Booking.member
#### unlistRefund
- takes: Refund
- can fail with: none
- effect: changes the list of refunds to do by hand
#### noteUnsent
- takes: Booking, ClosedClass
- can fail with: none
- effect: changes the list of messages that were not sent
- inverse: cannot be undone
- at most once per: ClassId, Booking.member

### Adapter Vouchers
#### issue
- takes: Booking
- gives: Voucher
- can fail with: none
- effect: changes which vouchers are valid
- inverse: withdraw
- at most once per: ClassId, Booking.member
#### withdraw
- takes: Voucher
- can fail with: none
- effect: changes which vouchers are valid

### Adapter Messages
#### send
- takes: Booking, Reason
- can fail with: MessageNotSent
- effect: changes what the member was told
- inverse: cannot be undone
- at most once per: ClassId, Booking.member

### Adapter ReconciliationLog
#### record
- takes: Unfinished
- can fail with: none
- effect: changes the list of what a person has to finish

## Invariants

### ClassNotStarted
- must hold: `RequestedAt < StudioClass.startsAt`
- else: fails with ClassAlreadyStarted
