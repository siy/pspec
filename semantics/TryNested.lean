import RandomNested

/-!
Random processes in which a step runs another random process. The tool looks at each file alone, and at what goes in and out. So
this also asks whether that is enough: are the two together always well-formed? Then it compares as `Try.lean` does, and counts
how many have what is hard.
-/

open PS

namespace TryNested

open Try

def hard : List (String × (Nested → Bool)) := [
  ("the inner one uses up a fact of the outer one", (runnerIs · (!·.replaces.isEmpty))),
  ("the runner has a condition", (runnerIs · (!·.conditions.isEmpty))),
  ("so has a step inside it", fun n => runnerIs n (!·.conditions.isEmpty) && n.inner.any (!·.conditions.isEmpty)),
  ("an inner step has a fallback", (·.inner.any (·.instead != none))),
  ("an outer step stands beside the runner", fun n => (List.range n.outer.length).any fun j =>
    j != n.runner && !before n.outer j n.runner && !before n.outer n.runner j),
  ("an outer step waits for the runner", fun n => (List.range n.outer.length).any (before n.outer n.runner ·))]

/-- As if the outer process did not matter: only what the inner one did is undone. -/
def deriveInnerOnly (n : Nested) (p : Process) (f : Nat) : Told :=
  match derive p f with
  | .recorded => .recorded
  | .undo parts stops => .undo (parts.filter fun r => n.runner <= r.step && r.step < n.runner + n.inner.length) stops

/-- Seats are held, then a payment with two steps of its own. -/
def payForSeat : Nested := {
  outer := [
    { name := "hold", gives := ["Seat"], effect := .change [] },
    { name := "pay", uses := ["Seat"], gives := ["Paid"], effect := .change [] }]
  runner := 1
  inner := [
    { name := "reserve", uses := ["Seat"], gives := ["Held"], effect := .change [] },
    { name := "capture", uses := ["Held"], gives := ["Paid"], replaces := ["Held"], effect := .change ["Held"] }]
  taken := ["Seat"], given := ["Paid"] }

end TryNested

open TryNested in
def main (args : List String) : IO UInt32 := do
  let processes := (args.head?.bind String.toNat?).getD 1000
  let first := (args[1]?.bind String.toNat?).getD 0
  let mut count := 0
  let mut all : List Nested := []
  for seed in List.range' first processes do
    let some n := make seed | continue
    all := n :: all
    if !n.wellFormed then
      IO.println s!"seed {seed}: each is well-formed, and the two together are not\n{repr n}\n{repr n.opened}"
      return 1
    let (more, wrong) := Try.check derive n.opened
    count := count + more
    if let some (f, done, failing) := wrong then
      IO.println s!"seed {seed}: {f} fails after {done.reverse}, and undoing {failing} fails\n{repr n}"
      return 1
  IO.println s!"{all.length} processes that run another one, {count} failures: the reader is always told what is done"
  for (name, has) in hard do
    IO.println s!"  {name}: {(all.filter has).length}"
  if !payForSeat.wellFormed || (Try.check derive payForSeat.opened).2.isSome then
    IO.println "wrong for the example"
    return 1
  if (Try.check (deriveInnerOnly payForSeat) payForSeat.opened).2.isNone then
    IO.println "a derivation that forgets the outer process was not found out"
    return 1
  IO.println "a derivation that forgets the outer process was found out, as it must be"
  return 0
