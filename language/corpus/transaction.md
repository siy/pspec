---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Store

Two calls are one transaction. The mark uses up what one of them gave; when the mark is removed, that is there again, and
the transaction can be undone as a whole.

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

## Facts
- Now: value date and time in UTC
- Id: value text
- Kind: choice of big, small
- A: handle
- B: handle
- Mark: handle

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
#### mark
- takes: A
- gives: Mark
- can fail with: NoM
- effect: changes
- inverse: unmark
- replaces: A
#### unmark
- takes: Mark
- can fail with: none
- effect: changes
- restores: A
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
### m
- does: Store.mark
- needs: B
