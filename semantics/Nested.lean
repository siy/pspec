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

def endOf (i : Nat) : Fact := { name := s!"inner end of {i}" }

/-- The inner step at `i` runs only when the runner does. A fallback does so anyway, because the step that tries it does. It waits
for all that it waits for when `inner` runs by itself, also by way of a step that the condition of the runner rules out. -/
def insideStep (n : Nested) (runner : Step) (i : Nat) (s : Step) : Step :=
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
    waits := started :: ((List.range n.inner.length).filter (before n.inner · i)).map endOf ++ s.waits.map n.named
    ends := finished :: endOf i :: s.ends.map n.named }

def outsideStep (n : Nested) (j : Nat) (s : Step) : Step :=
  { s with
    ends := if feeds n.outer j n.runner then started :: s.ends else s.ends
    waits := if feeds n.outer n.runner j then finished :: s.waits else s.waits }

/-- The inner steps in the place of the runner. -/
def opened (n : Nested) : Process :=
  n.outer.zipIdx.flatMap fun (s, j) => if j == n.runner then n.inner.zipIdx.map (fun (t, i) => n.insideStep s i t) else [n.outsideStep j s]

/-- What comes out may have been used up inside. Then nobody outside uses it up again. -/
def usedUpOnce (n : Nested) : Bool :=
  (List.range n.outer.length).all fun j => j == n.runner || either n.outer n.runner j
    || !at? n.outer j fun s => s.replaces.any fun x => n.given.contains x && n.inner.any (·.replaces.contains x)

/-- What the tool refuses, or sees to by putting the steps in order. Something else is tried when the runner fails: then only what
`inner` did is undone, and nothing here is needed. -/
def wellFormed (n : Nested) : Bool :=
  PS.wellFormed n.outer && PS.wellFormed n.inner && PS.wellFormed n.opened && at? n.outer n.runner (·.instead == none)
    && n.usedUpOnce

end Nested

/-- The reader is told what is done when a step inside fails: what is undone reaches across both. -/
theorem nested_is_right {n : Nested} (hn : n.wellFormed = true) (w : World) (ended : List Nat) (f : Nat) (fails : Nat → Bool)
    (hh : History n.opened w ended) (hf : mayStart n.opened w ended f = true) (hi : at? n.opened f (·.instead == none) = true) :
    (derive n.opened f).read (succeeded n.opened w ended) fails = (ending n.opened (succeeded n.opened w ended) fails).read := by
  unfold Nested.wellFormed at hn
  simp only [Bool.and_eq_true] at hn
  exact derivation_is_right n.opened hn.1.1.2 w ended f fails hh hf hi

/-- No inner step starts before what the runner waits for has ended. -/
theorem inner_waits {n : Nested} {w : World} {ended : List Nat} {m c i j : Nat} {r s t : Step} (hh : History n.opened w ended)
    (hm : n.opened[m]? = some (n.outsideStep j s)) (hc : n.opened[c]? = some (n.insideStep r i t))
    (fed : feeds n.outer j n.runner = true) (hne : m ≠ c) (hr : runs n.opened w m = true) (h : c ∈ ended) : m ∈ ended :=
  waited_for hh (both?_iff.mpr ⟨_, _, hm, hc, by simp [Nested.outsideStep, Nested.insideStep, fed, meet]⟩) hne hr h

/-- Nothing that waits for the runner starts before every inner step that runs has ended. -/
theorem outer_waits {n : Nested} {w : World} {ended : List Nat} {m c i j : Nat} {r s t : Step} (hh : History n.opened w ended)
    (hm : n.opened[m]? = some (n.insideStep r i t)) (hc : n.opened[c]? = some (n.outsideStep j s))
    (fed : feeds n.outer n.runner j = true) (hne : m ≠ c) (hr : runs n.opened w m = true) (h : c ∈ ended) : m ∈ ended :=
  waited_for hh (both?_iff.mpr ⟨_, _, hm, hc, by simp [Nested.outsideStep, Nested.insideStep, fed, meet]⟩) hne hr h

/-- Inside, everything stands in the order that `inner` has by itself. -/
theorem inner_keeps_order {n : Nested} {w : World} {ended : List Nat} {m c i j : Nat} {r s t : Step} (hh : History n.opened w ended)
    (hm : n.opened[m]? = some (n.insideStep r i s)) (hc : n.opened[c]? = some (n.insideStep r j t))
    (first : before n.inner i j = true) (hi : i < n.inner.length) (hne : m ≠ c) (hr : runs n.opened w m = true) (h : c ∈ ended) :
    m ∈ ended := by
  refine waited_for hh (both?_iff.mpr ⟨_, _, hm, hc, meet_iff.mpr ⟨Nested.endOf i, by simp [Nested.insideStep], ?_⟩⟩) hne hr h
  refine List.mem_cons_of_mem _ (List.mem_append.mpr (.inl ?_))
  exact List.mem_map.mpr ⟨i, List.mem_filter.mpr ⟨List.mem_range.mpr hi, first⟩, rfl⟩

end PS
