# pspec

A Process Specification (PS) says what a business process does, completely enough that nobody has to guess. It is a
Markdown file that people read as a document and tools read as data. `pspec` checks such files and draws the process.

This is a part of [lend a book](language/corpus/lend-book.ps.md): the steps, and what one of the calls says of itself.

```markdown
### holdCopy
- does: Shelf.hold

### takeDeposit
- does: Payments.take
- needs: CopyHold

### Adapter Payments
#### take
- takes: MemberId
- gives: Deposit
- can fail with: DepositDeclined
- effect: changes who has the deposit
- inverse: return
```

And this is what the tool draws from the whole file. ✗ marks what can fail, and with what:

    Lend a book
    ├─ check the input: member, title  ✗ InvalidInput
    ├─ hold copy                       ✗ NoCopyLeft
    ├─ take deposit                    ✗ DepositDeclined
    │  └─ when it fails, undo hold copy
    ├─ record loan  (cannot be undone)
    └─ result: loan

Nobody wrote what is undone, or a list of steps in order. Both follow from what each step needs, takes, gives and changes.

**Status: early.** The language is described and has examples, and the tool does all that is shown here. Both may still change
in ways that break your files.

    pspec check buy-ticket.ps.md        says whether the file is valid, and if not, what is wrong and what to write
    pspec tree buy-ticket.ps.md         draws the process
    pspec model buy-ticket.ps.md        writes everything the file says as JSON, for other tools
    pspec write buy-ticket.json         turns such JSON into a specification again
    pspec diff old.ps.md new.ps.md      says where two files mean something else, whatever their wording
    pspec prove buy-ticket.ps.md        says whether the invariants follow from the rules; needs the solver Z3

An order that nobody thought of is refused where it does harm. Here somebody took one line out of
[rent a bike](language/corpus/rent-bike.ps.md), the one that says that unlocking the bike needs the deposit to be held first. `PS137` is the
number of the rule:

    rent-bike.ps.md:51: PS137 step unlockBike cannot be undone, and may be done before it is known whether step
        holdDeposit fails; let it wait with `- needs: DepositHold`

`pspec diff` shows what a change to a file means, also what follows from it (`derived`). Without `- needs: CopyHold` in [lend a book](language/corpus/lend-book.ps.md)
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

Leave out the line for a copy that comes back damaged, and `pspec check` refuses the file.

Many processes make a system. [The library](language/corpus/Library.system.ps.md) lists its subsystems, and who asks for changes
of what, how often. The tool works out which processes belong together, because the same people ask for their changes, and what
crosses from one subsystem to another:

    ├─ lending  (2 groups)
    │  ├─ lend book, return book
    │  ├─ lend class set
    │  └─ states of copy of a book
    (and more)
    ├─ between lending and letters
    │  ├─ letters uses loan, from lend book
    │  ├─ copy of a book runs send reminder
    │  └─ town council  (followed)  asks for lend book, return book, send
    │       reminder

A specification can also say what must always hold, for example that the tax is left to
the buyer only when the buyer is abroad. `pspec prove` finds the case that nobody thought of. Here a row of the VAT table in
[issue an invoice](language/corpus/issue-invoice.ps.md) no longer asks whether the buyer is abroad:

    ReverseChargeOnlyAbroad: can break
        LineVatTreatment of item 1: rate is 0%, reverseCharge is yes
        BuyerKind is business
        VatNumberStatus is valid
        BuyerCountry is "RR"
        (and more)

[What its answers mean](language/proving.md), and what they do not.

## Install

This installs one file into `~/.local/bin`, for Linux and macOS. It needs no Java:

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
