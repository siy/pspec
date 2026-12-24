import Derive

/-!
Random processes, every world, everything that can have happened, every step failing: does the reader expect what is done?
-/

open PS

namespace Try

abbrev Gen := StateM StdGen

def below (n : Nat) : Gen Nat := modifyGet fun g => let (x, g) := stdNext g; ((x / 7) % n, g)

def oneIn (n : Nat) : Gen Bool := return (← below n) == 0

def subsets : List Nat → List (List Nat)
  | [] => [[]]
  | k :: rest => (subsets rest).flatMap fun some => [some, k :: some]

def cases : List Condition := [⟨"A", "x"⟩, ⟨"A", "y"⟩, ⟨"B", "x"⟩]

/-- Every case of the two facts, and every choice of the steps with a fallback that fail. -/
def worlds (p : Process) : List World :=
  [("x", "x"), ("x", "y"), ("y", "x"), ("y", "y")].flatMap fun (a, b) =>
    (subsets ((List.range p.length).filter fun i => at? p i (·.instead != none))).map fun failing =>
      { answer := fun fact => if fact.name == "A" then a else b, fails := failing.contains }

/-- Sometimes the other way to get what the step before gives. A fact is used up once, or once in each of two ways. -/
def step (i : Nat) (earlier : List Step) (fallback : Bool) : Gen Step := do
  let last := earlier.getLast?.filter fun s =>
    s.condition.any (·.fact.name == "A") && (earlier.filter (·.gives == s.gives)).length == 1
  let (rarely, sometimes) := (← oneIn 4, ← oneIn 3)
  let other := if fallback then (if rarely then none else earlier.getLast?) else if sometimes then last else none
  let gives := (other.map (·.gives)).getD [s!"F{i}"]
  let behind := if fallback then (earlier.getLast?.map (·.gives)).getD [] else []
  let density ← below 5
  let mut uses := []
  for fact in (earlier.flatMap (·.gives)).eraseDups do
    if !gives.contains fact && !behind.contains fact && (← below 4) < density then uses := uses ++ [fact]
  let condition ← if fallback then pure none else match other.bind (·.condition) with
    | some c => pure (some { c with case := if c.case == "x" then "y" else "x" })
    | none => if ← oneIn 3 then pure cases[← below 3]? else pure none
  let this : Step := { name := s!"s{i}", uses, gives, condition, fallback := if fallback then some s!"s{i}" else none }
  let free := uses.filter fun x => (earlier.filter fun s => s.replaces.contains x).all fun s =>
    this.excludes s || fallback && earlier.getLast?.any (·.name == s.name)
  let replaces := if ← oneIn 2 then free.take 1 else []
  match ← below 8 with
  | 0 | 1 => return this
  | 2 => return { this with effect := .forGood, replaces }
  | _ => return { this with effect := .change (if ← oneIn 3 then [] else replaces), replaces }

/-- Sometimes a step is tried when the one before it fails; then it mostly gives the same. -/
def process (size : Nat) : Gen Process :=
  (List.range size).foldlM (init := []) fun p i => do
    let fallback := i > 0 && (← oneIn 3)
    let this ← step i p fallback
    let earlier := if fallback then p.modify (i - 1) fun s => { s with instead := some s!"s{i}" } else p
    return earlier ++ [this]

def some? (n : Nat) (facts : List Fact) : Gen (List Fact) :=
  facts.filterM fun _ => oneIn n

/-- Anything at all; most of it is not well-formed. -/
def wildStep (size i : Nat) : Gen Step := do
  let facts : List Fact := (List.range size).map fun i => s!"F{i}"
  let uses ← some? 2 facts
  let replaces ← some? 2 uses
  let condition ← if ← oneIn 3 then pure none else pure cases[← below 3]?
  let effect ← match ← below 6 with
    | 0 => pure .nothing
    | 1 => pure .forGood
    | _ => pure (.change (← some? 2 replaces))
  let given : Fact := s!"F{← below size}"
  let gives := if ← oneIn 6 then [] else [given]
  return { name := s!"s{i}", uses, gives, replaces, effect, condition }

/-- The first well-formed one of many. -/
def wild (size : Nat) : Gen Process := do
  for _ in List.range 2000 do
    let mut p ← (List.range size).mapM (wildStep size)
    for j in List.range size do
      if ← oneIn 3 then
        let k ← below size
        p := (p.modify j fun s => { s with instead := some s!"s{k}" }).modify k fun s => { s with fallback := some s!"s{k}", condition := none }
    if wellFormed p then return p
  return []

/-- Every history. -/
partial def histories (p : Process) (w : World) (done : List Nat) : List (List Nat) :=
  done :: ((List.range p.length).filter (mayStart p w done)).flatMap fun k => histories p w (k :: done)

/-- The first case where they differ, and how many cases there were. -/
def check (derive : Process → Nat → Told) (p : Process) : Nat × Option (Nat × List Nat × List Nat) := Id.run do
  let told := (List.range p.length).map (derive p)
  let mut count := 0
  for w in worlds p do
    for ended in histories p w [] do
      let done := succeeded p w ended
      for f in List.range p.length do
        if mayStart p w ended f && at? p f (·.instead == none) then
          for failing in subsets (done.filter fun k => at? p k (·.changes)) do
            count := count + 1
            if (told[f]?.bind (·.read done failing.contains)) != (ending p done failing.contains).read then
              return (count, some (f, done, failing))
  return (count, none)

/-- As the tool was before: the last step of a way was named alone. It must be found out. -/
def deriveWrongly (p : Process) (f : Nat) : Told :=
  match derive p f with
  | .recorded => .recorded
  | .undo parts stops => .undo (parts.map fun r => { r with goneWith := r.goneWith.map fun way => way.drop (way.length - 1) }) stops

/-- As the tool is before this: it does not say what stays gone when undoing fails. -/
def deriveForgetful (p : Process) (f : Nat) : Told :=
  match derive p f with
  | .recorded => .recorded
  | .undo parts stops => .undo (parts.map fun r => { r with backWith := [] }) stops

/-- A place in the queue is used up by accepting an offer, which only some do; then every place is confirmed, and somebody is
told at the same time. As in
`language/corpus/take-place.md`. -/
def takePlace : Process := [
  { name := "queue", gives := ["Queued"], effect := .change [] },
  { name := "accept", uses := ["Queued"], gives := ["Place"], replaces := ["Queued"], effect := .change ["Queued"],
    condition := some ⟨"A", "x"⟩ },
  { name := "choose", gives := ["Place"], effect := .change [], condition := some ⟨"A", "y"⟩ },
  { name := "confirm", uses := ["Place"], gives := ["Confirmed"], replaces := ["Place"], effect := .change [] },
  { name := "tell" }]

/-- The same, but a confirmed place can be given back too, and that may fail. -/
def giveBack : Process := takePlace.map fun s =>
  if s.name == "confirm" then { s with effect := .change ["Place"] } else s

/-- Names only the step whose undoing fails, and not how the change went to it. -/
def deriveWithoutTheWay (p : Process) (f : Nat) : Told :=
  match derive p f with
  | .recorded => .recorded
  | .undo parts stops => .undo (parts.map fun r => { r with backWith := r.backWith.map fun way => way.drop (way.length - 1) }) stops

/-- Takes a step for done although its fallback may have run instead. -/
def deriveTooSure (p : Process) (f : Nat) : Told :=
  derive (p.map fun s => { s with fallback := none, instead := none }) f

/-- `save` is needed by all; `send` fails sometimes, and `post` is tried then. -/
def sendOrPost : Process := [
  { name := "save", gives := ["Saved"], effect := .change [] },
  { name := "send", uses := ["Saved"], gives := ["Sent"], effect := .change [], instead := some "post" },
  { name := "post", uses := ["Saved"], gives := ["Sent"], effect := .change [], fallback := some "post" },
  { name := "tell", uses := ["Sent"] }]

def run (make : Nat → Gen Process) (derive : Process → Nat → Told) (first processes : Nat) : IO (Nat × Bool) := do
  let mut count := 0
  for seed in List.range' first processes do
    let (p, _) := (make (2 + seed % 4)).run (mkStdGen seed)
    if !wellFormed p then
      IO.println s!"seed {seed} is not well-formed: {repr p}"
      return (count, false)
    let (n, wrong) := check derive p
    count := count + n
    if let some (f, done, failing) := wrong then
      IO.println s!"seed {seed}: {f} fails after {done.reverse}, and undoing {failing} fails\n{repr p}\ntold {repr (derive p f)}\ndone {repr (ending p done failing.contains)}"
      return (count, false)
  return (count, true)

end Try

def main (args : List String) : IO UInt32 := do
  let processes := (args.head?.bind String.toNat?).getD 10000
  let first := (args[1]?.bind String.toNat?).getD 0
  for (name, make) in [("likely", Try.process), ("wild", Try.wild)] do
    let (count, right) ← Try.run make derive first processes
    if !right then return 1
    IO.println s!"{processes} {name} processes, {count} failures: the reader is always told what is done"
  for p in [Try.takePlace, Try.giveBack, Try.sendOrPost] do
    if !wellFormed p || (Try.check derive p).2.isSome then
      IO.println s!"wrong for {repr p}"
      return 1
  for (name, wrong, p) in [("names one step of two", Try.deriveWrongly, Try.takePlace),
      ("forgets what stays gone", Try.deriveForgetful, Try.giveBack),
      ("does not say by which way", Try.deriveWithoutTheWay, Try.giveBack),
      ("forgets that a fallback may have run", Try.deriveTooSure, Try.sendOrPost)] do
    if (Try.check wrong p).2.isNone then
      IO.println s!"a derivation that {name} was not found out"
      return 1
  IO.println "four wrong derivations were found out, as they must be"
  return 0
