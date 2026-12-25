---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Issue invoice

A seller issues a VAT invoice to a buyer. The VAT rules below are those of Ruritania, a fictional country. They belong
to the regulation: when Ruritania changes them, this specification changes. Discounts belong to the company and are
listed in the contract as a company rule.

## Trigger
- started by: request
- gives: nothing

## Input
- buyer: text, required, not empty else BuyerMissing becomes BuyerId
- buyerKind: choice, required else BuyerKindUnknown becomes BuyerKind
- buyerCountry: text, required, exactly 2 upper-case letters else BuyerCountryMalformed becomes BuyerCountry
- buyerVatNumber: text, optional, not empty and at least 8 characters and at most 14 characters else VatNumberMalformed becomes VatNumber
- invoiceDate: date, required else InvoiceDateMissing becomes InvoiceDate
- lines: list, required, at least one else LinesMissing becomes InvoiceLines

### Each InvoiceLine of lines
- description: text, required, not empty else DescriptionMissing becomes InvoiceLine.description
- category: choice, required else CategoryUnknown becomes InvoiceLine.category
- quantity: whole number, required else QuantityMissing, at least 1 else QuantityNotPositive becomes InvoiceLine.quantity
- unitPrice: amount in RUR, required else UnitPriceMissing, at least 0.00 RUR else UnitPriceNegative becomes InvoiceLine.unitPrice

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: IssuedInvoice
- invoiceNumber: SavedInvoice.number
- lines: PricedLines
- totalNet: InvoiceTotals.net
- totalVat: InvoiceTotals.vat
- totalGross: InvoiceTotals.gross
- reverseCharge: InvoiceTotals.reverseCharge

## Failures
- InvalidInput: carries problems
- RegistryUnavailable
  The VAT number registry could not be reached.
- MissingBuyerVatNumber: carries totalGross InvoiceTotals.gross
  A business invoice over the limit has no valid buyer VAT number.
- InvoiceNotSaved

## Steps

### checkVatNumber
- runs when: VatNumber is present
- does: VatRegistry.check
- if it fails: the process fails

### assumeNoVatNumber
- runs when: VatNumber is missing
- does: NoVatNumber

### For each InvoiceLine of InvoiceLines, collected as PricedLines
#### discountLine
- does: DiscountPolicy.discount
#### rateLine
- does: VatRate
#### priceLine
- does: LineAmounts

### totalInvoice
- does: InvoiceSummation

### checkVatNumberRequirement
- does: BuyerVatNumberRequirement
- if it fails: the process fails

### saveInvoice
- does: InvoiceStore.save
- needs: InvoiceSavePermitted
- if it fails: the process fails

`VatNumberStatus` has two producers, `checkVatNumber` and `assumeNoVatNumber`, and never both: each runs on its own
path. Nothing is changed before `saveInvoice`, and a failed `saveInvoice` has changed nothing, so no failure needs an
inverse.

## Facts
- BuyerId: value text
- BuyerKind: choice of business, consumer
  - business: a company or a self-employed person buying for the business
  - consumer: a private person
- BuyerCountry: value text
- VatNumber: value text
- InvoiceDate: value date
- InvoiceLines: list of InvoiceLine
- InvoiceLine: record of description text, category LineCategory, quantity whole number,
  unitPrice amount in RUR
- LineCategory: choice of books, food, standard
  - books: a book, printed or electronic
  - food: food and non-alcoholic drinks
  - standard: any product that is neither a book nor food
- VatNumberStatus: choice of invalid, valid
- LineDiscount: value amount in RUR
- LineVatTreatment: record of rate rate, reverseCharge yes or no
- PricedLine: record of net amount in RUR, rate rate, vat amount in RUR, gross amount in RUR,
  reverseCharge yes or no
- PricedLines: list of PricedLine
- InvoiceTotals: record of net amount in RUR, vat amount in RUR, gross amount in RUR, reverseCharge yes or no
- InvoiceSavePermitted: permission
- SavedInvoice: record of number InvoiceNumber
- InvoiceNumber: value text

## Named values
- RUR: currency, smallest amount 0.01
- Ruritania: "RR"
- VatNumberLimit: 15 000.00 RUR

Above VatNumberLimit a business buyer must have a valid VAT number.

## Rules

These rules come from the Ruritanian VAT regulation.

### NoVatNumber
- kind: exclusive table
- gives: VatNumberStatus
- from: Ruritanian VAT Act, art. 7

| # | VatNumberStatus |
|---|-----------------|
| 1 | invalid         |

A buyer who gives no VAT number is treated like a buyer whose number is not valid. This table asks nothing: it has no
condition column and one answer.

#### Examples
| VatNumberStatus |
|-----------------|
| invalid         |

### VatRate
- kind: first-match table
- gives: LineVatTreatment
- chosen by: InvoiceDate
- from: Ruritanian VAT Act, art. 12

#### valid 2026-01-01 to further notice
| # | BuyerKind | BuyerCountry  | InvoiceLine.category | VatNumberStatus | rate | reverseCharge |
|---|-----------|---------------|----------------------|-----------------|------|---------------|
| 1 | business  | not Ruritania | any                  | valid           | 0%   | yes           |
| 2 | any       | any           | books                | any             | 5%   | no            |
| 3 | any       | any           | food                 | any             | 8%   | no            |
| 4 | any       | any           | any                  | any             | 23%  | no            |

#### valid the beginning to 2025-12-31
| # | BuyerKind | BuyerCountry  | InvoiceLine.category | VatNumberStatus | rate | reverseCharge |
|---|-----------|---------------|----------------------|-----------------|------|---------------|
| 1 | business  | not Ruritania | any                  | valid           | 0%   | yes           |
| 2 | any       | any           | books                | any             | 8%   | no            |
| 3 | any       | any           | food                 | any             | 8%   | no            |
| 4 | any       | any           | any                  | any             | 23%  | no            |

The table that applies is the one whose validity contains the InvoiceDate, whenever the invoice is processed.

#### Examples
| InvoiceDate | BuyerKind | BuyerCountry | InvoiceLine.category | VatNumberStatus | rate | reverseCharge |
|-------------|-----------|--------------|----------------------|-----------------|------|---------------|
| 2025-12-20  | business  | "DE"         | standard             | valid           | 0%   | yes           |
| 2025-12-20  | business  | "RR"         | standard             | valid           | 23%  | no            |
| 2025-12-20  | consumer  | "RR"         | books                | invalid         | 8%   | no            |
| 2025-12-20  | consumer  | "RR"         | food                 | invalid         | 8%   | no            |
| 2026-03-01  | business  | "DE"         | books                | valid           | 0%   | yes           |
| 2026-03-01  | business  | "DE"         | standard             | invalid         | 23%  | no            |
| 2026-03-01  | consumer  | "RR"         | books                | invalid         | 5%   | no            |
| 2026-03-01  | consumer  | "RR"         | food                 | invalid         | 8%   | no            |

### LineAmounts
- kind: formulas
- gives: PricedLine
- from: Ruritanian VAT Act, art. 15
- net: `InvoiceLine.quantity * InvoiceLine.unitPrice - LineDiscount`, exact
- rate: `LineVatTreatment.rate`, exact
- vat: `net * rate`, rounded half up to 0.01
- gross: `net + vat`, exact
- reverseCharge: `LineVatTreatment.reverseCharge`, exact

This rule runs once for each line, so each line's VAT is rounded on its own.

#### Examples
| InvoiceLine.quantity | InvoiceLine.unitPrice | LineDiscount | LineVatTreatment.rate | LineVatTreatment.reverseCharge | net        | rate | vat       | gross      | reverseCharge |
|----------------------|-----------------------|--------------|-----------------------|--------------------------------|------------|------|-----------|------------|---------------|
| 1                    | 0.50 RUR              | 0.00 RUR     | 5%                    | no                             | 0.50 RUR   | 5%   | 0.03 RUR  | 0.53 RUR   | no            |
| 2                    | 100.00 RUR            | 0.00 RUR     | 0%                    | yes                            | 200.00 RUR | 0%   | 0.00 RUR  | 200.00 RUR | yes           |
| 3                    | 9.99 RUR              | 0.00 RUR     | 23%                   | no                             | 29.97 RUR  | 23%  | 6.90 RUR  | 36.86 RUR  | no            |
| 10                   | 5.00 RUR              | 5.00 RUR     | 23%                   | no                             | 45.00 RUR  | 23%  | 10.35 RUR | 55.35 RUR  | no            |

### InvoiceSummation
- kind: formulas
- gives: InvoiceTotals
- from: Ruritanian VAT Act, art. 15
- net: `sum of PricedLines.net`, exact
- vat: `sum of PricedLines.vat`, exact
- gross: `sum of PricedLines.gross`, exact
- reverseCharge: `any of PricedLines.reverseCharge`, exact

Totals are sums of the already rounded line amounts. Nothing is rounded again.

#### Examples

Each line in the first column is written as net, rate, vat, gross, reverseCharge.

| PricedLines                                                                         | net        | vat      | gross      | reverseCharge |
|-------------------------------------------------------------------------------------|------------|----------|------------|---------------|
| (29.97 RUR, 23%, 6.89 RUR, 36.86 RUR, no), (0.50 RUR, 5%, 0.03 RUR, 0.53 RUR, no)   | 30.47 RUR  | 6.92 RUR | 37.39 RUR  | no            |
| (200.00 RUR, 0%, 0.00 RUR, 200.00 RUR, yes), (0.50 RUR, 5%, 0.03 RUR, 0.53 RUR, no) | 200.50 RUR | 0.03 RUR | 200.53 RUR | yes           |

### BuyerVatNumberRequirement
- kind: first-match table
- gives: InvoiceSavePermitted
- from: Ruritanian VAT Act, art. 21

| # | BuyerKind | VatNumberStatus | InvoiceTotals.gross | InvoiceSavePermitted             |
|---|-----------|-----------------|---------------------|----------------------------------|
| 1 | business  | invalid         | over VatNumberLimit | fails with MissingBuyerVatNumber |
| 2 | any       | any             | any                 | granted                          |

#### Examples
| BuyerKind | VatNumberStatus | InvoiceTotals.gross | InvoiceSavePermitted             |
|-----------|-----------------|---------------------|----------------------------------|
| business  | invalid         | 15 000.00 RUR       | granted                          |
| business  | invalid         | 20 000.00 RUR       | fails with MissingBuyerVatNumber |
| business  | valid           | 20 000.00 RUR       | granted                          |
| consumer  | invalid         | 20 000.00 RUR       | granted                          |

## Contract

### Adapter VatRegistry
#### check
- takes: BuyerCountry, VatNumber
- gives: VatNumberStatus
- can fail with: RegistryUnavailable
- effect: none

### Company rule DiscountPolicy
The company decides discounts. The regulation does not.
#### discount
- takes: BuyerKind, InvoiceLine
- gives: LineDiscount
- can fail with: none
- effect: none

##### Examples
Any implementation must give these results.

| BuyerKind | InvoiceLine.category | InvoiceLine.quantity | InvoiceLine.unitPrice | LineDiscount |
|-----------|----------------------|----------------------|-----------------------|--------------|
| business  | standard             | 1                    | 5.00 RUR              | 0.00 RUR     |
| business  | standard             | 10                   | 5.00 RUR              | 5.00 RUR     |
| consumer  | books                | 10                   | 5.00 RUR              | 0.00 RUR     |

### Adapter InvoiceStore
#### save
- takes: BuyerId, InvoiceDate, PricedLines, InvoiceTotals
- gives: SavedInvoice
- can fail with: InvoiceNotSaved
- effect: changes the stored invoices
- inverse: cannot be undone
- at most once per: BuyerId, InvoiceDate, PricedLines

## Invariants

`else: problem` refuses the request in the input check. An invariant without `else` never refuses a request: the rules
and calls are tested against it.

### DiscountWithinLine
- for: each InvoiceLine of InvoiceLines
- must hold: `InvoiceLine.quantity * InvoiceLine.unitPrice >= LineDiscount`

### ForeignBusinessGivesVatNumber
- when: BuyerKind is business and `BuyerCountry != Ruritania`
- must hold: VatNumber is present
- else: problem VatNumberMissing

### InvoiceNumberGiven
- must hold: `SavedInvoice.number != ""`

### DiscountNotNegative
- for: each InvoiceLine of InvoiceLines
- must hold: `LineDiscount >= 0.00 RUR`

### ReverseChargeOnlyAbroad
- when: InvoiceTotals.reverseCharge is yes
- must hold: `BuyerCountry != Ruritania`

### TotalsAddUp
- must hold: `InvoiceTotals.net + InvoiceTotals.vat = InvoiceTotals.gross`
