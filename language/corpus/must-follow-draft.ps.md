---
ps: 1.0-pre.1
kind: use case
state: draft
origin: authored
---
# Probe

## Steps

### awardLoyalty
- does: Loyalty.award

### issueTicket
- does: Ticketing.issue
- must follow: awardLoyalty
