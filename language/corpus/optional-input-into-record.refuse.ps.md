---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Greet a visitor

A visitor may leave out the title. The record says that it is always there.

## Input
- name: text, required else NameMissing becomes Visitor.name
- title: text, optional becomes Visitor.title

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Welcome
- greeting: Greeting

## Failures
- InvalidInput: carries problems

## Steps

### greet
- does: FrontDesk.greet

## Facts
- Visitor: record of name text, title text
- Greeting: value text

## Contract

### Adapter FrontDesk
#### greet
- takes: Visitor
- gives: Greeting
- can fail with: none
- effect: none
