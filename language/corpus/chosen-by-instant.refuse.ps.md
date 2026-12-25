---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Probe

## Facts
- Kind: reference, what kind of thing it is
- OrderedAt: value date and time in UTC

## Rules

### Rate
- kind: exclusive table
- gives: Rate
- chosen by: OrderedAt

#### valid 2026-01-01 to further notice
| # | Kind | rate |
|---|------|------|
| 1 | any  | 5%   |
