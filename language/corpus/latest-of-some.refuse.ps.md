---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Compare offers

The carriers are asked what they want for a parcel. The lowest price and the latest day count. But some
carriers name no day, and nothing says what counts for them.

## Input
- carriers: list, required else CarriersMissing, at least one else CarriersMissing becomes Carriers

### Each Carrier of carriers
- name: text, required else NameMissing becomes Carrier.name

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Comparison

## Failures
- InvalidInput: carries problems
- NoAnswer

## Steps

### For each Carrier of Carriers, collected as Offers
#### askCarrier
- does: CarrierDesk.ask

### compareOffers
- does: CompareOffers

## Facts
- Carriers: list of Carrier
- Carrier: record of name text
- Offers: list of Offer
- Offer: record of price amount in EUR, optional arrivesOn date
- Comparison: record of lowest amount in EUR, latest date

## Rules

### CompareOffers
- kind: formulas
- gives: Comparison
- lowest: `min of Offers.price`, exact
- latest: `max of Offers.arrivesOn`, exact

#### Examples
| Offers                                            | lowest   | latest     |
|---------------------------------------------------|----------|------------|
| (9.90 EUR, 2026-03-04)                            | 9.90 EUR | 2026-03-04 |
| (9.90 EUR, 2026-03-04), (7.50 EUR, 2026-03-02)    | 7.50 EUR | 2026-03-04 |

## Contract

### Adapter CarrierDesk
#### ask
- takes: Carrier
- gives: Offer
- can fail with: NoAnswer
- effect: none
