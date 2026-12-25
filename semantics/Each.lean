import Derive

/-!
# `For each`

A plan has some steps in a `For each`, and one `For each` may stand in another. It does what the process does that has these steps
written out, once for each item. A reader is told of each step once; what is said of it holds for every item by itself.
-/

namespace PS

/-- Which `For each`, and which list it goes through. Two that go through one list have the same items. -/
structure Loop where
  list : Nat
  number : Nat
deriving DecidableEq, Repr

/-- `loops` has the `For each` that the step stands in, the outermost first. A step means by a fact the one of its own item, as far as
the lists of the fact are those that the step goes through, and from there on those of all items. -/
structure Planned where
  step : Step
  loops : List Loop := []
deriving Repr

abbrev Plan := List Planned

/-- How many are the same from the start. -/
def shared [DecidableEq α] : List α → List α → Nat
  | a :: one, b :: other => if a = b then shared one other + 1 else 0
  | _, _ => 0

def Planned.lists (s : Planned) : List Nat := s.loops.map (·.list)

namespace Plan

def steps (t : Plan) : Process := t.map (·.step)

def loops (t : Plan) (i : Nat) : List Loop := (t[i]?.map (·.loops)).getD []

def lists (t : Plan) (i : Nat) : List Nat := (t.loops i).map (·.list)

def depth (t : Plan) (i : Nat) : Nat := (t.loops i).length

/-- In how many `For each` both stand. -/
def sharedBy (t : Plan) (i j : Nat) : Nat := shared (t.loops i) (t.loops j)

/-- Both stand in some `For each`, or are the same step. -/
def together (t : Plan) (i j : Nat) : Bool := i == j || 0 < t.sharedBy i j

end Plan

/-- One item of each list that a step goes through, the outermost first. -/
abbrev Items := List Nat

/-- A step for its items. -/
abbrev Node := Nat × Items

/-- How many items a list has. It depends on the items that the list stands in; each is given with its own list, the outermost first. -/
abbrev Count := List (Nat × Nat) → Nat → Nat

/-- The same, for what stands in one item. -/
def Count.within (count : Count) (l a : Nat) : Count := fun above => count ((l, a) :: above)

/-! ## Written out -/

def itemsFor : Count → List Nat → List Items
  | _, [] => [[]]
  | count, l :: lists => (List.range (count [] l)).flatMap fun a => (itemsFor (count.within l (a + 1)) lists).map ((a + 1) :: ·)

/-- The first step that stands in the same `For each` as `i`, `d` further out not counted. -/
def Plan.start (t : Plan) (i d : Nat) : Nat := ((List.range i).find? fun j => d < t.sharedBy j i).getD i

/-- Where a node stands: where its outermost `For each` starts, for which item, where the next one starts in that, and so on. -/
def Plan.place (t : Plan) (i d : Nat) : Items → List Nat
  | [] => [i]
  | a :: items => t.start i d :: a :: t.place i (d + 1) items

/-- All steps for the first item, then all for the second. This is the position in which they are undone. -/
def nodes (t : Plan) (count : Count) : List Node :=
  ((List.range t.length).flatMap fun i => (itemsFor count (t.lists i)).map (i, ·)).mergeSort
    fun m n => decide (t.place m.1 0 m.2 ≤ t.place n.1 0 n.2)

/-- What a step says of its own item. -/
def ofItem (items : Items) (x : Fact) : Fact := { x with items := items.take x.lists.length }

/-- The list as a whole is there also when it has no items. -/
def allOf : Count → List Nat → List Items
  | _, [] => [[]]
  | count, l :: lists => [] :: (List.range (count [] l)).flatMap fun a => (allOf (count.within l (a + 1)) lists).map ((a + 1) :: ·)

/-- What is meant by a fact with these `lists` where `own` lists are gone through and `items` is the item. -/
def meantBy : Count → (own : List Nat) → Items → (lists : List Nat) → List Items
  | count, k :: own, a :: items, l :: lists =>
    if k = l then (meantBy (count.within l a) own items lists).map (a :: ·) else allOf count (l :: lists)
  | count, _, _, lists => allOf count lists

def meant (count : Count) (own : List Nat) (items : Items) (x : Fact) : List Fact :=
  (meantBy count own items x.lists).map fun b => { x with items := b }

/-- Who waits for the end of a step that stands in the same `For each` waits for the end for the same item. Of any other `For each`,
the end for all items is meant. -/
def Plan.awaited (t : Plan) (count : Count) (s : Planned) (items : Items) (x : Fact) : List Fact :=
  (t.filter (·.step.ends.contains x)).flatMap fun r =>
    let n := shared r.loops s.loops
    meant count (s.lists.take n) (items.take n) x

def Planned.forItem (t : Plan) (count : Count) (items : Items) (s : Planned) : Step :=
  { name := s.step.name
    uses := s.step.uses.flatMap (meant count s.lists items)
    gives := s.step.gives.flatMap (meant count s.lists items)
    replaces := s.step.replaces.flatMap (meant count s.lists items)
    effect := match s.step.effect with
      | .change facts => .change (facts.flatMap (meant count s.lists items))
      | other => other
    conditions := s.step.conditions.map fun c => { c with fact := ofItem items c.fact }
    fallback := s.step.fallback.map (ofItem items)
    instead := s.step.instead.map (ofItem items)
    waits := s.step.waits.flatMap (t.awaited count s items)
    ends := s.step.ends.map (ofItem items) }

def writtenOut (t : Plan) (count : Count) : Process :=
  (nodes t count).map fun n => (t[n.1]?.getD { step := { name := "" } }).forItem t count n.2

/-! ## What a reader is told -/

/-- The conditions are the same for all items. -/
def isShared (s : Step) : Bool := s.conditions.all (·.fact.lists.isEmpty)

/-- When `f` fails for some item, `i` is certainly done, for every item. In a `For each` of `f` nothing is certain, because the
other items may have come to any point. -/
def isDoneForAll (t : Plan) (i f : Nat) : Bool :=
  isDoneBy t.steps i f && !t.together i f && at? t.steps i isShared

/-- When `f` fails, `i` is certainly done for some item; a list may have none. -/
def isDoneForSure (t : Plan) (i f : Nat) : Bool :=
  isDoneBy t.steps i f && (t.loops i).isPrefixOf (t.loops f)

/-- In a `For each` of `f` every step may be done, for another item. -/
def possibleIn (t : Plan) (f : Nat) : List Nat :=
  (List.range t.length).filter fun i =>
    at? t.steps i (·.changes) &&
      (0 < t.sharedBy i f || i != f && !before t.steps f i && !isReplacedBy t.steps i f &&
        !(both? t.steps i f Step.excludes && at? t.steps i isShared))

/-- When `f` fails and something is to be said of `i`, that `k` is done need not be said. It must be said when `k` stands in a
`For each` in which `i` does not, because the list may have no items. -/
def isUnsaid (t : Plan) (i k f : Nat) : Bool := isDoneForAll t k f && (t.lists k).isPrefixOf (t.lists i)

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

/-- Seen from an item, a step means that step for the same item, as far as it stands in a `For each`. -/
def seenFrom (t : Plan) (items : Items) (k : Nat) : Node := (k, items.take (t.depth k))

/-- What a reader takes from one line, for one item. -/
def Reversal.holds (t : Plan) (done : List Node) (fails : Node → Bool) (items : Items) (r : Reversal) : Bool :=
  (r.certain || done.contains (seenFrom t items r.step)) && !r.goneWith.any (·.all fun k => done.contains (seenFrom t items k))
    && !r.backWith.any fun way => way.all (fun k => done.contains (seenFrom t items k)) && way.getLast?.any fun k => fails (seenFrom t items k)

/-- All items there are, and none, for lists without items. -/
def itemsOf (t : Plan) (count : Count) : List Items := ([] :: (nodes t count).map (·.2)).eraseDups

/-- The items for which a line about this step is read: its own, with all that they have in them. A step is undone only if that is so
for each of them. -/
def views (all : List Items) (n : Node) : List Items := all.filter (n.2.isPrefixOf ·)

/-- The steps of a `For each` stand together and are undone for the last item first. -/
def Told.readEach (t : Plan) (count : Count) (done : List Node) (fails : Node → Bool) : Told → Option (List Node × List Node)
  | .recorded => none
  | .undo parts stops =>
    if done.any fun n => stops.contains n.1 then none
    else
      let items := itemsOf t count
      let tried := (nodes t count).reverse.filter fun n => parts.any fun r => r.step == n.1 && (views items n).all (r.holds t done fails ·)
      some (tried.filter (!fails ·), tried.filter fails)

/-! ## What the tool refuses, or sees to -/

/-- A step gives and uses up only what belongs to its item, or a list in that. It asks for what belongs to its item, or to one that this
stands in. -/
def Planned.keepsToItsItem (s : Planned) : Bool :=
  (s.step.gives ++ s.step.replaces).all (s.lists.isPrefixOf ·.lists)
    && (s.step.ends ++ s.step.fallback.toList ++ s.step.instead.toList).all (·.lists == s.lists)
    && s.step.conditions.all (·.fact.lists.isPrefixOf s.lists)
    && (s.step.uses ++ s.step.gives ++ s.step.replaces ++ s.step.restores ++ s.step.ends ++ s.step.waits
      ++ s.step.fallback.toList ++ s.step.instead.toList ++ s.step.conditions.map (·.fact)).all (·.items == [])

/-- Who uses up what `i` gave, or what that one gave, and so on, stands in no more `For each` than the one before. -/
def Plan.goesNoDeeper (t : Plan) : Nat → Nat → Bool
  | 0, _ => true
  | n + 1, i => (List.range t.length).all fun j => !usesUp t.steps j i || t.depth j ≤ t.depth i && t.goesNoDeeper n j

/-- When a step further out has used up the items of a `For each`, those of what it gives are different ones. If they were used up one by
one, a reader could not know which are meant. -/
def Plan.mixesNoItems (t : Plan) : Bool :=
  (List.range t.length).all fun i => (List.range t.length).all fun j =>
    !usesUp t.steps j i || t.depth i ≤ t.depth j || t.goesNoDeeper t.length j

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
    !(among j && usesUp t.steps j i) || t.depth j ≤ t.depth i || !at? t.steps i (·.changes) || at? t.steps i (·.isForGood)
      || at? t.steps j (·.isForGood) || givesBack t.steps j i && comesBack t.steps among (fun _ => true) t.length j

/-- The steps alone are well-formed; those of a `For each` stand together, and every step says of all that come before it that it waits for
their end, also when a list has no items. A fallback stands in the same `For each`. -/
def wellFormedPlan (t : Plan) : Bool :=
  t.mixesNoItems && wellFormed t.steps && t.all (·.keepsToItsItem)
    && (List.range t.length).all fun i => (List.range t.length).all fun j =>
      (!tries t.steps i j || t.loops i == t.loops j) && (!feeds t.steps i j || i < j)
        && (!before t.steps i j || both? t.steps i j fun r s => meet r.ends s.waits)
        && (List.range t.length).all fun k => !(i < k && k < j) || t.sharedBy i j ≤ t.sharedBy i k

/-- Says in each step what it waits for, so that a `For each` starts when everything that some step in it needs is there, and ends
as a whole. `through` has for some of them, by number, the fact that others give and whose list it goes through. A
`For each` has no condition, so what one of its steps uses is waited for even when that step does not run. Only one that stands in
a specification runs under the conditions of the step that runs it: `under` has them, by the position of a step in the `For each`.
A step that excludes them never runs together with the `For each`, and is not waited for. -/
def withWaits (t : Plan) (through : List (Nat × Fact) := []) (under : Nat → List Condition := fun _ => []) : Plan :=
  let all := List.range t.length
  let apart k m := at? t.steps k fun r => r.conditions.any fun c => (under m).any fun d => c.fact == d.fact && c.case != d.case
  let list k m := through.any fun (number, x) => (t.loops m).any (·.number == number) && at? t.steps k (·.gives.contains x)
  let whole k m := t.loops k != t.loops m && both? t.steps k m fun r s => meet r.gives s.uses
  let fed := all.map fun k => all.map fun m => feeds t.steps k m || (list k m || whole k m) && !apart k m
  let feeds k m := ((fed[k]?.getD [])[m]?).getD false
  -- all that end or start as one, where `i` and `j` are not in the same `For each` any more
  let group i j := all.filter fun k => k == i || t.sharedBy i j < t.sharedBy i k
  let near := all.map fun i => all.map fun j => i != j && (group i j).any fun k => (group j i).any fun m => feeds k m
  let direct i j := ((near[i]?.getD [])[j]?).getD false
  let rec reach : Nat → Nat → Nat → Bool
    | 0, _, _ => false
    | d + 1, i, j => direct i j || all.any fun k => direct i k && reach d k j
  let ended i : Fact := { name := s!"end of {i}", lists := t.lists i }
  t.mapIdx fun j s => { s with step := { s.step with
    ends := [ended j]
    waits := (all.filter fun i => reach t.length i j).map ended } }

/-- The derivation for plans is right. -/
def Plan.IsRight (t : Plan) : Prop :=
  ∀ (count : Count) (w : World) (ended : List Nat) (k : Nat) (fails : Nat → Bool),
    let p := writtenOut t count
    let node i := (nodes t count)[i]?.getD (0, [])
    History p w ended → mayStart p w ended k = true → at? p k (·.instead == none) = true →
      ∀ failing : Node → Bool, (∀ i, i < p.length → failing (node i) = fails i) →
      (deriveEach t (node k).1).readEach t count ((succeeded p w ended).map node) failing =
        (ending p (succeeded p w ended) fails).read.map fun (order, failed) => (order.map node, failed.map node)

def PlanIsRight : Prop := ∀ (t : Plan), wellFormedPlan t = true → t.IsRight

end PS
