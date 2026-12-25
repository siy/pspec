---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Repair a copy

## Input
- copy: text, required else CopyMissing becomes CopyId

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: RepairedCopy

## Failures
- InvalidInput: carries problems
- BeyondRepair

## Steps

### repair
- does: Workshop.repair

## Facts
- CopyId: value text
- RepairedCopy: reference, the copy is back on the shelf

## Contract

### Adapter Workshop
#### repair
- takes: CopyId
- gives: RepairedCopy
- can fail with: BeyondRepair
- effect: changes the state of the copy, and the copies on the shelf
- inverse: cannot be undone
