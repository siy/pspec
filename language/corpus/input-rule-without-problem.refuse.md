---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Probe

## Input
- country: text, required, not empty else CountryMissing becomes Country
- taxId: text, optional becomes TaxId

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Facts
- Country: value text
- TaxId: value text

## Invariants

### ForeignerGivesTaxId
- when: `Country != "RR"`
- must hold: TaxId is present
