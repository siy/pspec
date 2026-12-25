import RandomPlans

/-!
Random plans with `For each`, written out for lists of random length, and random ways through them: does the reader expect what is
done?
-/

open PS

namespace TryEach

def check (derive : Plan → Nat → Told) (t : Plan) : Gen (Nat × Option String) := do
  let mut checked := 0
  for _ in List.range 6 do
    let count ← lengths
    let all := nodes t count
    let p := writtenOut t count
    let node i := all[i]?.getD (0, [])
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
              return (checked, some s!"{repr (node k)} fails after {repr (done.reverse.map node)}, undoing {repr (fails.map node)} fails, {repr all}\n{repr t}\ntold {repr (derive t (node k).1)}\nread {repr told}\nright {repr right}")
  return (checked, none)

def run (derive : Plan → Nat → Told) (first count : Nat) : Nat × Option String := Id.run do
  let mut checked := 0
  for seed in List.range' first count do
    let ((n, wrong), _) := (do check derive (← plan (2 + seed % 5) (seed % 2 == 0)) : Gen _).run (mkStdGen seed)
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
  | .undo parts stops => .undo (parts.map fun r => { r with goneWith := r.goneWith.filter (·.all fun k => t.loops k == t.loops r.step) }) stops
  | told => told

/-- How many of the plans have what is hard. -/
def coverage (first count : Nat) : List (String × Nat) := Id.run do
  let plans := (List.range' first count).map fun seed => ((plan (2 + seed % 5) (seed % 2 == 0)).run (mkStdGen seed)).1
  let some? (f : Plan → Nat → Nat → Bool) := (plans.filter fun t => (List.range t.length).any fun i => (List.range t.length).any (f t i)).length
  let users t i j := usesUp (Plan.steps t) j i
  let inLoop (t : Plan) i := 0 < t.depth i
  return [("no plan", (plans.filter (·.isEmpty)).length),
    ("two loops", some? fun t i j => inLoop t i && inLoop t j && !t.together i j),
    ("a loop in a loop", some? fun t i j => t.together i j && t.depth i < t.depth j),
    ("used up in the same loop", some? fun t i j => users t i j && inLoop t i && t.loops i == t.loops j),
    ("used up in the next loop", some? fun t i j => users t i j && inLoop t i && inLoop t j && !t.together i j),
    ("used up behind the loop", some? fun t i j => users t i j && t.depth j < t.depth i),
    ("used up behind the loop, in another", some? fun t i j => users t i j && t.depth j < t.depth i && inLoop t j),
    ("used up one by one", some? fun t i j => users t i j && t.depth i < t.depth j && at? t.steps i (·.changes)),
    ("used up one by one, in a loop in a loop", some? fun t i j => users t i j && inLoop t i && t.depth i < t.depth j && at? t.steps i (·.changes)),
    ("used up one by one, and then behind the loop", some? fun t i j => users t i j && t.depth i < t.depth j && at? t.steps i (·.changes)
      && (List.range t.length).any fun k => users t j k && t.depth k < t.depth j),
    ("given back in the next loop", some? fun t i j => both? t.steps j i (fun r s => meet r.restores s.gives) && inLoop t i && inLoop t j && !t.together i j),
    ("fallback in a loop", some? fun t i j => tries t.steps i j && inLoop t i),
    ("asks for the item", some? fun t i _ => at? t.steps i fun s => !isShared s),
    ("asks for the item further out", some? fun t i _ => at? t.steps i fun s => s.conditions.any fun c => !c.fact.lists.isEmpty && c.fact.lists.length < t.depth i)]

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
