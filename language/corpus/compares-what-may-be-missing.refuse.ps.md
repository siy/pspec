---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Order at the counter

A buyer may leave out how many, and what the order is for. Two lines compare what may be missing, and do not ask first.

## Input
- name: text, required else NameMissing becomes Buyer
- kind: choice, optional, one of the cases else KindUnknown becomes Kind
- amount: whole number, optional, at least 1 else AmountWrong becomes Amount

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Ordered
- greeting: Greeting
- wrapping: Wrapping, optional

## Failures
- InvalidInput: carries problems

## Steps

### greet
- does: Desk.greet
### wrap
- runs when: Kind is gift
- does: Desk.wrap

## Facts
- Buyer: value text
- Kind: choice of gift, own
- Amount: value whole number
- Greeting: value text
- Wrapping: reference, the paper around the order

## Contract

### Adapter Desk
#### greet
- takes: Buyer
- gives: Greeting
- can fail with: none
- effect: none
#### wrap
- takes: Buyer
- gives: Wrapping
- can fail with: none
- effect: none

## Invariants

### Few
- must hold: `Amount <= 5`
- else: problem TooMany
