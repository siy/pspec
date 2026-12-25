---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
guarantees: Travel
---
# Take payment

Money for a trip is held first and captured when the traveller has passed the fraud check. Other specifications run this
one as a step; it says at the end how it is undone as a whole.

## Input
- fact: TravellerId
- fact: TripPrice

## Output
- fact: Payment
- receipt: Capture.receipt

## Failures
- PaymentDeclined
- TravellerSuspected
- CaptureFailed

## Steps

### holdFunds
- does: Payments.hold

### checkTraveller
- does: FraudCheck.clear
- needs: FundsHold

### captureFunds
- does: Payments.capture
- needs: Clearance

## Undo
- inverse: refund-payment

## Facts
- Clearance: permission

## Contract
- relies on: Payments

### Adapter FraudCheck
#### clear
- takes: TravellerId, TripPrice
- gives: Clearance
- can fail with: TravellerSuspected
- effect: none
