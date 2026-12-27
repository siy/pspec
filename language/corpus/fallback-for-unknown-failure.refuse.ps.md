---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
---
# Pay an order

A customer pays for an order by card. When the payment provider cannot be reached, the order is sent anyway and the
customer gets an invoice. A customer whose card is declined gets neither.

## Trigger
- gives: RequestedAt

## Input
- customer: text, required else CustomerMissing becomes CustomerId
- order: text, required else OrderMissing becomes OrderId

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: Parcel

## Failures
- InvalidInput: carries problems
- SoldOut
- CardDeclined
- ProviderUnavailable

## Steps

### reserveGoods
- does: Warehouse.reserve

### payByCard
- does: Payments.charge
- needs: Reservation
- if it fails: try sendInvoice, only for ProviderUnreachable

### sendInvoice
- runs when: as fallback
- does: Invoices.send

### sendParcel
- does: Warehouse.send

## Facts
- RequestedAt: value date and time in UTC
- CustomerId: value text
- OrderId: value text
- Reservation: reference, the goods set aside for this order
- Payment: reference, how this order is paid: by card, or by an invoice
- Parcel: value text

## Contract

### Adapter Warehouse
#### reserve
- takes: OrderId
- gives: Reservation
- can fail with: SoldOut
- effect: changes the goods on the shelf
- inverse: release
- at most once per: OrderId, RequestedAt
#### release
- takes: Reservation
- can fail with: none
- effect: changes the goods on the shelf
#### send
- takes: Reservation, Payment
- gives: Parcel
- can fail with: none
- effect: changes where the goods are
- inverse: cannot be undone
- at most once per: OrderId, RequestedAt

### Adapter Payments
#### charge
- takes: CustomerId, OrderId
- gives: Payment
- can fail with: CardDeclined, ProviderUnavailable
- effect: changes what the customer has paid
- inverse: refund
- at most once per: OrderId, RequestedAt
#### refund
- takes: Payment
- can fail with: none
- effect: changes what the customer has paid

### Adapter Invoices
#### send
- takes: CustomerId, OrderId
- gives: Payment
- can fail with: none
- effect: changes which invoices are open
- inverse: cancel
- at most once per: OrderId, RequestedAt
#### cancel
- takes: Payment
- can fail with: none
- effect: changes which invoices are open
