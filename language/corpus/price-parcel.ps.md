---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Price parcel

What it costs to send a parcel. Sending is free from a certain order value on, and that value itself is enough.

## Trigger
- started by: request

## Input
- value: amount in EUR, required, at least 0.00 EUR else ValueNegative becomes OrderValue
- weight: whole number, required, at least 1 else WeightNotPositive becomes Grams

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Postage

## Failures
- InvalidInput: carries problems

## Steps

### price
- does: ParcelPostage

## Facts
- OrderValue: value amount in EUR
- Grams: value whole number
- Postage: value amount in EUR

## Named values
- EUR: currency, smallest amount 0.01
- FreeFrom: 50.00 EUR

## Rules

### ParcelPostage
- kind: first-match table
- gives: Postage
- from: price list

| # | OrderValue        | Grams         | Postage  |
|---|-------------------|---------------|----------|
| 1 | at least FreeFrom | any           | 0.00 EUR |
| 2 | any               | at least 2000 | 9.90 EUR |
| 3 | any               | any           | 4.90 EUR |

#### Examples
| OrderValue | Grams | Postage  |
|------------|-------|----------|
| 50.00 EUR  | 2000  | 0.00 EUR |
| 49.99 EUR  | 2000  | 9.90 EUR |
| 49.99 EUR  | 1999  | 4.90 EUR |

## Invariants

### LargeOrdersFree
- when: `OrderValue >= 50.00 EUR`
- must hold: `Postage = 0.00 EUR`
