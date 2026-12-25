---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
guarantees: Travel
---
# Refund payment

## Input
- fact: Capture

## Output
- fact: Refund

## Failures
- RefundRejected

## Steps

### refund
- does: Payments.refund

## Undo
- inverse: cannot be undone

## Contract
- relies on: Payments
