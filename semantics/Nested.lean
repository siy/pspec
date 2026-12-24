import Transactions

/-!
# Steps that run another specification

From outside such a step is like a call: it runs to its end, and is undone as one. So as long as nothing fails inside, nothing
new has to be said. When a step inside fails, the outer process fails too, and the inner steps stand in the place of the step
that runs them: they wait for all it waits for, and who waits for it waits for all of them.
-/

namespace PS

/-- `outer` runs `inner` at its step `runner`. Both mean the same by the facts in `taken`, which go in. The facts in `given` come
out: outside they have the same name, but inside they are its own, because outside another step may give them on other ways. All
other names of `inner` are its own too. -/
structure Nested where
  outer : Process
  runner : Nat
  inner : Process
  taken : List Fact
  given : List Fact
deriving Repr

namespace Nested

def named (n : Nested) (x : Fact) : Fact := if n.taken.contains x then x else { x with name := "inner/" ++ x.name }

/-- What the runner waited for is done. -/
def started : Fact := { name := "inner started" }

/-- An inner step is done. -/
def finished : Fact := { name := "inner finished" }

/-- An inner step runs only when the runner does. A fallback does so anyway, because the step that tries it does. -/
def insideStep (n : Nested) (runner s : Step) : Step :=
  { name := s.name
    uses := s.uses.map n.named
    gives := s.gives.map n.named ++ s.gives.filter n.given.contains
    replaces := s.replaces.map n.named
    effect := match s.effect with
      | .change facts => .change (facts.map n.named)
      | other => other
    conditions := (if s.fallback == none then runner.conditions else []) ++ s.conditions.map fun c => { c with fact := n.named c.fact }
    fallback := s.fallback.map fun x => { x with name := "inner/" ++ x.name }
    instead := s.instead.map fun x => { x with name := "inner/" ++ x.name }
    waits := started :: s.waits.map n.named
    ends := finished :: s.ends.map n.named }

def outsideStep (n : Nested) (j : Nat) (s : Step) : Step :=
  { s with
    ends := if feeds n.outer j n.runner then started :: s.ends else s.ends
    waits := if feeds n.outer n.runner j then finished :: s.waits else s.waits }

/-- The inner steps in the place of the runner. -/
def opened (n : Nested) : Process :=
  n.outer.zipIdx.flatMap fun (s, j) => if j == n.runner then n.inner.map (n.insideStep s) else [n.outsideStep j s]

/-- What the tool refuses, or sees to by putting the steps in order. Something else is tried when the runner fails: then only what
`inner` did is undone, and nothing here is needed. -/
def wellFormed (n : Nested) : Bool :=
  PS.wellFormed n.outer && PS.wellFormed n.inner && PS.wellFormed n.opened && at? n.outer n.runner (·.instead == none)

end Nested

/-- The reader is told what is done when a step inside fails: what is undone reaches across both. -/
theorem nested_is_right {n : Nested} (hn : n.wellFormed = true) (w : World) (ended : List Nat) (f : Nat) (fails : Nat → Bool)
    (hh : History n.opened w ended) (hf : mayStart n.opened w ended f = true) (hi : at? n.opened f (·.instead == none) = true) :
    (derive n.opened f).read (succeeded n.opened w ended) fails = (ending n.opened (succeeded n.opened w ended) fails).read := by
  unfold Nested.wellFormed at hn
  simp only [Bool.and_eq_true] at hn
  exact derivation_is_right n.opened hn.1.2 w ended f fails hh hf hi

/-- No inner step starts before what the runner waits for has ended. -/
theorem inner_waits {n : Nested} {w : World} {ended : List Nat} {m c j : Nat} {r s t : Step} (hh : History n.opened w ended)
    (hm : n.opened[m]? = some (n.outsideStep j s)) (hc : n.opened[c]? = some (n.insideStep r t))
    (fed : feeds n.outer j n.runner = true) (hne : m ≠ c) (hr : runs n.opened w m = true) (h : c ∈ ended) : m ∈ ended :=
  waited_for hh (both?_iff.mpr ⟨_, _, hm, hc, by simp [Nested.outsideStep, Nested.insideStep, fed, meet]⟩) hne hr h

/-- Nothing that waits for the runner starts before every inner step that runs has ended. -/
theorem outer_waits {n : Nested} {w : World} {ended : List Nat} {m c j : Nat} {r s t : Step} (hh : History n.opened w ended)
    (hm : n.opened[m]? = some (n.insideStep r t)) (hc : n.opened[c]? = some (n.outsideStep j s))
    (fed : feeds n.outer n.runner j = true) (hne : m ≠ c) (hr : runs n.opened w m = true) (h : c ∈ ended) : m ∈ ended :=
  waited_for hh (both?_iff.mpr ⟨_, _, hm, hc, by simp [Nested.outsideStep, Nested.insideStep, fed, meet]⟩) hne hr h

end PS
