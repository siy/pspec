---
ps: 1.0-pre.1
kind: workflow
state: draft
origin: authored
driver: cancellation-policy
---
# Cancel booking

The customer asks to cancel a booking. The seat goes back to inventory, the refund is initiated, the ticket is
invalidated and the customer is told. The workflow commits to "the system has done its part"; the money reaching the
customer is the payment provider's guarantee, outside this workflow.

## Trigger
- started by: request
- gives: RequestedAt

## Input
- booking: text, required, not empty else BookingMissing becomes BookingId
- customer: text, required, not empty else CustomerMissing becomes CustomerId
- reason: text, optional becomes CancellationReason

## Output
- fact: CancelledBooking
- booking: BookingId
- cancelledAt: RequestedAt
- refund: RefundedBooking.status

## Facts
- RequestedAt: value date and time in UTC
- BookingId: value text
- CustomerId: value text
- CancellationReason: value text

## Steps
### loadBooking
- does: load-booking

### verifyEligibility
- does: verify-cancellation-eligibility

### cancelReservation
- does: cancel-reservation

### initiateRefund
- does: initiate-refund

### invalidateTicket
- does: invalidate-ticket

### sendConfirmation
- does: send-cancellation-confirmation
