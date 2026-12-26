---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Send a parcel

The sender may add a note for the driver. The label is printed either way; a card is printed only for a note. So the
output has a note and a card only then.

## Trigger
- gives: RequestedAt

## Input
- address: text, required else AddressMissing becomes Address
- note: text, optional becomes DriverNote

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: SentParcel
- label: Label
- note: DriverNote, optional
- card: NoteCard, optional

## Failures
- InvalidInput: carries problems
- PrinterBroken
- NoDriver

## Steps

### printLabel
- does: Printer.label
### printCard
- runs when: DriverNote is present
- does: Printer.card
### callDriver
- does: Drivers.call

## Undo
- inverse: cannot be undone

## Facts
- RequestedAt: value date and time in UTC
- Address: value text
- DriverNote: value text
- Label: value text
- NoteCard: reference, the printed card with the sender's note
- Pickup: reference, a driver is on the way to this parcel

## Contract

### Adapter Printer
#### label
- takes: Address, DriverNote
- can do without: DriverNote
- gives: Label
- can fail with: PrinterBroken
- effect: none
#### card
- takes: DriverNote
- gives: NoteCard
- can fail with: PrinterBroken
- effect: none

### Adapter Drivers
#### call
- takes: Label, NoteCard
- can do without: NoteCard
- gives: Pickup
- can fail with: NoDriver
- effect: changes where the drivers go
- inverse: cannot be undone
- at most once per: Address, RequestedAt
