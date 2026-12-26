---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Ship a gift

A gift is a parcel that somebody else gets. When it goes out with a note, the person who gets it always hears of the note first, but there may be none.

## Trigger
- gives: RequestedAt

## Input
- address: text, required else AddressMissing becomes Address
- note: text, optional becomes DriverNote

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: ShippedGift
- label: SentParcel.label
- message: Message

## Failures
- InvalidInput: carries problems
- PrinterBroken
- NoDriver

## Steps

### send
- does: send-parcel
### tellAboutNote
- does: Phone.sms

## Facts
- RequestedAt: value date and time in UTC
- Address: value text
- DriverNote: value text
- NoteCard: reference, the printed card with the sender's note
- SentParcel: record of label text, optional note DriverNote, optional card NoteCard
- Message: reference, the message that was sent

## Contract

### Adapter Phone
#### sms
- takes: Address, SentParcel.note
- gives: Message
- can fail with: none
- effect: none
