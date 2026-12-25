---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Seal

Two calls are one transaction. The seal uses up what both of them gave; when the seal is broken, both are there again, and the
transaction can be undone as a whole.

## Trigger
- gives: Now

## Input
- fact: Id
- fact: Kind

## Output
- fact: Seal

## Failures
- NoA
- NoB
- NotSealed

## Steps
### a
- does: Store.putA
### b
- does: Store.putB
- needs: A
### seal
- does: Store.seal

## Facts
- Now: value date and time in UTC
- Id: value text
- Kind: choice of big, small
- A: reference, the first half is in the store
- B: reference, the second half is in the store
- Seal: reference, the seal on both halves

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
#### seal
- takes: A, B
- gives: Seal
- can fail with: NotSealed
- effect: changes the seal
- inverse: breakSeal
- replaces: A, B
#### breakSeal
- takes: Seal
- can fail with: none
- effect: changes the seal
- restores: A, B
#### removeBoth
- takes: Id
- can fail with: none
- effect: changes both halves in the store

### Transaction Both
- of: Store.putA, Store.putB
- inverse: Store.removeBoth
