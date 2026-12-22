# pspec

A Process Specification (PS) says what a business process does, completely enough that nobody has to guess. It is a
Markdown file that people read as a document and tools read as data. `pspec` checks such files and draws the process.

**Status: early work, version 0.1.0 in progress.** The language is described and has examples. The tool is being written.

- [The language](language/language.md)
- [Examples and test files](language/corpus)

The name has a history. "PSPEC" was the short name for a process specification in the structured analysis of the 1980s
(Hatley and Pirbhai), where decision tables and structured English described one step of a data flow diagram. That idea
is the ancestor of this one. What is new here is that a tool checks the text and derives the order of the steps and what
is undone when one fails.

MIT licence.
