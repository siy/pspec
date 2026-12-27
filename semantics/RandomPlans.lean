import EachTransactions

/-! Random plans with `For each`, and random ways through them, for `TryEach.lean` and `Compare.lean`. -/

open PS

namespace TryEach

abbrev Gen := StateM StdGen

def below (n : Nat) : Gen Nat := modifyGet fun g => let (x, g) := stdNext g; ((x / 7) % n, g)

def oneIn (n : Nat) : Gen Bool := return (← below n) == 0

def some? (n : Nat) (all : List α) : Gen (List α) := all.filterM fun _ => oneIn n

/-- The steps before `i` may be used; nearly all rules are kept, and what is not is thrown away. -/
def planned (i : Nat) (loops : List Loop) (earlier : Plan) (inner : List Nat := []) : Gen Planned := do
  let lists := loops.map (·.list)
  let last := earlier.getLast?.filter (·.loops == loops)
  let fallback := last.isSome && (← oneIn 4)
  let same := (← oneIn 4) || fallback && !(← oneIn 4)
  -- A step may give a whole list.
  let whole ← oneIn 2
  let any ← below inner.length
  let new : Fact := { name := s!"F{i}", lists := lists ++ if whole then (inner[any]?).toList else [] }
  let gives := match last with
    | some s => if same then s.step.gives else [new]
    | none => [new]
  let density ← below 4
  let mut uses := []
  for x in (earlier.flatMap (·.step.gives)).eraseDups do
    if !gives.contains x && (← below 4) <= density then uses := uses ++ [x]
  let likely ← some? 2 (uses.filter (lists.isPrefixOf ·.lists))
  let many := 1 + (← below 2)
  let replaces := if ← oneIn 3 then [] else likely.take many
  let restores ← some? 2 replaces
  let near := 1 + (← below 2)
  let asked : Fact := if ← oneIn 2 then "A" else { name := "K", lists := lists.take near }
  let answer := if ← oneIn 2 then "x" else "y"
  let conditions := if fallback || !(← oneIn 3) then [] else [⟨asked, answer⟩]
  let effect ← match ← below 7 with
    | 0 => pure (if replaces.isEmpty then .nothing else .change restores)
    | 1 => pure .forGood
    | _ => pure (.change restores)
  let tag : Fact := { name := s!"s{i}", lists }
  return { loops, step := { name := s!"s{i}", uses, gives, replaces, effect, conditions, fallback := if fallback then some tag else none } }

/-- With `deep`, a `For each` may stand in another. -/
def once (size : Nat) (deep : Bool) : Gen Plan := do
  let mut plan : Plan := []
  let mut loops : List Loop := []
  for i in List.range size do
    if i == 0 || (← oneIn 3) then
      let list ← below 2
      let kept ← below (if deep then 3 else 1)
      loops := loops.take kept ++ if ← oneIn 3 then [] else [⟨list, i⟩]
    let this ← planned i loops plan (if deep || loops.isEmpty then [0, 1] else [])
    if let some tag := this.step.fallback then
      let onlySome ← oneIn 2
      plan := plan.modify (i - 1) fun s => { s with step := { s.step with instead := some tag, onlySome } }
    plan := plan ++ [this]
  return withWaits plan

def plan (size : Nat) (deep : Bool) : Gen Plan := do
  for _ in List.range 300 do
    let t ← once size deep
    if t.any (·.loops.length > if deep then 1 else 0) && wellFormedPlan t then return t
  return []

/-- Lists have up to three items, and up to two when they stand in another; which number it is depends on where they do. -/
def lengths : Gen Count := do
  let (one, two) := (← below 4, ← below 4)
  return fun above l =>
    let n := if l == 0 then one else two
    if above.isEmpty then n else (n + (above.map (·.2)).sum) % 3

/-- One random way until nothing can start, or until some step fails. -/
partial def walk (p : Process) (w : World) (ended : List Nat) : Gen (List (List Nat)) := do
  let ready := (List.range p.length).filter (mayStart p w ended)
  if ready.isEmpty then return [ended]
  let k := ready[← below ready.length]!
  return ended :: (← walk p w (k :: ended))

def world (p : Process) : Gen World := do
  let asked := (p.flatMap (·.conditions.map (·.fact))).eraseDups
  let xs ← some? 2 asked
  let failing ← some? 2 (List.range p.length)
  return { answer := fun x => if xs.contains x then "x" else "y", fails := failing.contains }

/-! ## Plans that can be written as a specification

A list is gone through once or more: one that comes in, one that a step gives as a whole, or what another `For each` collected. Such a list has its items one for one, so
here the last is the same list. Outside a `For each` only what it collects can be seen. -/

/-- A plan, and for each `For each`, by its number, what it goes through and what it collects. -/
structure Written where
  plan : Plan := []
  loops : List (Nat × Fact × Fact) := []

/-- `item` is a choice when it comes in, and then a step may ask for it. -/
def asking (item : Option Fact) (s : Planned) : Planned :=
  { s with step := { s.step with conditions := s.step.conditions.map fun c =>
      if c.fact.name != "K" then c else match item with
        | some x => if x.name.startsWith "P" then { c with fact := x } else { c with fact := "A" }
        | none => { c with fact := "A" } } }

/-- Often a change uses up the list or the item that it has, and mostly its inverse gives that back. -/
def usingUp (x : Option Fact) (s : Planned) : Gen Planned := do
  let usesUp : Bool := (← below 100) < 50
  let back : Bool := (← below 100) < 80
  match x, s.step.effect with
  | some x, .change _ => return if !usesUp then s else { s with step := { s.step with
      uses := (x :: s.step.uses).eraseDups, replaces := [x], effect := .change (if back then [x] else []) } }
  | _, _ => return s

/-- What waits for what is not said yet. -/
def written (size : Nat) : Gen Written := do
  let mut all : Written := {}
  let mut open_ : List Fact := [{ name := "P0", lists := [0] }, { name := "P1", lists := [1] }]
  while all.plan.length < size do
    let outside : Plan := all.plan.filter fun s => s.loops.isEmpty || s.step.gives.any fun x => all.loops.any (·.2.2 == x)
    let start := all.plan.length
    let many := 1 + (← below 3)
    let item := open_[← below open_.length]?
    let loops : List Loop := if ← oneIn 3 then [] else ((item.map Fact.lists).getD []).map (⟨·, start⟩)
    let item := if loops.isEmpty then none else item
    let lists := loops.map (·.list)
    -- Of the same list, only the item can be seen.
    let isOther (s : Planned) := loops.isEmpty || s.step.gives.all fun x => x.lists != lists || item == some x
    let seen := outside.filter fun s => if s.loops.isEmpty then isOther s else loops.isEmpty || s.lists != lists || s.step.gives.any (item == some ·)
    let mut steps : Plan := []
    for i in List.range (min many (size - start)) do
      let this := asking item (← planned (start + i) loops (seen ++ steps) (if loops.isEmpty || i > 0 then [2 + start + i] else []))
      let this := if i == 0 then { this with step := { this.step with fallback := none } } else this
      let took ← oneIn 2
      let this := match item with
        | some x => if took then { this with step := { this.step with uses := (x :: this.step.uses).eraseDups } } else this
        | none => this
      let this ← if loops.isEmpty then usingUp (open_.filter (!·.name.startsWith "P")).getLast? this
        else if i == 0 then usingUp (item.filter (!·.name.startsWith "P")) this else pure this
      if let some tag := this.step.fallback then
        let onlySome ← oneIn 2
        steps := steps.modify (i - 1) fun s => { s with step := { s.step with instead := some tag, onlySome } }
      steps := steps ++ [this]
    all := { all with plan := all.plan ++ steps }
    if loops.isEmpty then open_ := open_ ++ (steps.flatMap (·.step.gives.filter (!·.lists.isEmpty))).eraseDups
    if let some x := item then
      let given := steps.flatMap (·.step.gives.filter (·.lists == lists))
      let some collected := given[← below given.length]? | continue
      all := { all with loops := all.loops ++ [(start, x, collected)] }
      let again ← oneIn 2
      open_ := open_.filter (· != x) ++ (if again then [x, x, x] else []) ++ [collected]
  return all

/-- No transactions yet. What waits for what is worked out again behind the commits. -/
def single (t : Plan) : PlannedCalls := t.map fun s => { call := { step := { s.step with ends := [], waits := [] } }, loops := s.loops }

/-- Two steps that stand together become one transaction, under the conditions of the first; what a later step used up of it comes
back. -/
def paired (t : Plan) : Gen PlannedCalls := do
  let plain := single t
  let i ← below t.length
  let j := i + 1 + (← below 2)
  let (some s, some other) := (t[i]?, t[j]?) | return plain
  if s.loops != other.loops then return plain
  let calls : PlannedCalls := plain.zipIdx.map fun (c, k) =>
    if k == i || k == j then { c with call := { step := { c.call.step with conditions := s.step.conditions }, within := some "T" } } else c
  let mut kept := calls.calls.given "T"
  let mut result : PlannedCalls := []
  for c in calls do
    let step := c.call.step
    let back := step.replaces.filter kept.contains
    if c.call.within.isNone && !back.isEmpty && !step.isForGood then
      kept := kept ++ step.gives
      result := result ++ [{ c with call := { step := { step with effect := .change (step.restores ++ back).eraseDups } } }]
    else
      result := result ++ [c]
  return result

/-- With a transaction, if that can be had. -/
def writtenCalls (size : Nat) : Gen (Written × PlannedCalls) := do
  for _ in List.range 2000 do
    let t ← written size
    let p ← paired t.plan
    if p.any (·.call.within.isSome) && t.loops.any (fun _ => true) && p.wellFormed (t.loops.map fun (number, x, _) => (number, x)) then return (t, p)
  return ({}, [])

/-- One change gives a list, its items are used up one by one, and what comes of them as a whole; then another step can fail. -/
def isChain (t : Plan) : Bool :=
  let all := List.range t.length
  all.any fun i => t.depth i == 0 && all.any fun j => givesBack t.steps j i && t.depth j == 1
    && all.any fun k => givesBack t.steps k j && t.depth k == 0 && all.any fun f => k < f && !t.together k f

/-- With `any`, also one that is not well-formed, which the tool must not accept. With `chain`, one that has what comes up by chance too
seldom, if that can be had. -/
def writtenPlan (size : Nat) (any : Bool) (chain : Bool := false) : Gen Written := do
  for i in List.range 4000 do
    let t ← written size
    if t.loops.isEmpty || chain && i <= 3500 && !isChain t.plan then continue
    let plan := withWaits t.plan (t.loops.map fun (number, x, _) => (number, x))
    if any || wellFormedPlan plan then return { t with plan }
  return {}

end TryEach
