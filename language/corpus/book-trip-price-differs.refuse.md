---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Price differs

The price is a whole number here and an amount in EUR in the specification that the step runs.

## Input
- fact: TravellerId
- fact: TripPrice

## Output
- fact: Payment

## Failures
- PaymentDeclined
- TravellerSuspected
- CaptureFailed

## Facts
- TravellerId: value text
- TripPrice: value whole number

## Steps

### takePayment
- does: take-payment
