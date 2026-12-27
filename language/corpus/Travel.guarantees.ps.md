---
ps: 1.0-pre.1
kind: guarantees
state: final
origin: authored
confirmed-by: nobody, design example
---
# Travel

The payment provider and the facts that every travel process shares.

## Facts
- TravellerId: value text
- TripPrice: value amount in EUR
- FundsHold: reference, the money, held on the traveller's card
- Capture: record of receipt ReceiptId
- ReceiptId: value text
- Refund: reference, the money went back to the customer

## Contract

### Adapter Payments
#### hold
- takes: TravellerId, TripPrice
- gives: FundsHold
- can fail with: PaymentDeclined
- effect: changes how much money is held on the card
- inverse: release
#### capture
- takes: FundsHold, TripPrice
- gives: Capture
- can fail with: CaptureFailed
- effect: changes who has the money
- inverse: refund
- replaces: FundsHold
#### release
- takes: FundsHold
- can fail with: none
- effect: changes how much money is held on the card
#### refund
- takes: Capture
- gives: Refund
- can fail with: RefundRejected
- effect: changes who has the money
- inverse: cannot be undone

## Entries

### Payments
- operations: Payments.hold, Payments.capture, Payments.release, Payments.refund
- guarantee: a hold is captured or released at most once
- mechanism: the provider's own transaction, keyed by the hold
