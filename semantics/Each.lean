import Derive

/-!
# `For each`

A plan has some steps in a `For each`. It does what the process does that has these steps written out, once for each item. A
reader is told of each step once; what is said of it holds for every item by itself.

One `For each` in another is left out so far.
-/

namespace PS

/-- Which `For each`, and which list it goes through. Two that go through one list have the same items. -/
structure Loop where
  list : Nat
  number : Nat
deriving DecidableEq, Repr

/-- A fact of an item names the list. A step in a `For each` through that list means the fact of its own item, any other step
means those of all items. -/
structure Planned where
  step : Step
  loop : Option Loop := none
deriving Repr

abbrev Plan := List Planned

namespace Plan

def steps (t : Plan) : Process := t.map (·.step)

def loop (t : Plan) (i : Nat) : Option Loop := t[i]?.bind (·.loop)

def inLoop (t : Plan) (i : Nat) : Bool := (t.loop i).isSome

/-- Both stand in the same `For each`, or are the same step. -/
def together (t : Plan) (i j : Nat) : Bool := i == j || t.inLoop i && t.loop i == t.loop j

end Plan

/-- A step for one item; the item is 0 outside. -/
abbrev Node := Nat × Nat

/-! ## Written out -/

/-- All steps for the first item, then all for the second. This is the position in which they are undone. -/
def nodes (t : Plan) (count : Nat → Nat) : List Node :=
  (List.range t.length).flatMap fun i =>
    match t.loop i with
    | none => [(i, 0)]
    | some l =>
      if (List.range i).any fun j => t.loop j == some l then []
      else (List.range (count l.list)).flatMap fun a =>
        ((List.range t.length).filter fun j => t.loop j == some l).map (·, a + 1)

def ofItem (a : Nat) (x : Fact) : Fact := if x.list.isSome then { x with item := a } else x

/-- The list as a whole is there also when it has no items. -/
def ofAll (count : Nat → Nat) (x : Fact) : List Fact :=
  match x.list with
  | none => [x]
  | some l => x :: (List.range (count l)).map fun a => { x with item := a + 1 }

def meant (count : Nat → Nat) (loop : Option Loop) (a : Nat) (x : Fact) : List Fact :=
  if x.list.isSome && x.list == loop.map (·.list) then [ofItem a x] else ofAll count x

def Planned.forItem (count : Nat → Nat) (a : Nat) (s : Planned) : Step :=
  { name := s.step.name
    uses := s.step.uses.flatMap (meant count s.loop a)
    gives := s.step.gives.flatMap (meant count s.loop a)
    replaces := s.step.replaces.flatMap (meant count s.loop a)
    effect := match s.step.effect with
      | .change facts => .change (facts.flatMap (meant count s.loop a))
      | other => other
    conditions := s.step.conditions.map fun c => { c with fact := ofItem a c.fact }
    fallback := s.step.fallback.map (ofItem a)
    instead := s.step.instead.map (ofItem a)
    waits := s.step.waits.flatMap (ofAll count)
    ends := s.step.ends.map (ofItem a) }

def writtenOut (t : Plan) (count : Nat → Nat) : Process :=
  (nodes t count).map fun n => (t[n.1]?.getD { step := { name := "" } }).forItem count n.2

/-! ## What a reader is told -/

/-- The conditions are the same for all items. -/
def isShared (s : Step) : Bool := s.conditions.all (·.fact.list.isNone)

/-- When `f` fails for some item, `i` is certainly done, for every item. In the `For each` of `f` nothing is certain, because the
other items may have come to any point. -/
def isDoneForAll (t : Plan) (i f : Nat) : Bool :=
  isDoneBy t.steps i f && !t.together i f && at? t.steps i isShared

/-- When `f` fails, `i` is certainly done for some item; a list may have none. -/
def isDoneForSure (t : Plan) (i f : Nat) : Bool :=
  isDoneBy t.steps i f && (!t.inLoop i || t.together i f)

/-- In the `For each` of `f` every step may be done, for another item. -/
def possibleIn (t : Plan) (f : Nat) : List Nat :=
  (List.range t.length).filter fun i =>
    at? t.steps i (·.changes) &&
      (t.inLoop i && t.together i f || i != f && !before t.steps f i && !isReplacedBy t.steps i f &&
        !(both? t.steps i f Step.excludes && at? t.steps i isShared))

/-- When `f` fails and something is to be said of `i`, that `k` is done need not be said. For a step outside it must be said of one in
a `For each`, because the list may have no items. -/
def isUnsaid (t : Plan) (i k f : Nat) : Bool := isDoneForAll t k f && (t.inLoop i || !t.inLoop k)

def deriveEach (t : Plan) (f : Nat) : Told :=
  let among := possibleIn t f
  let stops := among.filter fun i => at? t.steps i (·.isForGood)
  if stops.any (isDoneForSure t · f) then
    .recorded
  else
    let parts := among.reverse.filterMap fun i =>
      let ways := (removals t.steps among i).map (·.filter fun k => !isUnsaid t i k f)
      if stops.contains i || ways.contains [] then none
      else some { step := i, certain := isDoneForAll t i f, goneWith := ways, backWith := returns t.steps among i }
    .undo parts stops

/-- Seen from an item, a step means that step for the same item, or the one outside. -/
def seenFrom (t : Plan) (a k : Nat) : Node := (k, if t.inLoop k then a else 0)

/-- What a reader takes from one line, for one item. -/
def Reversal.holds (t : Plan) (done : List Node) (fails : Node → Bool) (a : Nat) (r : Reversal) : Bool :=
  (r.certain || done.contains (seenFrom t a r.step)) && !r.goneWith.any (·.all fun k => done.contains (seenFrom t a k))
    && !r.backWith.any fun way => way.all (fun k => done.contains (seenFrom t a k)) && way.getLast?.any fun k => fails (seenFrom t a k)

/-- All items there are; 0 is none, for lists without items. -/
def itemsOf (t : Plan) (count : Nat → Nat) : List Nat := (0 :: (nodes t count).map (·.2)).eraseDups

/-- The items for which a line about this step is read. What stands outside is undone only if that is so for every item. -/
def Plan.views (t : Plan) (items : List Nat) (n : Node) : List Nat := if t.inLoop n.1 then [n.2] else items

/-- The steps of a `For each` stand together and are undone for the last item first. -/
def Told.readEach (t : Plan) (count : Nat → Nat) (done : List Node) (fails : Node → Bool) : Told → Option (List Node × List Node)
  | .recorded => none
  | .undo parts stops =>
    if done.any fun n => stops.contains n.1 then none
    else
      let items := itemsOf t count
      let tried := (nodes t count).reverse.filter fun n => parts.any fun r => r.step == n.1 && (t.views items n).all (r.holds t done fails ·)
      some (tried.filter (!fails ·), tried.filter fails)

/-! ## What the tool refuses, or sees to -/

/-- A step in a `For each` gives and uses up only what belongs to its item, and asks for that or for what is the same for all. One
outside may give a whole list. -/
def Planned.keepsToItsItem (s : Planned) : Bool :=
  let own := s.loop.map (·.list)
  (s.loop.isNone || s.step.gives.all (·.list == own)) && s.step.ends.all (·.list == own)
    && s.step.fallback.all (·.list == own) && s.step.instead.all (·.list == own)
    && (s.loop.isNone || s.step.replaces.all (·.list == own))
    && s.step.conditions.all (fun c => c.fact.list.isNone || c.fact.list == own)
    && (s.step.uses ++ s.step.gives ++ s.step.replaces ++ s.step.restores ++ s.step.ends ++ s.step.waits).all (·.item == 0)
    && (s.step.fallback.toList ++ s.step.instead.toList ++ s.step.conditions.map (·.fact)).all (·.item == 0)

/-- Only steps outside use up what `i` gave, or what that one gave, and so on. -/
def Plan.staysOutside (t : Plan) : Nat → Nat → Bool
  | 0, _ => true
  | n + 1, i => (List.range t.length).all fun j => !usesUp t.steps j i || !t.inLoop j && t.staysOutside n j

/-- When a step outside has used up the items of a `For each`, those of what it gives are different ones. If they were used up one by
one, a reader could not know which are meant. -/
def Plan.mixesNoItems (t : Plan) : Bool :=
  (List.range t.length).all fun i => (List.range t.length).all fun j =>
    !usesUp t.steps j i || !t.inLoop i || t.inLoop j || t.staysOutside t.length j

/-- What uses up the change of `i` gives it back, and so does what uses that one up, and so on. Of these, only the steps in `among`
matter, and undoing one that is not `sure` can fail. -/
def comesBack (p : Process) (among : Nat → Bool) (sure : Nat → Bool := fun _ => true) : Nat → Nat → Bool
  | 0, _ => true
  | n + 1, i => (List.range p.length).all fun j => !(among j && usesUp p j i) || at? p j (·.isForGood)
      || givesBack p j i && sure j && comesBack p among sure n j

/-- Of one change that gave a whole list, the items can be used up one by one. Each must come back, because the change can only be
undone as a whole, and otherwise the other items would stay behind; what cannot be undone at all is for a person anyway. -/
def Plan.losesNoItem (t : Plan) (among : Nat → Bool := fun _ => true) : Bool :=
  (List.range t.length).all fun i => (List.range t.length).all fun j =>
    !(among j && usesUp t.steps j i) || t.inLoop i || !t.inLoop j || !at? t.steps i (·.changes) || at? t.steps i (·.isForGood)
      || at? t.steps j (·.isForGood) || givesBack t.steps j i && comesBack t.steps among (fun _ => true) t.length j

/-- The steps alone are well-formed; those of a `For each` stand together, and who waits for one of them waits for all of them, for
every item, also when the list has none. A fallback stands in the same `For each`. -/
def wellFormedPlan (t : Plan) : Bool :=
  t.mixesNoItems && wellFormed t.steps && t.all (·.keepsToItsItem)
    && (List.range t.length).all fun i => (List.range t.length).all fun j =>
      (!tries t.steps i j || t.loop i == t.loop j) && (!feeds t.steps i j || i < j)
        && (!(both? t.steps i j fun r s => meet r.ends s.waits) || !t.together i j)
        && (List.range t.length).all fun k =>
          (!(i < k && k < j && t.inLoop i && t.loop i == t.loop j) || t.loop k == t.loop i)
            && (!(before t.steps i j && !t.together i j && t.together j k) || both? t.steps i k fun r s => meet r.ends s.waits)
            && (!(before t.steps i j && !t.together i j && t.together i k) || both? t.steps k j fun r s => meet r.ends s.waits)

/-- Says in each step what it waits for, so that a `For each` starts when everything that some step in it needs is there, and ends
as a whole. `through` has for some of them, by number, the fact that others give and whose list it goes through. A
`For each` has no condition, so what one of its steps uses is waited for even when that step does not run. -/
def withWaits (t : Plan) (through : List (Nat × Fact) := []) : Plan :=
  let n := t.length
  let list k m := through.any fun (number, x) => (t.loop m).any (·.number == number) && at? t.steps k (·.gives.contains x)
  let whole k m := (t.inLoop k || t.inLoop m) && both? t.steps k m fun r s => meet r.gives s.uses
  let direct i j := !t.together i j && (List.range n).any fun k => (List.range n).any fun m =>
    t.together i k && t.together m j && (feeds t.steps k m || list k m || whole k m)
  let rec reach : Nat → Nat → Nat → Bool
    | 0, _, _ => false
    | d + 1, i, j => direct i j || (List.range n).any fun k => direct i k && reach d k j
  let ended i : Fact := { name := s!"end of {i}", list := (t.loop i).map (·.list) }
  t.mapIdx fun j s => { s with step := { s.step with
    ends := [ended j]
    waits := ((List.range n).filter fun i => reach n i j).map ended } }

/-- The derivation for plans is right. -/
def Plan.IsRight (t : Plan) : Prop :=
  ∀ (count : Nat → Nat) (w : World) (ended : List Nat) (k : Nat) (fails : Nat → Bool),
    let p := writtenOut t count
    let node i := (nodes t count)[i]?.getD (0, 0)
    History p w ended → mayStart p w ended k = true → at? p k (·.instead == none) = true →
      ∀ failing : Node → Bool, (∀ i, i < p.length → failing (node i) = fails i) →
      (deriveEach t (node k).1).readEach t count ((succeeded p w ended).map node) failing =
        (ending p (succeeded p w ended) fails).read.map fun (order, failed) => (order.map node, failed.map node)

def PlanIsRight : Prop := ∀ (t : Plan), wellFormedPlan t = true → t.IsRight

end PS
