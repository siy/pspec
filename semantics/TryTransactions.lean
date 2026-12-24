import Transactions
import Try

/-!
Random processes with transactions, as `Try.lean` does it for others: every world, everything that can have happened, every step
failing. It also counts how many of them have what is hard, because a comparison that never meets it says nothing.
-/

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

/-- The first well-formed one of many. -/
def calls (size : Nat) : Gen Calls := do
  for _ in List.range 200 do
    let p ← pair (← process size)
    if p.wellFormed && p.any (·.within.isSome) then return p
  return []

def holdBoth : Calls := [
  { step := { name := "seat", gives := ["Seat"], effect := .change [] }, within := some "T" },
  { step := { name := "meal", gives := ["Meal"], effect := .change [] }, within := some "T" },
  { step := { name := "confirmSeat", uses := ["Seat"], gives := ["Seated"], replaces := ["Seat"], effect := .change ["Seat"] } },
  { step := { name := "confirmMeal", uses := ["Meal"], gives := ["Fed"], replaces := ["Meal"], effect := .change ["Meal"] } },
  { step := { name := "tell", uses := ["Seated", "Fed"] } }]

/-- As the tool was: it looks only at what the last call gave. -/
def deriveFromTheLast (p : Process) (f : Nat) : Told :=
  match derive p f, derive (p.map fun s => { s with gives := s.gives.drop (s.gives.length - 1) }) f with
  | .undo parts stops, .undo others _ => .undo (parts.map fun r => (others.find? (·.step == r.step)).getD r) stops
  | told, _ => told

/-- As if each call counted at once. -/
def early (p : Calls) : Process := p.map (·.step)

def hard : List (String × (Calls → Bool)) := [
  ("no process", (·.isEmpty)),
  ("something of the transaction is used up later", fun p => p.any fun c => c.within.isNone && !c.step.isForGood && meet c.step.replaces (p.given "T")),
  ("the transaction uses something up", fun p => !(p.commit "T").replaces.isEmpty),
  ("a step stands between the calls", fun p => ((p.dropWhile (·.within.isNone)).reverse.dropWhile (·.within.isNone)).any (·.within.isNone)),
  ("the transaction has a condition", fun p => !(p.commit "T").conditions.isEmpty)]

def make (seed : Nat) : Calls := ((calls (3 + seed % 3)).run (mkStdGen seed)).1

end TryTransactions

open TryTransactions in
def main (args : List String) : IO UInt32 := do
  let processes := (args.head?.bind String.toNat?).getD 1000
  let first := (args[1]?.bind String.toNat?).getD 0
  let mut count := 0
  for seed in List.range' first processes do
    let p := make seed
    let (n, wrong) := Try.check derive p.committed
    count := count + n
    if let some (f, done, failing) := wrong then
      IO.println s!"seed {seed}: {f} fails after {done.reverse}, and undoing {failing} fails\n{repr p}"
      return 1
  IO.println s!"{processes} processes with a transaction, {count} failures: the reader is always told what is done"
  let some := (List.range' first (min processes 500)).map make
  for (name, has) in hard do
    IO.println s!"  {name}: {(some.filter has).length} of {some.length}"
  if !holdBoth.wellFormed || (Try.check derive holdBoth.committed).2.isSome then
    IO.println "wrong for the example"
    return 1
  if (Try.check deriveFromTheLast holdBoth.committed).2.isNone then
    IO.println "a derivation that looks only at the last call was not found out"
    return 1
  IO.println "a derivation that looks only at the last call was found out, as it must be"
  return 0
