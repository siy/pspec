---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Work out a stay

A field may be called like a key of this language, such as `kind`, `from` or `when`.

## Input
- kind: choice, required else KindUnknown becomes RoomKind
- from: date, required else FromMissing becomes Arrival
- for: whole number, required else NightsMissing, at least 1 else NightsMissing becomes Nights

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Stay
- kind: RoomKind
- from: Stay.from
- until: Stay.until

## Failures
- InvalidInput: carries problems

## Facts
- RoomKind: choice of single, double
- Arrival: value date
- Nights: value whole number
- Stay: record of from date, until date, kind RoomKind

## Rules
### Dates
- kind: formulas
- gives: Stay
- from: `Arrival`, exact
- until: `Arrival + Nights * 1 days`, exact
- kind: `RoomKind`, exact

## Steps
### plan
- does: Dates
