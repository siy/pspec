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

## Steps

### renewPass
- does: Office.renew

## Facts
- Holder: value text
- Pass: reference, the pass of this holder

## Contract

### Adapter Office
#### renew
- takes: Holder, Pass
- gives: Pass
- can fail with: NotRenewed
- effect: changes how long the pass is valid
- inverse: cannot be undone
