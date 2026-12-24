import Each

/-!
Random plans with `For each`, written out for lists of random length, and random ways through them: does the reader expect what is
done?
-/

open PS

namespace TryEach

abbrev Gen := StateM StdGen

def below (n : Nat) : Gen Nat := modifyGet fun g => let (x, g) := stdNext g; ((x / 7) % n, g)

def oneIn (n : Nat) : Gen Bool := return (← below n) == 0

def some? (n : Nat) (all : List α) : Gen (List α) := all.filterM fun _ => oneIn n

/-- The steps before `i` may be used; nearly all rules are kept, and what is not is thrown away. -/
def planned (i : Nat) (loop : Option Loop) (earlier : Plan) : Gen Planned := do
  let list := loop.map (·.list)
  let last := earlier.getLast?.filter (·.loop == loop)
  let fallback := last.isSome && (← oneIn 4)
  let same := (← oneIn 4) || fallback && !(← oneIn 4)
  let gives := match last with
    | some s => if same then s.step.gives else [{ name := s!"F{i}", list }]
    | none => [{ name := s!"F{i}", list }]
  let density ← below 4
  let mut uses := []
  for x in (earlier.flatMap (·.step.gives)).eraseDups do
    if !gives.contains x && (← below 4) <= density then uses := uses ++ [x]
  let likely ← some? 2 (uses.filter fun x => loop.isNone || x.list == list)
  let replaces := if ← oneIn 3 then [] else likely.take 1
  let restores ← some? 2 replaces
  let asked : Fact := if ← oneIn 2 then "A" else { name := "K", list }
  let answer := if ← oneIn 2 then "x" else "y"
  let condition := if fallback || !(← oneIn 3) then none else some ⟨asked, answer⟩
  let effect ← match ← below 7 with
    | 0 => pure (if replaces.isEmpty then .nothing else .change restores)
    | 1 => pure .forGood
    | _ => pure (.change restores)
  let tag : Fact := { name := s!"s{i}", list }
  return { loop, step := { name := s!"s{i}", uses, gives, replaces, effect, condition, fallback := if fallback then some tag else none } }

def once (size : Nat) : Gen Plan := do
  let mut plan : Plan := []
  let mut loop : Option Loop := none
  for i in List.range size do
    if i == 0 || (← oneIn 3) then
      let list ← below 2
      loop := if ← oneIn 3 then none else some ⟨list, i⟩
    let this ← planned i loop plan
    if let some tag := this.step.fallback then
      plan := plan.modify (i - 1) fun s => { s with step := { s.step with instead := some tag } }
    plan := plan ++ [this]
  return withWaits plan

def plan (size : Nat) : Gen Plan := do
  for _ in List.range 200 do
    let t ← once size
    if t.any (·.loop.isSome) && wellFormedPlan t then return t
  return []

/-- One random way until nothing can start, or until some step fails. -/
partial def walk (p : Process) (w : World) (ended : List Nat) : Gen (List (List Nat)) := do
  let ready := (List.range p.length).filter (mayStart p w ended)
  if ready.isEmpty then return [ended]
  let k := ready[← below ready.length]!
  return ended :: (← walk p w (k :: ended))

def world (p : Process) : Gen World := do
  let asked := (p.filterMap (·.condition.map (·.fact))).eraseDups
  let xs ← some? 2 asked
  let failing ← some? 2 (List.range p.length)
  return { answer := fun x => if xs.contains x then "x" else "y", fails := failing.contains }

def check (derive : Plan → Nat → Told) (t : Plan) : Gen (Nat × Option String) := do
  let mut checked := 0
  for _ in List.range 6 do
    let (one, two) := (← below 4, ← below 4)
    let count := fun l => if l == 0 then one else two
    let all := nodes t count
    let p := writtenOut t count
    let node i := all[i]?.getD (0, 0)
    let w ← world p
    for ended in ← walk p w [] do
      let done := succeeded p w ended
      for k in List.range p.length do
        if mayStart p w ended k && at? p k (·.instead == none) then
          for fails in [[], ← some? 2 done, done] do
            checked := checked + 1
            let told := (derive t (node k).1).readEach t count (done.map node) (fun n => fails.any (node · == n))
            let right := (ending p done fails.contains).read.map fun (a, b) => (a.map node, b.map node)
            if told != right then
              return (checked, some s!"{repr (node k)} fails after {repr (done.reverse.map node)}, undoing {repr (fails.map node)} fails, {one} and {two} items\n{repr t}\ntold {repr (derive t (node k).1)}\nread {repr told}\nright {repr right}")
  return (checked, none)

def run (derive : Plan → Nat → Told) (first count : Nat) : Nat × Option String := Id.run do
  let mut checked := 0
  for seed in List.range' first count do
    let ((n, wrong), _) := (do check derive (← plan (2 + seed % 5)) : Gen _).run (mkStdGen seed)
    checked := checked + n
    if let some text := wrong then return (checked, some s!"seed {seed}: {text}")
  return (checked, none)

/-- As if nothing were special about the other items. -/
def deriveForOneItem (t : Plan) (f : Nat) : Told := derive t.steps f

/-- Takes a step for done for all items because it is done for the one that fails. -/
def deriveTooSure (t : Plan) (f : Nat) : Told :=
  match deriveEach t f with
  | .undo parts stops => .undo (parts.map fun r => { r with certain := isDoneBy t.steps r.step f }) stops
  | told => told

/-- Forgets that a list may have no items: then nothing in a `For each` is done for sure. -/
def deriveForgettingEmpty (t : Plan) (f : Nat) : Told :=
  if ((possibleIn t f).filter fun i => at? t.steps i (·.isForGood)).any (isDoneBy t.steps · f) then .recorded else deriveEach t f

/-- Takes what a step of one `For each` used up for used up only by steps of that `For each`. -/
def deriveApart (t : Plan) (f : Nat) : Told :=
  match deriveEach t f with
  | .undo parts stops => .undo (parts.map fun r => { r with goneWith := r.goneWith.filter (·.all fun k => t.loop k == t.loop r.step) }) stops
  | told => told

/-- How many of the plans have what is hard. -/
def coverage (first count : Nat) : List (String × Nat) := Id.run do
  let plans := (List.range' first count).map fun seed => ((plan (2 + seed % 5)).run (mkStdGen seed)).1
  let some? (f : Plan → Nat → Nat → Bool) := (plans.filter fun t => (List.range t.length).any fun i => (List.range t.length).any (f t i)).length
  let users t i j := usesUp (Plan.steps t) j i
  return [("no plan", (plans.filter (·.isEmpty)).length),
    ("two loops", some? fun t i j => t.inLoop i && t.inLoop j && t.loop i != t.loop j),
    ("used up in the same loop", some? fun t i j => users t i j && t.inLoop i && t.loop i == t.loop j),
    ("used up in the next loop", some? fun t i j => users t i j && t.inLoop i && t.inLoop j && t.loop i != t.loop j),
    ("used up behind the loop", some? fun t i j => users t i j && t.inLoop i && !t.inLoop j),
    ("given back in the next loop", some? fun t i j => both? t.steps j i (fun r s => meet r.restores s.gives) && t.inLoop i && t.inLoop j && t.loop i != t.loop j),
    ("fallback in a loop", some? fun t i j => tries t.steps i j && t.inLoop i),
    ("asks for the item", some? fun t i _ => at? t.steps i fun s => !isShared s)]

end TryEach

def main (args : List String) : IO UInt32 := do
  let plans := (args.head?.bind String.toNat?).getD 2000
  let first := (args[1]?.bind String.toNat?).getD 0
  let (checked, wrong) := TryEach.run deriveEach first plans
  if let some text := wrong then
    IO.println text
    return 1
  IO.println s!"{plans} plans with For each, {checked} failures: the reader is always told what is done"
  for (name, derive) in [("forgets the other items", TryEach.deriveForOneItem), ("is sure of the other items", TryEach.deriveTooSure),
      ("forgets that a list may be empty", TryEach.deriveForgettingEmpty), ("forgets the next For each", TryEach.deriveApart)] do
    if (TryEach.run derive 0 500).2.isNone then
      IO.println s!"a derivation that {name} was not found out"
      return 1
  for (what, n) in TryEach.coverage first (min plans 500) do IO.println s!"  {what}: {n} of {min plans 500}"
  IO.println "four wrong derivations were found out, as they must be"
  return 0
