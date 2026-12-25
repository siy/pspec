---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Store

A step would have to run between the two calls of a transaction.

## Trigger
- gives: Now

## Input
- fact: Id
- fact: Kind

## Output
- fact: Mark

## Failures
- NoA
- NoB
- NoM

## Steps
### a
- does: Store.putA
### m
- does: Store.mark
- needs: A
### b
- does: Store.putB
- needs: Mark

## Facts
- Now: value date and time in UTC
- Id: value text
- Kind: choice of big, small
- A: reference, the first half is in the store
- B: reference, the second half is in the store
- Mark: reference, both halves are marked as belonging together

## Contract

### Adapter Store
#### putA
- takes: Id
- gives: A
- can fail with: NoA
- effect: changes the first half in the store
#### putB
- takes: Id
- gives: B
- can fail with: NoB
- effect: changes the second half in the store
#### mark
- takes: Id
- gives: Mark
- can fail with: NoM
- effect: changes the mark on both halves
- inverse: unmark
#### unmark
- takes: Mark
- can fail with: none
- effect: changes the mark on both halves
#### removeBoth
- takes: Id
- can fail with: none
- effect: changes both halves in the store

### Transaction Both
- of: Store.putA, Store.putB
- inverse: Store.removeBoth
