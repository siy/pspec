import EachRight
import Nested

/-!
# `For each`, and steps that run another specification

Two cases, and both come down to a plan:

- A step outside runs a specification that has a `For each`. When a step fails inside, the inner steps stand in the place of the
  one that runs them, as in `Nested.lean`, with the `For each` that they have.
- A step in a `For each` runs a specification without one. It is opened only for the item for which a step fails inside: for all
  others it is a step like any other, that ends as a whole and is undone as a whole. So for each item it is either opened or not,
  and the world says which.

A step in a `For each` that runs a specification with a `For each` would need items of items. That is left out.
-/

namespace PS

/-- `taken` has what goes in: the name that `inner` has for it, and the fact of `outer`. `given` has what comes out, in the same way. A `For each` in
`inner` that goes through a list of `outer` has the same number for the list. -/
structure NestedPlan where
  outer : Plan
  runner : Nat
  inner : Plan
  taken : List (String × Fact)
  given : List (String × Fact)
deriving Repr

namespace NestedPlan

def loop (n : NestedPlan) : Option Loop := n.outer.loop n.runner

/-- The `For each` of an inner step. -/
def loopOf (n : NestedPlan) (own : Option Loop) : Option Loop :=
  if n.loop.isSome then n.loop else own.map fun l => { l with number := n.outer.length + l.number }

def named (n : NestedPlan) (x : Fact) : Fact :=
  match n.taken.find? (·.1 == x.name) with
  | some (_, y) => y
  | none => { x with name := "inner/" ++ x.name, list := if n.loop.isSome then n.loop.map (·.list) else x.list }

/-- Whether the runner is opened for the item. -/
def opening (n : NestedPlan) (is : String) : List Condition :=
  if n.loop.isSome then [⟨{ name := "runner", list := n.loop.map (·.list) }, is⟩] else []

/-- The step of `outer` at `j` is done, and the runner waits for it. -/
def started (n : NestedPlan) (j : Nat) : Fact := { name := s!"before inner {j}", list := (n.outer.loop j).map (·.list) }

/-- The inner step at `i` is done. -/
def endOf (n : NestedPlan) (i : Nat) : Fact := { name := s!"inner end of {i}", list := (n.loopOf (n.inner.loop i)).map (·.list) }

def feeders (n : NestedPlan) : List Nat := (List.range n.outer.length).filter fun j => feeds n.outer.steps j n.runner

/-- As `Nested.insideStep`. What is waited for is given and used here, because in a plan `waits` means all items. -/
def insideStep (n : NestedPlan) (runner : Step) (i : Nat) (c : Planned) : Planned :=
  let s := c.step
  { loop := n.loopOf c.loop
    step :=
      { name := s.name
        uses := s.uses.map n.named ++ n.feeders.map n.started
          ++ ((List.range n.inner.length).filter (before n.inner.steps · i)).map n.endOf
        gives := s.gives.map n.named ++ (n.given.filter fun (name, _) => s.gives.any (·.name == name)).map (·.2) ++ [n.endOf i]
        replaces := s.replaces.map n.named
        effect := match s.effect with
          | .change facts => .change (facts.map n.named)
          | other => other
        conditions := (if s.fallback == none then n.opening "opened" ++ runner.conditions else [])
          ++ s.conditions.map fun c => { c with fact := n.named c.fact }
        fallback := s.fallback.map fun x => { x with name := "inner/" ++ x.name, list := (n.endOf i).list }
        instead := s.instead.map fun x => { x with name := "inner/" ++ x.name, list := (n.endOf i).list } } }

def outsideStep (n : NestedPlan) (j : Nat) (c : Planned) : Planned :=
  { c with step := { c.step with
      gives := c.step.gives ++ if n.feeders.contains j then [n.started j] else []
      uses := c.step.uses ++ if feeds n.outer.steps n.runner j then (List.range n.inner.length).map n.endOf else []
      waits := []
      ends := [] } }

/-- `through` is that of `withWaits`, for both. -/
def opened (n : NestedPlan) (through : List (Nat × Fact) := []) : Plan :=
  withWaits (through := through) <| n.outer.zipIdx.flatMap fun (c, j) =>
    if j == n.runner then
      (if n.loop.isSome then [{ c with step := { c.step with conditions := n.opening "whole" ++ c.step.conditions, waits := [], ends := [] } }] else [])
        ++ n.inner.zipIdx.map fun (s, i) => n.insideStep c.step i s
    else [n.outsideStep j c]

def usedUpOnce (n : NestedPlan) : Bool :=
  (List.range n.outer.length).all fun j => j == n.runner || either n.outer.steps n.runner j
    || !at? n.outer.steps j fun s => s.replaces.any fun x => n.given.any fun (name, y) => y == x && n.inner.any (·.step.replaces.any (·.name == name))

def wellFormed (n : NestedPlan) (through : List (Nat × Fact) := []) : Bool :=
  wellFormedPlan n.outer && wellFormedPlan n.inner && wellFormedPlan (n.opened through)
    && at? n.outer.steps n.runner (fun s => s.instead == none && s.fallback == none) && n.usedUpOnce
    && (n.loop.isNone || n.inner.all (·.loop.isNone))

/-- As `Plan.losesNoItem`, also when a step inside fails: then only the steps inside can have used up some of the items. -/
def losesNoItem (n : NestedPlan) (through : List (Nat × Fact) := []) : Bool :=
  let first := n.runner + if n.loop.isSome then 1 else 0
  n.outer.losesNoItem && n.inner.losesNoItem && (n.opened through).losesNoItem fun i => first ≤ i && i < first + n.inner.length

end NestedPlan

/-- The reader is told what is done, for lists of any length, when a step fails inside a specification that has a `For each`, or that
runs in one. This holds in every world, so also where the runner is opened for no other item than the one for which it fails. -/
theorem each_run_is_right {n : NestedPlan} {through : List (Nat × Fact)} (hn : n.wellFormed through = true) :
    (n.opened through).IsRight := by
  unfold NestedPlan.wellFormed at hn
  simp only [Bool.and_eq_true] at hn
  exact plan_is_right _ hn.1.1.1.2

end PS
