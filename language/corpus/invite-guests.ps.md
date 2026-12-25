---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Invite guests

Every guest gets a room and a badge. All rooms are reserved before the first badge is printed, so there are two `For each` over
the same guests.

## Input
- fact: Guests

## Output
- fact: Badges
- rooms: Rooms

## Failures
- HotelFull
- PrinterBroken

## Steps

### For each Guest of Guests, collected as Rooms

#### reserveRoom
- does: Hotel.reserve

### For each Guest of Guests, collected as Badges

#### printBadge
- does: Office.print
- needs: Rooms

## Facts
- Guests: list of Guest
- Guest: value text
- Rooms: list of Room
- Room: reference, the room reserved for one guest
- Badges: list of Badge
- Badge: reference, the printed badge of one guest

## Contract

### Adapter Hotel
#### reserve
- takes: Guest
- gives: Room
- can fail with: HotelFull
- effect: changes which rooms are reserved
- inverse: cancel
#### cancel
- takes: Room
- can fail with: none
- effect: changes which rooms are reserved

### Adapter Office
#### print
- takes: Guest
- gives: Badge
- can fail with: PrinterBroken
- effect: changes which badges are printed
- inverse: shred
#### shred
- takes: Badge
- can fail with: none
- effect: changes which badges are printed
