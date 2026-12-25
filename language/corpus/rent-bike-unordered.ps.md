---
ps: 1.0-pre.1
kind: use case
state: draft
origin: authored
confirmed-by: nobody, design example
---
# Rent bike

A member takes a bike from a dock. A deposit is held on the member's card first; the bike is unlocked after that.

The same process with the order lost: `unlockBike` needs nothing that `holdDeposit` gives, so the bike can leave before
the deposit is held. In a draft that is an open question, and the tree shows what would happen.

## Trigger
- started by: request
- gives: RentalRequestedAt

## Input
- member: text, required, not empty else MemberMissing becomes MemberId
- dock: text, required else DockMissing, exactly 6 characters else DockMalformed becomes DockId

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Rental
- rental: StartedRental.id
- deposit: Deposit

## Failures
- InvalidInput: carries problems
- UnknownMember
- DepositDeclined
- NoBikeAvailable
  The deposit is released before this failure is reported.

## Steps
A step without an `if it fails` line fails the process when it fails. The changes already made are then undone, the
latest first, each by its `inverse`.

### findTier
- does: Members.tier
- if it fails: the process fails

### priceDeposit
- does: DepositAmount

### holdDeposit
- does: Payments.hold
- if it fails: the process fails

### unlockBike
- does: Docks.unlock
- if it fails: the process fails

## Facts
- RentalRequestedAt: value date and time in UTC
- MemberId: value text
- DockId: value text
- MemberTier: choice of basic, gold
  - basic: a member without a yearly plan
  - gold: a member with a yearly plan
- Deposit: value amount in EUR
- DepositHold: reference, the deposit, held on the member's card
- StartedRental: record of id RentalId, bike BikeId
- RentalId: value text
- BikeId: value text

## Named values
- EUR: currency, smallest amount 0.01

## Rules

### DepositAmount
- kind: exclusive table
- gives: Deposit
- from: rental terms, section 4

| # | MemberTier | Deposit   |
|---|------------|-----------|
| 1 | basic      | 50.00 EUR |
| 2 | gold       | 0.00 EUR  |

#### Examples
| MemberTier | Deposit   |
|------------|-----------|
| basic      | 50.00 EUR |
| gold       | 0.00 EUR  |

## Contract

### Adapter Members
#### tier
- takes: MemberId
- gives: MemberTier
- can fail with: UnknownMember
- effect: none

### Adapter Payments
#### hold
- takes: MemberId, Deposit
- gives: DepositHold
- can fail with: DepositDeclined
- effect: changes how much money is held on the card
- inverse: release
- at most once per: MemberId, RentalRequestedAt
#### release
- takes: DepositHold
- can fail with: none
- effect: changes how much money is held on the card

### Adapter Docks
#### unlock
- takes: DockId, MemberId
- gives: StartedRental
- can fail with: NoBikeAvailable
- effect: changes which bikes are out
- inverse: cannot be undone

## Invariants

### DepositNotNegative
- must hold: `Deposit >= 0.00 EUR`
