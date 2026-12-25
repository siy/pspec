---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Order same-day pickup

A customer orders goods for pickup at a store. Orders placed before the cut-off are ready the same day; later orders
the next day. Exercises every form of the time types.

## Trigger
- started by: request
- gives: OrderedAt

## Input
- store: text, required, not empty else StoreMissing becomes StoreId
- pickupDate: date else PickupDateMalformed,
  required else PickupDateMissing becomes PickupDate

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: PickupPromise
- readyFrom: ReadyFrom

## Failures
- InvalidInput: carries problems
- PickupTooEarly

## Steps

### findStore
- does: Stores.find

### findReadyTime
- does: Stores.readyTime
- needs: PickupAfterReady

## Facts
- OrderedAt: value date and time in UTC
- StoreId: value text
- PickupDate: value date
- Store: record of id StoreId, zone zone, opensAt time of day
- ReadyFrom: value date and time in Store.zone
- HoldPeriod: value duration

## Named values
- BusinessZone: zone, configured
- Cutoff: time of day, configured
- MaxHold: 7 days
- Regulator: "Europe/Ruritania"

## Contract

### Adapter Stores
#### find
- takes: StoreId
- gives: Store
- can fail with: none
- effect: none
#### readyTime
- takes: Store, OrderedAt
- gives: ReadyFrom
- can fail with: none
- effect: none

## Invariants

### PickupAfterReady
- when: `time of OrderedAt in Store.zone > Cutoff`
- must hold: `day of OrderedAt in Store.zone + 1 day <= PickupDate`
- else: fails with PickupTooEarly

### PickupWithinHold
- must hold: `PickupDate <= day of OrderedAt in BusinessZone + MaxHold`
- else: problem PickupTooLate

### NoSundayPickup
- must hold: `weekday of PickupDate != sunday`
- else: problem PickupOnSunday

### OrderedOnBusinessDay
- must hold: `weekday of OrderedAt in "Europe/Ruritania" != sunday`
- else: problem OrderedOnSunday

### ReadyAfterOrder
- must hold: `ReadyFrom >= OrderedAt + 2 hours`

### PickupInSeason
- must hold: `PickupDate >= 2026-03-01`
- else: problem PickupOutOfSeason

### OrderedAfterLaunch
- must hold: `OrderedAt >= 2026-01-01T08:00:00Z`
- else: problem OrderedBeforeLaunch

### OpensBeforeCutoff
- must hold: `Store.opensAt < 18:00`
