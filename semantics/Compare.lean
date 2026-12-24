import RandomTransactions

/-!
Is the tool the same as this? Random processes are written down as specifications. The tool reads them, and says of each whether
it is refused, in which order the steps stand, and what it tells a reader for each step that can fail. Then this asks:

- is every process that the tool accepts well-formed here, in the order that the tool gives it? Only then the proofs are about it.
- is what the reader is told what undoing does, in every world and after everything that can have happened?
- is a process that the tool refuses not well-formed here? Only that a fact is not always there (PS133) is not asked here.

`compare write <kind> <count> <first>` prints the specifications, and `compare check` with the same words reads the answers of
the tool. The test `SemanticsTest` of the tool runs both.
-/

open PS

namespace Compare

/-! ## Writing a process down -/

def words (some : List String) : String := if some.isEmpty then "none" else ", ".intercalate some

def names (facts : List Fact) : List String := (facts.map (·.name)).eraseDups

def number (s : Step) : String := (s.name.drop 1).toString

/-- Whether undoing a step can fail. Of one that cannot, the tool says nothing. -/
def mayFail (seed : Nat) (name : String) : Bool := (seed + name.length + (name.toList.map (·.toNat)).sum) % 4 != 0

def undoText (seed : Nat) (name : String) (step : String) (takes restores : List Fact) : String :=
  s!"#### {name}\n- takes: {words (names takes)}\n- can fail with: {if mayFail seed step then s!"Not{name.capitalize}" else "none"}\n- effect: changes\n"
    ++ if restores.isEmpty then "" else s!"- restores: {words (names restores)}\n"

/-- A call works without a fact that is not there on every way. That it may miss is the author's business, and no part of this. -/
def callText (p : Calls) (seed : Nat) (c : Called) : String :=
  let s := c.step
  let sure (x : Fact) := s.replaces.contains x || !p.any fun g => g.step.gives.contains x && !(g.step.conditions.isEmpty && g.step.fallback.isNone && g.step.instead.isNone)
  let line (key : String) (facts : List Fact) := if facts.isEmpty then "" else s!"- {key}: {words (names facts)}\n"
  s!"#### do{number s}\n- takes: {words (names s.uses)}\n" ++ line "can do without" (s.uses.filter (!sure ·)) ++ line "gives" s.gives
    ++ s!"- can fail with: Failed{number s}\n- effect: {if s.changes then "changes" else "none"}\n" ++ line "replaces" s.replaces
    ++ (if s.isForGood then "- inverse: cannot be undone\n" else if s.changes && c.within.isNone then s!"- inverse: undo{number s}\n" else "")
    ++ (if s.changes && !s.isForGood && c.within.isNone then undoText seed s!"undo{number s}" s.name s.gives s.restores else "")

def stepText (s : Step) : String :=
  s!"### {s.name}\n- does: Store.do{number s}\n"
    ++ (if s.fallback.isSome then "- runs when: as fallback\n" else match s.conditions.head? with
      | some c => s!"- runs when: {c.fact.name} is {c.case}\n"
      | none => "")
    ++ match s.instead with
      | some x => s!"- if it fails: try {x.name}\n"
      | none => ""

/-- The steps in another order: to find the right one is the tool's business. -/
def shuffled (p : List Called) : Try.Gen (List Called) := do
  let mut left := p
  let mut result := []
  for _ in p do
    let i ← Try.below left.length
    result := result ++ left[i]?.toList
    left := left.eraseIdx i
  return result

def text (seed : Nat) (p : Calls) (steps : List Called) : String :=
  let given := p.flatMap (·.step.gives)
  let used := (p.flatMap fun c => c.step.uses).eraseDups
  let failures := (p.filter (·.step.instead.isNone)).map fun c => s!"Failed{number c.step}"
  let transactions := (p.filterMap (·.within)).eraseDups
  s!"---\nps: 1.0-pre.1\nkind: use case\nstate: final\norigin: authored\n---\n# Case {seed}\n\n## Input\n- fact: A\n- fact: B\n"
    ++ String.join ((names (used.filter (!given.contains ·))).map (s!"- fact: {·}\n"))
    ++ "\n## Output\n- fact: A\n\n## Failures\n" ++ String.join (failures.map (s!"- {·}\n"))
    ++ "\n## Facts\n- A: choice of x, y\n- B: choice of x, y\n"
    ++ String.join ((names (used ++ given)).map (s!"- {·}: handle\n"))
    ++ "\n## Contract\n### Adapter Store\n" ++ String.join (p.map (callText p seed))
    ++ String.join (transactions.map fun t => undoText seed s!"undo{t}" t (p.commit t).gives (p.commit t).restores)
    ++ String.join (transactions.map fun t =>
      s!"### Transaction {t}\n- of: {words ((p.filter (·.within == some t)).map fun c => s!"Store.do{number c.step}")}\n- inverse: Store.undo{t}\n")
    ++ "\n## Steps\n" ++ String.join (steps.map fun c => stepText c.step)

/-! ## Reading what the tool says -/

structure Part where
  name : String
  certain : Bool
  goneWith : List (List String)
  backWith : List (List String)
deriving Repr

inductive Said where
  | recorded
  | nothing
  | undo (stops : List String) (parts : List Part)
deriving Repr

inductive Answer where
  | refused (codes : List String)
  | accepted (order : List String) (told : List (String × Said))
deriving Repr

def some? (text by_ : String) : List String := if text.isEmpty then [] else text.splitOn by_

def ways (text : String) : List (List String) := (some? text ";").map (·.splitOn ",")

/-- One line for a verdict or an order, one for each step that can fail, and one for each part of its undo. -/
def answer (lines : List String) : Option Answer := do
  let mut order : Option (List String) := none
  let mut told : List (String × Said) := []
  for line in lines do
    match line.splitOn "|" with
    | ["refused", codes] => return .refused (some? codes " ")
    | ["order", steps] => order := some (some? steps ",")
    | ["fails", step, "recorded"] => told := (step, .recorded) :: told
    | ["fails", step, "nothing"] => told := (step, .nothing) :: told
    | ["fails", step, "undo", stops] => told := (step, .undo (some? stops ",") []) :: told
    | ["part", name, certain, gone, back] => match told with
      | (step, .undo stops parts) :: rest =>
        told := (step, .undo stops (parts ++ [⟨name, certain == "true", ways gone, ways back⟩])) :: rest
      | _ => none
    | _ => none
  return .accepted (← order) told

/-- The names stand for positions. A name that nobody has is an error of the tool. -/
def Said.told (position : String → Option Nat) : Said → Option Told
  | .recorded => some .recorded
  | .nothing => some (.undo [] [])
  | .undo stops parts => do
    let parts ← parts.mapM fun r => do
      return { step := ← position r.name, certain := r.certain, goneWith := ← r.goneWith.mapM (·.mapM position), backWith := ← r.backWith.mapM (·.mapM position) }
    return .undo parts (← stops.mapM position)

/-! ## Comparing -/

/-- How many cases there are, and the first one where the reader expects something else than what is done. -/
def differs (p : Process) (mayFail : Nat → Bool) (told : List (Nat × Told)) : Nat × Option String := Id.run do
  let mut count := 0
  for w in Try.worlds p do
    for ended in Try.histories p w [] do
      let done := succeeded p w ended
      for (f, said) in told do
        if mayStart p w ended f then
          for failing in Try.subsets (done.filter fun k => at? p k (·.changes) && mayFail k) do
            count := count + 1
            let right := (ending p done failing.contains).read
            if said.read done failing.contains != right then
              return (count, some s!"{f} fails after {done.reverse}, and undoing {failing} fails: told {repr said}, right is {repr right}")
  return (count, none)

/-- The first step that waits for none of those left, once for each; `none` when they wait for each other. -/
def sorted (p : Process) : Option Process := do
  let mut left := List.range p.length
  let mut result := []
  for _ in p do
    let next ← left.find? fun j => left.all fun i => !(both? p i j fun s t => meet s.gives t.uses && !s.excludes t) && !tries p i j
    result := result ++ p[next]?.toList
    left := left.filter (· != next)
  return result

inductive Verdict where
  | same (cases : Nat)
  | bothRefuse
  | onlyToolRefuses (codes : List String)
  | wrong (text : String)

def compared (seed : Nat) (p : Calls) : Answer → Verdict
  | .refused codes =>
    let here := if p.any (·.within.isSome) then p.wellFormed else (sorted (p.map (·.step))).any wellFormed
    if here then .onlyToolRefuses codes else .bothRefuse
  | .accepted order told =>
    let placed : Calls := order.filterMap fun name => p.find? (·.step.name == name)
    let q := placed.committed
    let position name := (List.range q.length).find? fun i => at? q i (·.name == name)
    if placed.length != p.length then .wrong s!"not all steps have a place: {order}"
    else if !placed.wellFormed then .wrong s!"accepted, but not well-formed: {order}"
    else if (placed.filter (·.step.instead.isNone)).any fun c => told.all (·.1 != c.step.name) then .wrong "a step can fail, and nothing is said of it"
    else match told.mapM fun (name, said) => do return (← position name, ← said.told position) with
      | none => .wrong s!"a name that no step has: {repr told}"
      | some told => match differs q (fun k => (q[k]?).any (mayFail seed ·.name)) told with
        | (count, none) => .same count
        | (_, some text) => .wrong text

/-! ## The kinds of processes -/

/-- A step can be written with one condition, and a call that uses up one fact. -/
def writable (p : Process) : Process := p.map fun s =>
  let replaces := s.replaces.take 1
  { s with
    conditions := s.conditions.take 1
    replaces
    effect := match s.effect with
      | .change facts => .change (facts.filter replaces.contains)
      | other => other }

def plain (p : Process) : Calls := (writable p).map fun s => { step := s }

/-- Mostly not well-formed, but not quite anything: at least a call is not at odds with itself. -/
def wild (size : Nat) : Try.Gen Process := do
  let mut p ← (List.range size).mapM (Try.wildStep size)
  for j in List.range size do
    if ← Try.oneIn 4 then
      let k ← Try.below size
      if k != j then
        p := (p.modify j fun s => { s with instead := some s!"s{k}" }).modify k fun s => { s with fallback := some s!"s{k}", conditions := [] }
  return p.map fun s => { s with
    effect := if !s.changes && !s.replaces.isEmpty then .change [] else s.effect
    uses := s.uses.filter (!s.gives.contains ·)
    replaces := s.replaces.filter (!s.gives.contains ·) }

def make (kind : String) (seed : Nat) : Calls × List Called :=
  ((do
    let p ← match kind with
      | "likely" => plain <$> Try.process (2 + seed % 4)
      | "wild" => plain <$> wild (2 + seed % 3)
      | _ => TryTransactions.calls (3 + seed % 3) writable fun p => (p.commit "T").restores.length <= 1 -- `restores` takes one name
    return (p, ← shuffled p) : Try.Gen _).run (mkStdGen seed)).1

end Compare

open Compare in
def main (args : List String) : IO UInt32 := do
  let [act, kind, count, first] := args | IO.println "compare write|check likely|wild|transactions <count> <first>"; return 2
  let seeds := List.range' (first.toNat?.getD 0) (count.toNat?.getD 0)
  if act == "write" then
    for seed in seeds do
      let (p, steps) := make kind seed
      IO.println s!"=== {seed}"
      IO.print (text seed p steps)
    return 0
  let blocks := ((← (← IO.getStdin).readToEnd).splitOn "=== ").drop 1
  let answers := blocks.map fun b => ((b.trimAscii.toString.splitOn "\n").head!, (b.trimAscii.toString.splitOn "\n").drop 1)
  let mut (same, cases, refused, only, wrong) := (0, 0, 0, 0, 0)
  for seed in seeds do
    let (p, _) := make kind seed
    match (answers.find? (·.1 == toString seed)).bind (answer ·.2) with
    | none => IO.println s!"{seed}: no answer that can be read"; wrong := wrong + 1
    | some a => match compared seed p a with
      | .same n => same := same + 1; cases := cases + n
      | .bothRefuse => refused := refused + 1
      | .onlyToolRefuses codes => 
        if codes == ["PS133"] then only := only + 1
        else IO.println s!"{seed}: only the tool refuses it: {codes}"; wrong := wrong + 1
      | .wrong text => IO.println s!"{seed}: {text}"; wrong := wrong + 1
  IO.println s!"{kind}: {same} accepted by both and the same in {cases} cases, {refused} refused by both, {only} only by the tool (PS133: a fact is not always there), {wrong} wrong"
  if same * 8 < seeds.length then
    IO.println "too few of them are accepted for this to say much"
    return 1
  return if wrong == 0 then 0 else 1
