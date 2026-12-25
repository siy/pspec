import EachRuns
import RandomNested
import RandomPlans

/-! Random plans in which a step runs a specification: one in a `For each`, or one that has a `For each`. For `Compare.lean`. -/

open PS

namespace TryRuns

open Try

/-- Inside, a fact is that of the item. Elsewhere it means the list of all of them. -/
def seenAs (loop : Option Loop) (x : Fact) : Fact :=
  if x.list.isNone || x.list == loop.map (·.list) then { name := x.name } else { name := x.name ++ "s" }

/-- With facts as `to` calls them. -/
def withFacts (to : Fact → Fact) (s : Step) : Step :=
  { s with
    uses := s.uses.map to, gives := s.gives.map to, replaces := s.replaces.map to
    effect := match s.effect with
      | .change facts => .change (facts.map to)
      | other => other }

/-- `loops` are those of the outer plan, `inside` those of the inner one: number, item, and what is collected. -/
structure Runs where
  plan : NestedPlan
  loops : List (Nat × Fact × Fact)
  inside : List (Nat × Fact × Fact)

def Runs.through (r : Runs) : List (Nat × Fact) :=
  r.loops.map (fun (number, x, _) => (number, x)) ++ r.inside.map fun (number, x, _) => (r.plan.outer.length + number, r.plan.named x)

/-- The outer plan by itself. -/
def outerThrough (r : Runs) : List (Nat × Fact) := r.loops.map fun (number, x, _) => (number, x)

def innerThrough (r : Runs) : List (Nat × Fact) := r.inside.map fun (number, x, _) => (number, x)

/-- One of many tries. When `within`, the runner stands in a `For each`. -/
def once (size : Nat) (within : Bool) (simple : Process → Process) : Gen (Option Runs) := do
  let t ← TryEach.writtenPlan size false
  let at_ ← below size
  let some c := t.plan[at_]? | return none
  if c.loop.isSome != within then return none
  let inner ← if within then do
      let p ← simple <$> process (1 + (← below 3))
      pure ({ plan := p.map fun s => { step := s } } : TryEach.Written)
    else TryEach.writtenPlan (2 + (← below 3)) false
  -- Facts of a plan have other names inside, as lists and items cannot share them.
  let other (x : Fact) : Fact := if within || !x.name.startsWith "F" then x else { x with name := "G" ++ (x.name.drop 1).toString }
  let steps := inner.plan.steps.map (withFacts other)
  let inside := inner.loops.map fun (number, x, collected) => (number, other x, other collected)
  let worded := t.plan.map fun s => withFacts (seenAs s.loop) s.step
  -- The item of a list that comes in is there from the start.
  let taken := (worded[at_]?.map (·.uses)).getD []
  let own (x : Fact) : Fact := if taken.any (·.name == x.name ++ "s") then { x with name := x.name ++ "In" } else x
  let steps := steps.map (withFacts own)
  let inside := inside.map fun (number, x, collected) => (number, own x, own collected)
  let some n ← TryNested.nest worded steps at_ (fun i => (inner.plan.loop i).isNone) | return none
  -- What the runner gives has its name now, and no `For each` can go through it.
  if inside.any fun (_, x, _) => !x.name.startsWith "P" && !n.inner.any (·.gives.contains x) then return none
  let incoming := (inside.map (·.2.1)).filter (·.name.startsWith "P")
  let changes := n.inner.any (·.changes)
  let r := c.step
  let effect := if !changes then .nothing else if r.changes then r.effect else .change []
  let outer := t.plan.set at_ { c with step := { r with effect, uses := (r.uses ++ incoming).eraseDups } }
  let plan : NestedPlan :=
    { outer := withWaits outer (t.loops.map fun (number, x, _) => (number, x))
      runner := at_
      inner := withWaits (n.inner.zipIdx.map fun (s, i) => { step := { s with ends := [], waits := [] }, loop := inner.plan.loop i })
        (inside.map fun (number, x, _) => (number, x))
      taken := (r.uses.map fun x => ((seenAs c.loop x).name, x)) ++ incoming.flatMap (fun x => [(x.name, x), (x.name ++ "s", x)])
        ++ [("A", { name := "A" }), ("B", { name := "B" })]
      given := r.gives.map fun x => ((seenAs c.loop x).name, x) }
  return some { plan, loops := t.loops, inside }

def runs (size : Nat) (within : Bool) (simple : Process → Process) : Gen (Option Runs) := do
  for _ in List.range 400 do
    let some r ← once size within simple | continue
    if r.plan.wellFormed r.through && r.plan.inner.all (fun s => s.step.replaces.length <= 1 && s.step.restores.length <= 1) then return some r
  return none

end TryRuns
