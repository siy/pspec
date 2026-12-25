# pspec

A Process Specification (PS) says what a business process does, completely enough that nobody has to guess. It is a
Markdown file that people read as a document and tools read as data. `pspec` checks such files and draws the process.

**Status: early work, version 0.1.0 in progress.** The language is described and has examples. The tool checks a
specification and draws its tree, turns it into JSON and back, and compares two of them. There is no release yet.

    pspec check buy-ticket.ps.md        says whether the file is valid, or every reason why it is not
    pspec tree buy-ticket.ps.md         draws the process
    pspec model buy-ticket.ps.md        writes everything the file says as JSON, for other tools
    pspec write buy-ticket.json         turns such JSON into a specification again
    pspec diff old.ps.md new.ps.md      says where two files mean something else, whatever their wording
    pspec prove buy-ticket.ps.md        says whether the invariants follow from the rules; needs the solver Z3

A piece of the tree of [buy a ticket](language/corpus/buy-ticket.ps.md). Nobody wrote the order or the undo; both follow
from what each step takes, gives and changes:

    ├─ reserve seat                                            ✗ SeatUnavailable, SeatOutsideVenue
    │  └─ only if: event not started                           ✗ EventAlreadyStarted
    ├─ authorize payment                                       ✗ PaymentDeclined, PaymentProviderUnavailable
    │  └─ when it fails, undo reserve seat

An order that nobody thought of is refused where it does harm. Here somebody took one line out of
[rent a bike](language/corpus/rent-bike.ps.md), the one that says that unlocking the bike needs the deposit hold:

    rent-bike.ps.md:51: PS137 step unlockBike cannot be undone, and may be done before it is known whether step
        holdDeposit fails; let it wait with `- needs: DepositHold`

`pspec diff` shows what follows from a change. Without `- needs: CopyHold` in [lend a book](language/corpus/lend-book.ps.md)
the deposit no longer waits for the copy:

    steps / takeDeposit / needs
      - CopyHold
    derived / steps / holdCopy / whenTheProcessFailsHere / undo
      + takeDeposit onlyIfDone
    derived / steps / takeDeposit / after
      - holdCopy
    (and more)

A line that is almost right is refused, with what to write instead:

    rent-bike.ps.md:29: PS004 there is no section `## Failure`; did you mean `## Failures`?
    rent-bike.ps.md:53: PS005 the colon belongs right after the key; write `- needs: ...`
    rent-bike.ps.md:97: PS001 `effect` takes `none`, or `changes` and then what it changes (`changes the copies on the shelf`);
        not understood from here on: nothing

A step can run another specification. The tree opens it, and what is undone reaches across both. In
[book a trip](language/corpus/book-trip.ps.md) the payment is one step with a file of its own:

    ├─ hold seat                                  ✗ FlightFull
    ├─ take payment  (see take-payment)
    │  ├─ hold funds                              ✗ PaymentDeclined
    │  │  └─ when it fails, undo hold seat
    │  ├─ check traveller                         ✗ TravellerSuspected
    │  │  └─ when it fails, undo in this order: hold funds, hold seat
    │  └─ capture funds                           ✗ CaptureFailed
    │     └─ when it fails, undo in this order: hold funds, hold seat
    ├─ issue ticket  (cannot be undone)           ✗ TicketNotIssued
    │  └─ when it fails, undo in this order: take payment (may fail:
    │       RefundRejected), hold seat

What is done `For each` item is undone for each item. In [book a group](language/corpus/book-group.ps.md) every traveller gets a
seat, or nobody does. Seats are held first and confirmed at the end, so some may be confirmed when one fails:

    ├─ for each seat hold
    │  └─ confirm seat                                    ✗ SeatNotConfirmed
    │     └─ when it fails, undo in this order: for each seat hold from the
    │          last (confirm seat if done), take payment (may fail:
    │          RefundRejected), for each passenger from the last (hold seat
    │          unless confirm seat is done)

A thing can also live longer than one process. [A copy of a book](language/corpus/copy-of-a-book.ps.md) is lent, comes back, or is
forgotten by its reader, and then time starts the next process:

    ├─ lent
    │  ├─ after loan due on in library zone: send reminder  → overdue
    │  └─ return book
    │     ├─ returned condition is good  → available
    │     └─ returned condition is bad  → damaged

Leave out what happens to a damaged copy, and `pspec check` refuses the file.

`pspec prove` finds the case that nobody thought of. Here a row of the VAT table in
[issue an invoice](language/corpus/issue-invoice.ps.md) no longer asks whether the buyer is abroad:

    ReverseChargeOnlyAbroad: can break
        LineVatTreatment of item 1: rate is 0%, reverseCharge is yes
        BuyerKind is business
        VatNumberStatus is valid
        BuyerCountry is "RR"
        (and more)

[What its answers mean](language/proving.md), and what they do not.

## Install

Once there is a release, this installs one file into `~/.local/bin`, for Linux and macOS. It needs no Java:

    curl -fsSL https://raw.githubusercontent.com/siy/pspec/main/install.sh | sh

For Windows, download `pspec-windows-x64.exe` from the releases page.

Building needs Java 25 and Maven: `mvn verify`. `build/native.sh pspec` builds the single file and needs GraalVM.

## Read on

- [Your first specification](language/first-specification.md), from an empty file to a finished one
- [Lists, conditions and totals](language/lists-and-totals.md), the second one
- [The language](language/language.md)
- [The model](language/model.md), the JSON form
- [What `prove` proves](language/proving.md)
- [Examples](language/examples.md), with their trees
- [What a process does](semantics/README.md), as definitions and proofs in Lean

The name has a history. "PSPEC" was the short name for a process specification in the structured analysis of the 1980s
(Hatley and Pirbhai), where decision tables and structured English described one step of a data flow diagram. That idea
is the ancestor of this one. What is new here is that a tool checks the text and derives the order of the steps and what
is undone when one fails.

MIT licence.
