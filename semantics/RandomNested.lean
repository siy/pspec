import Nested
import Try

/-! Random processes in which a step runs another one, for `TryNested.lean` and `Compare.lean`. -/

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

/-- The inner process gives what the runner gives, and one of its steps that always runs uses up what the runner uses up. `can` says
which inner steps may be chosen for that. -/
def nest (outer inner : Process) (runner : Nat) (can : Nat → Bool := fun _ => true) : Gen (Option Nested) := do
  let some r := outer[runner]? | return none
  let sure := (List.range inner.length).filter fun i => can i && at? inner i fun s => s.conditions.isEmpty && s.fallback == none && s.instead == none
  if r.instead != none || r.fallback != none || sure.isEmpty then return none
  let last := sure.getLastD 0
  -- What goes in is not given again inside. Other names may be the same, and mean something else.
  let own (x : Fact) : Fact := if r.uses.contains x then { x with name := x.name ++ "Own" } else x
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

/-- What the tool looks at: each file alone, that nothing that goes in is given again inside, and that nothing is used up twice. -/
def accepted (n : Nested) : Bool :=
  wellFormed n.outer && wellFormed n.inner && n.usedUpOnce
    && at? n.outer n.runner fun r => n.inner.all fun s => !meet r.uses s.gives

/-- `simple` leaves out what cannot be had, and `fit` makes the two fit together. -/
def nested (size : Nat) (simple : Process → Process := id) (fit : Nested → Option Nested := some) : Gen (Option Nested) := do
  for _ in List.range 100 do
    let outer ← simple <$> process size
    let inner ← simple <$> process (1 + (← below 3))
    let some n := (← nest outer inner (← below size)).bind fit | continue
    if accepted n && n.opened.length <= 6 then return some n
  return none

def make (seed : Nat) : Option Nested := ((nested (2 + seed % 3)).run (mkStdGen seed)).1

def runnerIs (n : Nested) (f : Step → Bool) : Bool := at? n.outer n.runner f

end TryNested
