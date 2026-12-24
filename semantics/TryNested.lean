import Nested
import Try

/-!
Random processes in which a step runs another random process. The tool looks at each file alone, and at what goes in and out. So
this also asks whether that is enough: are the two together always well-formed? Then it compares as `Try.lean` does, and counts
how many have what is hard.
-/

open PS

namespace TryNested

open Try

def renamed (one other : Fact) (s : Step) : Step :=
  let to x := if x == one then other else x
  { s with
    uses := s.uses.map to
    gives := s.gives.map to
    replaces := s.replaces.map to
    effect := match s.effect with
      | .change facts => .change (facts.map to)
      | other => other }

/-- The inner process gives what the runner gives, and one of its steps that always runs uses up what the runner uses up. -/
def nest (outer inner : Process) (runner : Nat) : Gen (Option Nested) := do
  let some r := outer[runner]? | return none
  let sure := (List.range inner.length).filter fun i => at? inner i fun s => s.conditions.isEmpty && s.fallback == none && s.instead == none
  if r.instead != none || r.fallback != none || sure.isEmpty then return none
  let last := sure.getLastD 0
  -- What goes in is not given again inside. Other names may be the same, and mean something else.
  let own (x : Fact) : Fact := if r.uses.contains x then { x with name := x.name ++ "'" } else x
  let inner := inner.map fun s => (s.uses ++ s.gives).foldl (fun s x => renamed x (own x) s) s
  let some gave := (inner[last]?.bind (·.gives.head?)) | return none
  let user := sure[← below sure.length]?.getD 0
  let mut result : Process := []
  for (s, i) in inner.zipIdx do
    let s := (r.gives.head?.map fun out => renamed gave out s).getD s
    let asked ← r.uses.filterM fun x => return !r.replaces.contains x && (← oneIn 2)
    let s := { s with uses := (s.uses ++ asked).eraseDups }
    if i == user && !r.replaces.isEmpty then
      let effect ← match s.effect with
        | .nothing => pure (.change r.replaces)
        | .change facts => if ← oneIn 2 then pure (.change (facts ++ r.replaces)) else pure s.effect
        | .forGood => pure .forGood
      result := result ++ [{ s with uses := s.uses ++ r.replaces, replaces := s.replaces ++ r.replaces, effect }]
    else
      result := result ++ [s]
  return some { outer, runner, inner := result, taken := r.uses, given := r.gives }

/-- What the tool looks at: each file alone, and that nothing that goes in is given again inside. -/
def accepted (n : Nested) : Bool :=
  wellFormed n.outer && wellFormed n.inner && at? n.outer n.runner fun r => n.inner.all fun s => !meet r.uses s.gives

def nested (size : Nat) : Gen (Option Nested) := do
  for _ in List.range 100 do
    let outer ← process size
    let inner ← process (1 + (← below 3))
    let some n ← nest outer inner (← below size) | continue
    if accepted n && n.opened.length <= 6 then return some n
  return none

def make (seed : Nat) : Option Nested := ((nested (2 + seed % 3)).run (mkStdGen seed)).1

def runnerIs (n : Nested) (f : Step → Bool) : Bool := at? n.outer n.runner f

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
