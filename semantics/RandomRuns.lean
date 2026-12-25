import EachRuns
import RandomNested
import RandomPlans

/-! Random plans in which a step runs a specification: one in a `For each`, or one that has a `For each`, or both. For `Compare.lean`. -/

open PS

namespace TryRuns

open Try

/-- Inside, a fact is that of the item. Elsewhere it means the list of all of them. -/
def seenAs (loops : List Loop) (x : Fact) : Fact :=
  if x.lists.isEmpty || x.lists == loops.map (·.list) then { name := x.name } else { name := x.name ++ "s" }

/-- Where the runner stands, and whether what it runs has a `For each`. -/
inductive Kind where
  | inLoop
  | hasLoop
  | both
deriving DecidableEq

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

/-- The inner `For each` that went through a list of its own goes through `list` now, that the runner is given; and one of its steps uses up
the items when the runner uses up the list. -/
def linked (list : Fact) (usedUp : Bool) (inner : TryEach.Written) : Gen (Option TryEach.Written) := do
  let some (number, item, _) := inner.loops.find? (·.2.1.name.startsWith "P") | return none
  let some old := item.lists.head? | return none
  let some new := list.lists.getLast? | return none
  let to (l : Nat) := if l == old then new else if l == new then old else l
  let fact (x : Fact) : Fact := { x with name := if x == item then list.name else x.name, lists := x.lists.map to }
  let mut plan : Plan := inner.plan.map fun s =>
    let step := withFacts fact s.step
    { loops := s.loops.map fun l => { l with list := to l.list }
      step := { step with conditions := step.conditions.map fun c => if c.fact == item then { c with fact := "A" } else { c with fact := fact c.fact } } }
  if usedUp then
    let users := (List.range plan.length).filter fun i => (plan.loops i).any (·.number == number)
      && at? plan.steps i fun s => s.changes && s.replaces.isEmpty && s.conditions.isEmpty && s.fallback == none && s.instead == none
    let some user := users[← below (max 1 users.length)]? | return none
    let back := (← below 100) < 70
    plan := plan.modify user fun s => { s with step := { s.step with
      uses := (fact item :: s.step.uses).eraseDups, replaces := [fact item]
      effect := if s.step.isForGood then .forGood else .change (if back then [fact item] else []) } }
  return some { plan, loops := inner.loops.map fun (number, x, y) => (number, fact x, fact y) }

/-- One of many tries. With `link`, a `For each` inside goes through a list that the runner is given. -/
def once (size : Nat) (kind : Kind) (link : Bool) (simple : Process → Process) : Gen (Option Runs) := do
  let within := kind != .hasLoop
  let t ← TryEach.writtenPlan size false
  let at_ ← below size
  let some c := t.plan[at_]? | return none
  if c.loops.isEmpty == within then return none
  let inner ← if kind == .inLoop then do
      let p ← simple <$> process (1 + (← below 3))
      pure ({ plan := p.map fun s => { step := s } } : TryEach.Written)
    else TryEach.writtenPlan (2 + (← below 3)) false
  -- Facts of a plan have other names inside, as lists and items cannot share them.
  let other (x : Fact) : Fact := if kind == .inLoop || !x.name.startsWith "F" then x else { x with name := "G" ++ (x.name.drop 1).toString }
  let inner : TryEach.Written :=
    { plan := inner.plan.map fun s => { s with step := withFacts other s.step }
      loops := inner.loops.map fun (number, x, collected) => (number, other x, other collected) }
  -- The runner may be given a list that a `For each` inside goes through.
  let lists := c.step.uses.filter fun x => x.lists.length == c.loops.length + 1 && (c.loops.map (·.list)).isPrefixOf x.lists
  let any ← below (max 1 lists.length)
  let list := if link then lists[any]? else none
  if link && list.isNone then return none
  -- Often it uses the list up, and mostly the inverse gives that back.
  let usesUp : Bool := (← below 100) < 60
  let back : Bool := (← below 100) < 70
  let c := match list, c.step.effect with
    | some x, .change _ => if usesUp then { c with step := { c.step with replaces := [x], effect := .change (if back then [x] else []) } } else c
    | _, _ => c
  let inner ← match list with
    | some x => do
      let some inner ← linked x (c.step.replaces.contains x) inner | return none
      pure inner
    | none => pure inner
  let isLinked (x : Fact) := list.any (·.name == x.name)
  let steps := inner.plan.steps
  let inside := inner.loops
  let worded := (t.plan.set at_ c).map fun s => withFacts (seenAs s.loops) s.step
  -- The item of a list that comes in is there from the start.
  let taken := (worded[at_]?.map (·.uses)).getD []
  let own (x : Fact) : Fact := if !isLinked x && taken.any (·.name == x.name ++ "s") then { x with name := x.name ++ "In" } else x
  let steps := steps.map (withFacts own)
  let inside := inside.map fun (number, x, collected) => (number, own x, own collected)
  let itself (x : Fact) := list.any fun y => x == seenAs c.loops y
  let worded := worded.modify at_ fun s => { s with replaces := s.replaces.filter (!itself ·) }
  let some n ← TryNested.nest worded steps at_ (fun i => (inner.plan.loops i).isEmpty) | return none
  -- What the runner gives has its name now, and no `For each` can go through it.
  if inside.any fun (_, x, _) => !isLinked x && !x.name.startsWith "P" && !n.inner.any (·.gives.contains x) then return none
  let incoming := (inside.map (·.2.1)).filter (·.name.startsWith "P")
  let changes := n.inner.any (·.changes)
  let r := c.step
  let effect := if !changes then .nothing else if r.changes then r.effect else .change []
  let outer := t.plan.set at_ { c with step := { r with effect, uses := (r.uses ++ incoming).eraseDups } }
  let plan : NestedPlan :=
    { outer := withWaits outer (t.loops.map fun (number, x, _) => (number, x))
      runner := at_
      inner := withWaits (n.inner.zipIdx.map fun (s, i) => { step := { s with ends := [], waits := [] }, loops := inner.plan.loops i })
        (inside.map fun (number, x, _) => (number, x))
      taken := (r.uses.map fun x => ((seenAs c.loops x).name, x)) ++ (if within then [] else incoming.flatMap fun x => [(x.name, x), (x.name ++ "s", x)])
        ++ (list.toList.map fun x => (x.name, x)) ++ [("A", { name := "A" }), ("B", { name := "B" })]
      given := r.gives.map fun x => ((seenAs c.loops x).name, x) }
  return some { plan, loops := t.loops, inside }

def runs (size : Nat) (kind : Kind) (simple : Process → Process) : Gen (Option Runs) := do
  let link := (← oneIn 2) && kind != .inLoop
  for i in List.range 3000 do
    -- there may be no such process of this size
    let some r ← once size kind (link && i < 2600) simple | continue
    if r.plan.wellFormed r.through && r.plan.inner.all (fun s => s.step.replaces.length <= 1 && s.step.restores.length <= 1) then return some r
  return none

end TryRuns
