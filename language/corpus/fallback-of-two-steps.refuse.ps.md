---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Take a place in a course

A student joins the queue for a course first. A place is then either offered to the queue or free for anyone. Only an
offered place uses up the place in the queue. The books are ordered meanwhile.
Two letters go out at the same time, and either can fail and be printed instead.

## Trigger
- gives: RequestedAt

## Input
- student: text, required else StudentMissing becomes StudentId
- course: text, required else CourseMissing becomes CourseId

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Enrolment
- place: Place
- books: BookOrder

## Failures
- InvalidInput: carries problems
- CourseUnknown
- NoPlaceOffered
- NoPlaceFree
- PlaceLost
- BooksSoldOut

## Steps

### findSource
- does: Courses.source
### joinQueue
- does: Courses.joinQueue
### acceptOffer
- runs when: PlaceSource is queue
- does: Courses.acceptOffer
### holdFreePlace
- runs when: PlaceSource is open
- does: Courses.holdFree
### confirmPlace
- does: Courses.confirm
### orderBooks
- does: Books.order
### sendLetter
- does: Letters.send
- needs: BookOrder
- if it fails: try printLetter
### sendReminder
- does: Letters.remind
- needs: BookOrder
- if it fails: try printLetter
### printLetter
- runs when: as fallback
- does: Letters.print
- needs: BookOrder

## Facts
- RequestedAt: value date and time in UTC
- StudentId: value text
- CourseId: value text
- PlaceSource: choice of queue, open
  - queue: places go to the queue
  - open: anyone can take a place
- QueuePlace: reference, the student's place in the queue
- PlaceHold: reference, a place in the course, kept for the student
- Place: value text
- BookOrder: reference, the order for the course books

## Contract

### Adapter Courses
#### source
- takes: CourseId
- gives: PlaceSource
- can fail with: CourseUnknown
- effect: none
#### joinQueue
- takes: StudentId, CourseId
- gives: QueuePlace
- can fail with: none
- effect: changes the queue for the course
- inverse: leaveQueue
- at most once per: StudentId, CourseId, RequestedAt
#### leaveQueue
- takes: QueuePlace
- can fail with: none
- effect: changes the queue for the course
#### acceptOffer
- takes: QueuePlace
- gives: PlaceHold
- can fail with: NoPlaceOffered
- effect: changes who has a place, and the queue
- inverse: returnOffer
- replaces: QueuePlace
- at most once per: QueuePlace
#### returnOffer
- takes: PlaceHold
- can fail with: OfferNotReturned
- effect: changes which places are held, and the queue
- restores: QueuePlace
#### holdFree
- takes: StudentId, CourseId
- gives: PlaceHold
- can fail with: NoPlaceFree
- effect: changes which places are held
- inverse: release
- at most once per: StudentId, CourseId, RequestedAt
#### release
- takes: PlaceHold
- can fail with: none
- effect: changes which places are held
#### confirm
- takes: PlaceHold
- gives: Place
- can fail with: PlaceLost
- effect: changes who has a place in the course
- inverse: cancel
- replaces: PlaceHold
- at most once per: PlaceHold
#### cancel
- takes: Place
- can fail with: none
- effect: changes who has a place in the course

### Adapter Books
#### order
- takes: StudentId, CourseId
- gives: BookOrder
- can fail with: BooksSoldOut
- effect: changes which books are ordered
- inverse: cancelOrder
- at most once per: StudentId, CourseId, RequestedAt
#### cancelOrder
- takes: BookOrder
- can fail with: none
- effect: changes which books are ordered

### Adapter Letters
#### send
- takes: StudentId, Place
- can fail with: LetterNotSent
- effect: changes which letters were sent
- inverse: cannot be undone
- at most once per: Place
#### remind
- takes: StudentId, Place
- can fail with: LetterNotSent
- effect: changes which reminders were sent
- inverse: cannot be undone
- at most once per: Place
#### print
- takes: StudentId, Place
- can fail with: none
- effect: changes which cards are printed
- inverse: cannot be undone
- at most once per: Place
