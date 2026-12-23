---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Probe

A misspelt name is not the declared fact: `Weigth` in the invariant would otherwise be a second fact that nobody notices.

## Trigger
- started by: request
- gives: Weight

## Facts
- Weight: value whole number

## Invariants
### WeightPositive
- must hold: `Weigth > 0`
