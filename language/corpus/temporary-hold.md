---
ps: 1.0-pre.1
kind: workflow
state: draft
origin: authored
driver: reservation-policy
---
# Temporary hold

## States
- free
- held
- confirmed

## Transitions
- hold-seat: free to held
- confirm-reservation: held to confirmed
- cancel-reservation: held to free
- release-expired-holds: held to free
