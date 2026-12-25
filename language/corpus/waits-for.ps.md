---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Pack order

Order that does not nest: `label` waits for `weigh` alone, `seal` for both `weigh` and `wrap`. `checkAddress` runs beside
them all.

## Trigger
- started by: request
- gives: OrderId

## Failures
- ScaleBroken
- PrinterEmpty
- AddressUnknown

## Steps

### weigh
- does: Bench.weigh

### wrap
- does: Bench.wrap

### label
- does: Bench.label

### seal
- does: Bench.seal

### checkAddress
- does: Bench.address

### dispatch
- does: Bench.dispatch

## Facts
- OrderId: value text
- Weight: value whole number
- Wrapped: reference, the goods are wrapped
- Label: reference, the printed label of this order
- Sealed: reference, the parcel is closed and sealed
- Address: value text

## Contract

### Adapter Bench
#### weigh
- takes: OrderId
- gives: Weight
- can fail with: ScaleBroken
- effect: none
#### wrap
- takes: OrderId
- gives: Wrapped
- can fail with: none
- effect: none
#### label
- takes: Weight
- gives: Label
- can fail with: PrinterEmpty
- effect: none
#### seal
- takes: Weight, Wrapped
- gives: Sealed
- can fail with: none
- effect: none
#### address
- takes: OrderId
- gives: Address
- can fail with: AddressUnknown
- effect: none
#### dispatch
- takes: Label, Sealed, Address
- can fail with: none
- effect: changes which parcels have left
- inverse: cannot be undone
