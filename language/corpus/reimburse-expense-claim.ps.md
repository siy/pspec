---
ps: 1.0-pre.1
kind: use case
state: final
origin: authored
confirmed-by: nobody, design example
---
# Reimburse expense claim

An employee claims the costs of a business trip. Each expense line is converted to RUR, compared with the tax-free
limit of Ruritania (a fictional country), and reduced to that limit. The claim is stored, its receipts are archived,
and the claim is either scheduled for payout and marked as scheduled, or sent to a manager. The limits and the
conversion rule belong to the regulation. Who must approve belongs to the company.

## Trigger
- started by: request
- gives: ClaimMadeAt
- aspect: EmployeeSession gives EmployeeId

## Input
- tripDestination: choice, required else TripDestinationUnknown becomes TripDestination
- receipts: list of text, required, at least one else ReceiptsMissing becomes ReceiptRefs
- lines: list, required, at least one else LinesMissing becomes ExpenseLines

### Each ExpenseLine of lines
- date: date, required else ExpenseDateMissing becomes ExpenseLine.date
- category: choice, required else CategoryUnknown becomes ExpenseLine.category
- units: whole number, required else UnitsMissing, at least 1 and at most 366 else UnitsOutOfRange becomes ExpenseLine.units
- amount: decimal number, required else AmountMissing, at least 0.01 else AmountNotPositive becomes ExpenseLine.amount
- currency: text, required, exactly 3 upper-case letters else CurrencyMalformed becomes ExpenseLine.currency

## On invalid input
- fails with: InvalidInput
- problems reported: all of them

## Output
- fact: ReimbursementDecision
- claim: SavedClaim.id
- route: ApprovalRoute
- totalReimbursable: ClaimTotals.reimbursable
- totalExcess: ClaimTotals.excess
- reducedLines: ExcessLines

## Failures
- InvalidInput: carries problems
- RateUnavailable: carries line position of ExpenseLine, currency ExpenseLine.currency, date ExpenseLine.date
- ClaimTooLarge
- ClaimNotSaved
- ReceiptsNotArchived
- PayoutNotScheduled
- ClaimNotMarked
  The payout is scheduled, and the claim could not be marked as scheduled.
- ApprovalNotRequested

## Steps

A step without an `if it fails` line fails the process when it fails. The changes already made are then undone, the
latest first, each by its `inverse`. Once a change that cannot be undone is in place, nothing more is undone: what was done is
recorded for a person to finish.

### For each ExpenseLine of ExpenseLines, collected as AssessedLines

#### classifyCurrency
- does: LineCurrency

#### useParRate
- runs when: CurrencyKind is local
- does: ParRate

#### findStoredRate
- runs when: CurrencyKind is foreign
- does: RateStore.find
- if it fails: try fetchOfficialRate

#### fetchOfficialRate
- runs when: as fallback
- does: CentralBank.rateOn
- if it fails: try fetchPreviousRate

#### fetchPreviousRate
- runs when: as fallback
- does: CentralBank.lastRateBefore

#### convertLine
- does: LineInRur

#### limitLine
- does: ReimbursementLimit

#### assessLine
- does: LineAssessment

### totalClaim
- does: ClaimSummation

### listExcessLines
- does: ExcessSelection

### decideRoute
- does: ApprovalPolicy.route

### saveClaim
- does: ClaimStore.insertClaim
- needs: ExcessAtMostReimbursable

### saveClaimLines
- does: ClaimStore.insertLines

### archiveReceipts
- does: ReceiptArchive.store

### schedulePayout
- runs when: ApprovalRoute is automatic
- does: Payroll.schedulePayout
- needs: ClaimLinesSaved, ReceiptsArchived

Neither payroll nor the inbox can be undone, and saving the lines and archiving can still fail, so both come first.

### markClaimScheduled
- runs when: ApprovalRoute is automatic
- does: ClaimStore.markScheduled
- if it fails: the process fails and is recorded

### requestApproval
- runs when: ApprovalRoute is manager
- does: ApprovalInbox.request
- needs: ClaimLinesSaved, ReceiptsArchived

## Facts
- ClaimMadeAt: value date and time in UTC
- EmployeeId: value text
- TripDestination: choice of abroad, domestic
  - abroad: any part of the trip is outside Ruritania
  - domestic: the whole trip is inside Ruritania
- ReceiptRefs: list of ReceiptRef
- ReceiptRef: value text
- ExpenseLines: list of ExpenseLine
- ExpenseLine: record of date date, category ExpenseCategory, units whole number, amount decimal number,
  currency text
- ExpenseCategory: choice of local transport, lodging, meals
  - local transport: taxi, bus or train at the destination; one unit is one day
  - lodging: a hotel or other place to sleep; one unit is one night
  - meals: food and drink during the trip; one unit is one day
- CurrencyKind: choice of foreign, local
- ExchangeRate: value exchange rate to RUR
- LineAmountInRur: value amount in RUR
- LineCap: value amount in RUR
- AssessedLine: record of line whole number, amountInRur amount in RUR, allowed amount in RUR,
  reimbursable amount in RUR, excess amount in RUR
- AssessedLines: list of AssessedLine
- ClaimTotals: record of reimbursable amount in RUR, excess amount in RUR, lines whole number
- ExcessLines: list of AssessedLine
- ApprovalRoute: choice of automatic, manager
  - automatic: nobody has to approve; the claim goes straight to payroll
  - manager: the employee's manager must approve first
- SavedClaim: record of id ClaimId
- ClaimId: value text
- ClaimLinesSaved: reference, the lines of the claim are stored
- ReceiptsArchived: reference, the receipts are in the archive
- PayoutScheduled: reference, the payout is planned
- ApprovalRequested: reference, the manager has the claim to decide on

## Named values
- Par: exchange rate to RUR, 1
- RUR: currency, smallest amount 0.01

## Rules

These rules come from the Ruritanian Income Tax Act.

### LineCurrency
- kind: exclusive table
- gives: CurrencyKind
- from: Ruritanian Income Tax Act, art. 31

| # | ExpenseLine.currency | CurrencyKind |
|---|----------------------|--------------|
| 1 | "RUR"                | local        |
| 2 | not "RUR"            | foreign      |

#### Examples
| ExpenseLine.currency | CurrencyKind |
|----------------------|--------------|
| "EUR"                | foreign      |
| "RUR"                | local        |

### ParRate
- kind: formulas
- from: Ruritanian Income Tax Act, art. 31
- ExchangeRate: `Par`, exact

### LineInRur
- kind: formulas
- from: Ruritanian Income Tax Act, art. 31
- LineAmountInRur: `ExpenseLine.amount * ExchangeRate`, rounded half up to 0.01

The rule runs once for each line, so each line is rounded on its own.

#### Examples
| ExpenseLine.amount | ExchangeRate | LineAmountInRur |
|--------------------|--------------|-----------------|
| 19.99              | 4.3215       | 86.39 RUR       |
| 75                 | 1            | 75.00 RUR       |
| 100                | 4.5678       | 456.78 RUR      |

### ReimbursementLimit
- kind: exclusive table
- gives: LineCap
- chosen by: ExpenseLine.date
- from: Ruritanian Income Tax Act, art. 33

#### valid 2026-01-01 to further notice
| # | TripDestination | ExpenseLine.category | LineCap    |
|---|-----------------|----------------------|------------|
| 1 | abroad          | local transport      | 70.00 RUR  |
| 2 | abroad          | lodging              | 650.00 RUR |
| 3 | abroad          | meals                | 90.00 RUR  |
| 4 | domestic        | local transport      | 40.00 RUR  |
| 5 | domestic        | lodging              | 400.00 RUR |
| 6 | domestic        | meals                | 60.00 RUR  |

#### valid the beginning to 2025-12-31
| # | TripDestination | ExpenseLine.category | LineCap    |
|---|-----------------|----------------------|------------|
| 1 | abroad          | local transport      | 70.00 RUR  |
| 2 | abroad          | lodging              | 650.00 RUR |
| 3 | abroad          | meals                | 85.00 RUR  |
| 4 | domestic        | local transport      | 40.00 RUR  |
| 5 | domestic        | lodging              | 400.00 RUR |
| 6 | domestic        | meals                | 55.00 RUR  |

A claim sent in January for a dinner in December uses the December limit.

#### Examples
| ExpenseLine.date | TripDestination | ExpenseLine.category | LineCap    |
|------------------|-----------------|----------------------|------------|
| 2025-12-30       | abroad          | local transport      | 70.00 RUR  |
| 2025-12-30       | abroad          | lodging              | 650.00 RUR |
| 2025-12-30       | abroad          | meals                | 85.00 RUR  |
| 2025-12-30       | domestic        | local transport      | 40.00 RUR  |
| 2025-12-30       | domestic        | lodging              | 400.00 RUR |
| 2025-12-30       | domestic        | meals                | 55.00 RUR  |
| 2026-03-02       | abroad          | local transport      | 70.00 RUR  |
| 2026-03-02       | abroad          | lodging              | 650.00 RUR |
| 2026-03-02       | abroad          | meals                | 90.00 RUR  |
| 2026-03-02       | domestic        | local transport      | 40.00 RUR  |
| 2026-03-02       | domestic        | lodging              | 400.00 RUR |
| 2026-03-02       | domestic        | meals                | 60.00 RUR  |

### LineAssessment
- kind: formulas
- gives: AssessedLine
- from: Ruritanian Income Tax Act, art. 33
- line: `position of ExpenseLine`, exact
- amountInRur: `LineAmountInRur`, exact
- allowed: `LineCap * ExpenseLine.units`, exact
- reimbursable: `min(amountInRur, allowed)`, exact
- excess: `amountInRur - reimbursable`, exact

#### Examples
| position of ExpenseLine | ExpenseLine.units | LineAmountInRur | LineCap    | line | amountInRur | allowed      | reimbursable | excess    |
|-------------------------|-------------------|-----------------|------------|------|-------------|--------------|--------------|-----------|
| 1                       | 1                 | 75.00 RUR       | 60.00 RUR  | 1    | 75.00 RUR   | 60.00 RUR    | 60.00 RUR    | 15.00 RUR |
| 2                       | 2                 | 456.78 RUR      | 650.00 RUR | 2    | 456.78 RUR  | 1 300.00 RUR | 456.78 RUR   | 0.00 RUR  |

### ClaimSummation
- kind: formulas
- gives: ClaimTotals
- from: Ruritanian Income Tax Act, art. 34
- reimbursable: `sum of AssessedLines.reimbursable`, exact
- excess: `sum of AssessedLines.excess`, exact
- lines: `count of AssessedLines`, exact

Each line in the first column is written as line, amountInRur, allowed, reimbursable, excess.

#### Examples
| AssessedLines                                                                                        | reimbursable | excess    | lines |
|------------------------------------------------------------------------------------------------------|--------------|-----------|-------|
| (1, 75.00 RUR, 60.00 RUR, 60.00 RUR, 15.00 RUR), (2, 456.78 RUR, 1 300.00 RUR, 456.78 RUR, 0.00 RUR) | 516.78 RUR   | 15.00 RUR | 2     |

### ExcessSelection
- kind: formulas
- from: Ruritanian Income Tax Act, art. 34
- ExcessLines: `AssessedLines where excess is over 0.00 RUR`, exact

#### Examples
| AssessedLines                                                                                        | ExcessLines                                     |
|------------------------------------------------------------------------------------------------------|-------------------------------------------------|
| (1, 50.00 RUR, 60.00 RUR, 50.00 RUR, 0.00 RUR)                                                       | empty                                           |
| (1, 75.00 RUR, 60.00 RUR, 60.00 RUR, 15.00 RUR), (2, 456.78 RUR, 1 300.00 RUR, 456.78 RUR, 0.00 RUR) | (1, 75.00 RUR, 60.00 RUR, 60.00 RUR, 15.00 RUR) |

## Contract
- reconciliation: ReconciliationLog.record

### Adapter RateStore
#### find
- takes: ExpenseLine.date, ExpenseLine.currency
- gives: ExchangeRate
- can fail with: RateNotStored
- effect: none

### Adapter CentralBank
#### rateOn
- takes: ExpenseLine.date, ExpenseLine.currency
- gives: ExchangeRate
- can fail with: RateNotPublished, RateUnavailable
- effect: none
#### lastRateBefore
- takes: ExpenseLine.date, ExpenseLine.currency
- gives: ExchangeRate
- can fail with: RateUnavailable
- effect: none

### Company rule ApprovalPolicy

The company decides who approves a claim. The regulation does not.

#### route
- takes: ClaimTotals
- gives: ApprovalRoute
- can fail with: none
- effect: none

##### Examples
| ClaimTotals.reimbursable | ClaimTotals.excess | ClaimTotals.lines | ApprovalRoute |
|--------------------------|--------------------|-------------------|---------------|
| 516.78 RUR               | 15.00 RUR          | 2                 | automatic     |
| 2 500.00 RUR             | 0.00 RUR           | 4                 | manager       |

### Adapter ClaimStore
#### insertClaim
- takes: EmployeeId, TripDestination, ClaimTotals
- gives: SavedClaim
- can fail with: ClaimNotSaved
- effect: changes the stored claims
#### insertLines
- takes: AssessedLines, SavedClaim
- gives: ClaimLinesSaved
- can fail with: ClaimNotSaved
- effect: changes the stored lines of claims
#### markScheduled
- takes: SavedClaim, PayoutScheduled
- can fail with: ClaimNotMarked
- effect: changes the state of the claim
- inverse: cannot be undone
- at most once per: SavedClaim
#### remove
- takes: SavedClaim
- can fail with: none
- effect: changes the stored claims

### Adapter ReceiptArchive
#### store
- takes: ReceiptRefs, SavedClaim
- gives: ReceiptsArchived
- can fail with: ReceiptsNotArchived
- effect: changes the archived receipts
- inverse: discard
- at most once per: SavedClaim
#### discard
- takes: ReceiptsArchived
- can fail with: none
- effect: changes the archived receipts

### Adapter Payroll
#### schedulePayout
- takes: ClaimTotals, SavedClaim
- gives: PayoutScheduled
- can fail with: PayoutNotScheduled
- effect: changes the planned payouts
- inverse: cannot be undone
- at most once per: SavedClaim

### Adapter ApprovalInbox
#### request
- takes: ClaimTotals, SavedClaim
- gives: ApprovalRequested
- can fail with: ApprovalNotRequested
- effect: changes what waits for the manager
- inverse: cannot be undone
- at most once per: SavedClaim

### Adapter ReconciliationLog
#### record
- takes: Unfinished
- can fail with: none
- effect: changes the list of what a person has to finish

### Transaction StoreClaim
- of: ClaimStore.insertClaim, ClaimStore.insertLines
- inverse: ClaimStore.remove

The head of the claim and its lines are stored together or not at all.

## Invariants

### BigClaimReviewed
- when: `ClaimTotals.lines > 10`
- must hold: ApprovalRoute is manager

### CategoryWithinYear
- for: ExpenseLines grouped by ExpenseLine.category
- must hold: `sum of ExpenseLines.units <= 366`
- else: problem CategoryOverYear

### DomesticInRur
- for: each ExpenseLine of ExpenseLines
- when: TripDestination is domestic
- must hold: `ExpenseLine.currency = "RUR"`
- else: problem DomesticInForeignCurrency

### ExcessAtMostReimbursable
- must hold: `ClaimTotals.reimbursable >= ClaimTotals.excess`
- else: fails with ClaimTooLarge

### ExcessAddsUp
- must hold: `ClaimTotals.excess = sum of ExcessLines.excess`

### ExpenseNotInFuture
- for: each ExpenseLine of ExpenseLines
- must hold: `day of ClaimMadeAt in "Europe/Ruritania" >= ExpenseLine.date`
- else: problem ExpenseInFuture

### LineClaimedOnce
- for: ExpenseLines grouped by ExpenseLine.date, ExpenseLine.category
- must hold: `count of ExpenseLines <= 1`
- else: problem LineClaimedTwice

### LocalRateIsPar
- for: each ExpenseLine of ExpenseLines
- when: CurrencyKind is local
- must hold: `ExchangeRate = Par`

### MealOnWorkday
- for: each ExpenseLine of ExpenseLines
- when: ExpenseLine.category is meals
- must hold: `weekday of ExpenseLine.date <= friday`
- else: problem MealOnWeekend

### TransportByTheDay
- for: each ExpenseLine of ExpenseLines
- when: ExpenseLine.category is local transport or lodging
- must hold: `ExpenseLine.units <= 60`
- else: problem StayTooLong

### RatePositive
- for: each ExpenseLine of ExpenseLines
- must hold: `ExchangeRate > 0`

### ReceiptCitedOnce
- for: ReceiptRefs grouped by ReceiptRef
- must hold: `count of ReceiptRefs <= 1`
- else: problem ReceiptCitedTwice

### ReimbursedWithinLimit
- for: each ExpenseLine of ExpenseLines
- must hold: `ExpenseLine.units * LineCap >= AssessedLine.reimbursable`

### EnoughReceipts
- must hold: `count of ReceiptRefs >= count of ExpenseLines`
- else: problem TooFewReceipts
