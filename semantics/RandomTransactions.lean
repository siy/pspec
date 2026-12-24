import Transactions
import Try

/-! Random processes with transactions, for `TryTransactions.lean` and `Compare.lean`. -/

open PS

namespace TryTransactions

open Try

/-- Two steps become one transaction, under the conditions of the first; what a later step used up of it comes back. -/
def pair (p : Process) : Gen Calls := do
  let plain : Calls := p.map fun s => { step := s }
  if p.length < 3 then return plain
  let i ← below (p.length - 1)
  let j := min (p.length - 1) (i + 1 + (← below 2))
  let some s := p[i]? | return plain
  let calls : Calls := plain.zipIdx.map fun (c, k) =>
    if k == i || k == j then { step := { c.step with conditions := s.conditions }, within := some "T" } else c
  let mut kept := calls.given "T"
  let mut result : Calls := []
  for c in calls do
    let back := c.step.replaces.filter kept.contains
    if c.within.isNone && !back.isEmpty && !c.step.isForGood then
      kept := kept ++ c.step.gives
      result := result ++ [{ c with step := { c.step with effect := .change (c.step.restores ++ back).eraseDups } }]
    else
      result := result ++ [c]
  return result

/-- The first well-formed one of many. `simple` leaves out what cannot be had. -/
def calls (size : Nat) (simple : Process → Process := id)
    (fits : Calls → Bool := fun _ => true) : Gen Calls := do
  for _ in List.range 200 do
    let p ← pair (simple (← process size))
    if p.wellFormed && p.any (·.within.isSome) && fits p then return p
  return []

end TryTransactions
