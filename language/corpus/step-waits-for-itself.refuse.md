---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Renew pass

The new pass has the name of the old one, so the step would have to wait for itself.

## Input
- fact: Holder

## Output
- fact: Pass

## Failures
- NotRenewed

## Facts
- Holder: value text
- Pass: handle

## Contract

### Adapter Office
#### renew
- takes: Holder, Pass
- gives: Pass
- can fail with: NotRenewed
- effect: changes
- inverse: cannot be undone

## Steps

### renewPass
- does: Office.renew
