# pspec

A Process Specification (PS) says what a business process does, completely enough that nobody has to guess. It is a
Markdown file that people read as a document and tools read as data. `pspec` checks such files and draws the process.

**Status: early work, version 0.1.0 in progress.** The language is described and has examples. The tool checks a
specification and draws its tree. There is no release yet.

    pspec check buy-ticket.md      says whether the file is valid, or every reason why it is not
    pspec tree buy-ticket.md       draws the process

A piece of the tree of [buy a ticket](language/corpus/buy-ticket.md). Nobody wrote the order or the undo; both follow
from what each step takes, gives and changes:

    ├─ reserve seat                                            ✗ SeatUnavailable, SeatOutsideVenue
    │  └─ only if: event not started                           ✗ EventAlreadyStarted
    ├─ authorize payment                                       ✗ PaymentDeclined, PaymentProviderUnavailable
    │  └─ when it fails, undo reserve seat

Not supported yet: opening one specification inside another, and the undo of changes made inside `For each`.

Building needs Java 25 and Maven: `mvn verify`. Running needs a JDK, not only a JRE, because the parser is compiled from
the grammar at start.

- [The language](language/language.md)
- [Examples and test files](language/corpus)

The name has a history. "PSPEC" was the short name for a process specification in the structured analysis of the 1980s
(Hatley and Pirbhai), where decision tables and structured English described one step of a data flow diagram. That idea
is the ancestor of this one. What is new here is that a tool checks the text and derives the order of the steps and what
is undone when one fails.

MIT licence.
