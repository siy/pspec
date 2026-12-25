---
ps: 1.0-pre.1
kind: use case
state: draft
origin: authored
---
# Probe

A promise about one adapter: after two calls, a third with the same facts must succeed.

## Facts
- SeatHold: reference, the seat, kept for this customer
- PaymentAuthorization: reference, the money, set aside by the payment provider

## Adapter guarantees
### a held and paid seat can always be confirmed
- after: ReservationStore.claim, PaymentProvider.authorize
- calling: ReservationStore.confirm
- with the same: SeatHold, PaymentAuthorization
- must: succeed
