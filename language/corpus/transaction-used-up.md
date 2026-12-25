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

## Facts
- Now: value date and time in UTC
- Id: value text
- Kind: choice of big, small
- A: handle
- B: handle
- Seal: handle

## Contract

### Adapter Store
#### putA
- takes: Id
- gives: A
- can fail with: NoA
- effect: changes
#### putB
- takes: Id
- gives: B
- can fail with: NoB
- effect: changes
#### seal
- takes: A, B
- gives: Seal
- can fail with: NotSealed
- effect: changes
- inverse: breakSeal
- replaces: A, B
#### breakSeal
- takes: Seal
- can fail with: none
- effect: changes
- restores: A, B
#### removeBoth
- takes: Id
- can fail with: none
- effect: changes

### Transaction Both
- of: Store.putA, Store.putB
- inverse: Store.removeBoth

## Steps
### a
- does: Store.putA
### b
- does: Store.putB
- needs: A
### seal
- does: Store.seal
