import RandomTransactions
import RandomNested
import RandomPlans
import RandomRuns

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
  s!"#### {name}\n- takes: {words (names takes)}\n- can fail with: {if mayFail seed step then s!"Not{name.capitalize}" else "none"}\n- effect: changes the store\n"
    ++ if restores.isEmpty then "" else s!"- restores: {words (names restores)}\n"

/-- A call works without a fact that is not there on every way. That it may miss is the author's business, and no part of this. -/
def callText (p : Calls) (seed : Nat) (c : Called) : String :=
  let s := c.step
  let sure (x : Fact) := s.replaces.contains x || !p.any fun g => g.step.gives.contains x && !(g.step.conditions.isEmpty && g.step.fallback.isNone && g.step.instead.isNone)
  let line (key : String) (facts : List Fact) := if facts.isEmpty then "" else s!"- {key}: {words (names facts)}\n"
  s!"#### do{number s}\n- takes: {words (names s.uses)}\n" ++ line "can do without" (s.uses.filter (!sure ·)) ++ line "gives" s.gives
    ++ s!"- can fail with: Failed{number s}{if s.onlySome then s!", Other{number s}" else ""}\n- effect: {if s.changes then "changes the store" else "none"}\n" ++ line "replaces" s.replaces
    ++ (if s.isForGood then "- inverse: cannot be undone\n" else if s.changes && c.within.isNone then s!"- inverse: undo{number s}\n" else "")
    ++ (if s.changes && !s.isForGood && c.within.isNone then undoText seed s!"undo{number s}" s.name s.gives s.restores else "")

def stepText (s : Step) : String :=
  s!"### {s.name}\n- does: Store.do{number s}\n"
    ++ (if s.fallback.isSome then "- runs when: as fallback\n" else if s.conditions.isEmpty then ""
      else s!"- runs when: {" and ".intercalate (s.conditions.map fun c => s!"{c.fact.name} is {c.case}")}\n")
    ++ match s.instead with
      | some x => s!"- if it fails: try {x.name}{if s.onlySome then s!", only for Failed{number s}" else ""}\n"
      | none => ""

/-- What stands around the steps: `asks` goes in besides the choices, `gives` comes out, and `runner` runs `part-one`, which can
fail with what is in `inside`. -/
structure Around where
  asks : List Fact := []
  gives : List Fact := ["A"]
  runner : Option String := none
  inside : List String := []
  undo : String := ""

def failures (p : Calls) (around : Around) : List String :=
  ((p.filter fun c => c.step.canEnd && some c.step.name != around.runner).map fun c =>
    s!"{if c.step.instead.isSome then "Other" else "Failed"}{number c.step}") ++ around.inside

def section_ (title : String) (lines : List String) : String :=
  if lines.isEmpty then "" else s!"\n## {title}\n" ++ String.join (lines.map (s!"- {·}\n"))

def header (title : String) : String := s!"---\nps: 1.0-pre.1\nkind: use case\nstate: final\norigin: authored\n---\n# {title}\n"

/-- What undoes the transactions, as calls of the store, and then the transactions. -/
def transactionsText (seed : Nat) (p : Calls) : String :=
  let all := (p.filterMap (·.within)).eraseDups
  String.join (all.map fun t => undoText seed s!"undo{t}" t (p.commit t).gives (p.commit t).restores)
    ++ String.join (all.map fun t =>
      s!"### Transaction {t}\n- of: {words ((p.filter (·.within == some t)).map fun c => s!"Store.do{number c.step}")}\n- inverse: Store.undo{t}\n")

/-- What the facts of these names are. Those that begin with `P` come in, and conditions may ask for them. -/
def declared (all : List String) : List String :=
  let one (x : String) := s!"{x}: {if x.startsWith "P" then "choice of x, y" else "reference, what is in the store"}"
  ((all.filter fun x => x != "A" && x != "B").flatMap fun x =>
    if x.endsWith "s" then let item := (x.dropEnd 1).toString; [s!"{x}: list of {item}", one item] else [one x]).eraseDups

def text (seed : Nat) (p : Calls) (steps : List Called) (around : Around := {}) : String :=
  let given := p.flatMap (·.step.gives)
  let used := (p.flatMap fun c => c.step.uses).eraseDups
  let own := p.filter fun c => some c.step.name != around.runner
  header s!"Case {seed}"
    ++ section_ "Input" ((["A", "B"] ++ names (around.asks ++ used.filter (!given.contains ·))).eraseDups.map (s!"fact: {·}"))
    ++ section_ "Output" ((names around.gives).map (s!"fact: {·}"))
    ++ section_ "Failures" (failures p around).eraseDups
    ++ "\n## Steps\n" ++ String.join (steps.map fun c =>
      let written := stepText c.step
      if some c.step.name == around.runner then written.replace s!"Store.do{number c.step}" "part-one" else written)
    ++ around.undo
    ++ section_ "Facts" (["A: choice of x, y", "B: choice of x, y"] ++ (names (around.asks ++ used ++ given)).map (s!"{·}: reference, what is in the store"))
    ++ (if own.isEmpty then "" else "\n## Contract\n### Adapter Store\n") ++ String.join (own.map (callText p seed))
    ++ transactionsText seed p

/-- The specification that undoes the runner as a whole. -/
def undoing (seed : Nat) (r : Step) : String :=
  let fails := if mayFail seed r.name then ["NotUndone"] else []
  header "Undo part" ++ section_ "Input" ((names r.gives).map (s!"fact: {·}")) ++ section_ "Failures" fails
    ++ "\n## Steps\n### back\n- does: Store.back\n\n## Undo\n- inverse: cannot be undone\n"
    ++ section_ "Facts" (declared (names (r.gives ++ r.restores)))
    ++ s!"\n## Contract\n### Adapter Store\n#### back\n- takes: {words (names r.gives)}\n- can fail with: {words fails}\n- effect: changes the store\n"
    ++ (if r.restores.isEmpty then "" else s!"- restores: {words (names r.restores)}\n")
    ++ "- inverse: cannot be undone\n"

/-- Three files: the outer specification, the one that its runner runs, and the one that undoes that. -/
def nestedText (seed : Nat) (n : Nested) (outer inner : List Called) : String :=
  let r := n.outer[n.runner]?.getD { name := "" }
  let calls (p : Process) : Calls := p.map fun s => { step := s }
  let undo := if !r.changes then "" else s!"\n## Undo\n- inverse: {if r.isForGood then "cannot be undone" else "undo-part"}\n"
  let around : Around := { asks := r.uses, gives := r.gives, undo }
  text seed (calls n.outer) outer { runner := some r.name, inside := failures (calls n.inner) around }
    ++ "--- part-one\n" ++ text seed (calls n.inner) inner around ++ "--- undo-part\n" ++ undoing seed r

/-! ### For each -/

/-- The step in the words of the text. -/
def worded (c : PlannedCall) : Called := { c.call with step := TryRuns.withFacts (TryRuns.seenAs c.loops) c.call.step }

/-- `blocks` has the steps of each `For each` together, in any order. -/
def eachText (seed : Nat) (loops : List (Nat × Fact × Fact)) (p blocks : PlannedCalls) (around : Around := {}) : String :=
  let calls : Calls := p.map worded
  let own := calls.filter fun c => some c.step.name != around.runner
  let given := names (calls.flatMap (·.step.gives))
  let used := names (calls.flatMap fun c => c.step.uses)
  let lists := loops.flatMap fun (_, x, collected) => [x.name ++ "s", collected.name ++ "s"]
  let items := loops.map fun (_, x, _) => x.name
  let asked := names around.asks ++ lists.filter (·.startsWith "P") ++ used.filter fun x => !(given ++ lists ++ items).contains x
  let headings := blocks.zipIdx.map fun (c, i) =>
    let first := i == 0 || blocks[i - 1]?.map (·.loops) != some c.loops
    let heading := match c.loops.getLast?.bind fun l => loops.find? (·.1 == l.number) with
      | some (_, x, collected) => if first then s!"### For each {x.name} of {x.name}s, collected as {collected.name}s\n" else ""
      | none => ""
    let step := stepText (worded c).step
    heading ++ (if c.loops.isEmpty then "" else "#")
      ++ if some c.call.step.name == around.runner then step.replace s!"Store.do{number c.call.step}" "part-one" else step
  header s!"Case {seed}"
    ++ section_ "Input" ((["A", "B"] ++ asked).eraseDups.map (s!"fact: {·}"))
    ++ section_ "Output" ((names around.gives).map (s!"fact: {·}"))
    ++ section_ "Failures" (failures calls around).eraseDups
    ++ "\n## Steps\n" ++ String.join headings ++ around.undo
    ++ section_ "Facts" (["A: choice of x, y", "B: choice of x, y"] ++ declared (asked ++ lists ++ given ++ used))
    ++ (if own.isEmpty then "" else "\n## Contract\n### Adapter Store\n") ++ String.join (own.map (callText calls seed)) ++ transactionsText seed calls

/-- Three files, as in `nestedText`. -/
def runsText (seed : Nat) (r : TryRuns.Runs) (outer inner : PlannedCalls) : String :=
  let n := r.plan
  let all := (TryEach.single n.outer).map worded
  let runner := (all[n.runner]?.map (·.step)).getD { name := "" }
  let undo := if !runner.changes then "" else s!"\n## Undo\n- inverse: {if runner.isForGood then "cannot be undone" else "undo-part"}\n"
  let around : Around := { asks := runner.uses, gives := runner.gives, undo }
  let inside := (TryEach.single n.inner).map worded
  eachText seed r.loops (TryEach.single n.outer) outer { runner := some runner.name, inside := failures inside around }
    ++ "--- part-one\n" ++ eachText seed r.inside (TryEach.single n.inner) inner around ++ "--- undo-part\n" ++ undoing seed runner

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

def Said.names : Said → List String
  | .undo _ parts => parts.map (·.name)
  | _ => []

inductive Answer where
  | refused (codes : List String)
  /-- `inner` has the steps of the specification that a step runs. What fails inside is called by both names: `s3/s0`. -/
  | accepted (order inner : List String) (told : List (String × Said))
deriving Repr

def some? (text by_ : String) : List String := if text.isEmpty then [] else text.splitOn by_

def ways (text : String) : List (List String) := (some? text ";").map (·.splitOn ",")

/-- One line for a verdict or an order, one for each step that can fail, and one for each part of its undo. -/
def answer (lines : List String) : Option Answer := do
  let mut order : Option (List String) := none
  let mut inner : List String := []
  let mut told : List (String × Said) := []
  for line in lines do
    match line.splitOn "|" with
    | ["refused", codes] => return .refused (some? codes " ")
    | ["order", steps] => order := some (some? steps ",")
    | ["inner", steps] => inner := some? steps ","
    | ["fails", step, "recorded"] => told := (step, .recorded) :: told
    | ["fails", step, "nothing"] => told := (step, .nothing) :: told
    | ["fails", step, "undo", stops] => told := (step, .undo (some? stops ",") []) :: told
    | ["part", name, certain, gone, back] => match told with
      | (step, .undo stops parts) :: rest =>
        told := (step, .undo stops (parts ++ [⟨name, certain == "true", ways gone, ways back⟩])) :: rest
      | _ => none
    | _ => none
  return .accepted (← order) inner told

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
  | .accepted order _ told =>
    let placed : Calls := order.filterMap fun name => p.find? (·.step.name == name)
    let q := placed.committed
    let position name := (List.range q.length).find? fun i => at? q i (·.name == name)
    if placed.length != p.length then .wrong s!"not all steps have a place: {order}"
    else if !placed.wellFormed then .wrong s!"accepted, but not well-formed: {order}"
    else if (placed.filter (·.step.canEnd)).any fun c => told.all (·.1 != c.step.name) then .wrong "a step can fail, and nothing is said of it"
    else match told.mapM fun (name, said) => do return (← position name, ← said.told position) with
      | none => .wrong s!"a name that no step has: {repr told}"
      | some told => match differs q (fun k => (q[k]?).any (mayFail seed ·.name)) told with
        | (count, none) => .same count
        | (_, some text) => .wrong text

def comparedNested (seed : Nat) (n : Nested) : Answer → Verdict
  | .refused codes => if n.wellFormed then .onlyToolRefuses codes else .bothRefuse
  | .accepted order inner told =>
    let placed (p : Process) (order : List String) : Process := order.filterMap fun name => p.find? (·.name == name)
    let runner := at? n.outer n.runner fun _ => true
    let name := if runner then (n.outer[n.runner]?.map (·.name)).getD "" else ""
    let m : Nested := { n with outer := placed n.outer order, runner := order.idxOf name, inner := placed n.inner inner }
    let outside step := (List.range m.outer.length).find? fun i => at? m.outer i (·.name == step)
    -- In the outer one the runner is a step like any other. Inside, a name of the outer one has to be told from an inner one.
    let within step := (List.range m.inner.length).find? fun i => at? m.inner i (·.name == step)
    let across (step : String) : Option Nat :=
      match step.splitOn " of ", outside step with
      | [own, _], _ => (within own).map (m.runner + ·)
      | _, some j => if j < m.runner then some j else if j > m.runner then some (j + m.inner.length - 1) else (within step).map (m.runner + ·)
      | _, none => (within step).map (m.runner + ·)
    let parts := told.map fun (step, said) => (step.splitOn "/", said)
    let outer := parts.filterMap fun (step, said) => if step.length == 1 then some (step.head!, said) else none
    let inside := parts.filterMap fun (step, said) => if step.length == 2 then some (step.getLast!, said) else none
    let missing := (m.outer.any fun s => s.canEnd && s.name != name && outer.all (·.1 != s.name))
      || m.inner.any fun s => s.canEnd && inside.all (·.1 != s.name)
    if m.outer.length != n.outer.length || m.inner.length != n.inner.length then .wrong s!"not all steps have a place: {order}, {inner}"
    else if !m.wellFormed then .wrong s!"accepted, but not well-formed: {order}, inside {inner}"
    else if missing then .wrong "a step can fail, and nothing is said of it"
    else
      let ours := outer.mapM fun (step, said) => do return (← outside step, ← said.told outside)
      let theirs := inside.mapM fun (step, said) => do return (m.runner + (← within step), ← said.told across)
      match ours, theirs with
      | some ours, some theirs =>
        let can (p : Process) k := (p[k]?).any (mayFail seed ·.name)
        match differs m.outer (can m.outer) ours, differs m.opened (can m.opened) theirs with
        | (one, none), (two, none) => .same (one + two)
        | (_, some text), _ => .wrong s!"outside, {text}"
        | _, (_, some text) => .wrong s!"inside, {text}"
      | _, _ => .wrong s!"a name that no step has: {repr told}"

/-- As `differs`, on random ways with random lists. -/
def differsEach (seed : Nat) (t : Plan) (told : List (Nat × Told)) : Try.Gen (Nat × Option String) := do
  let mut checked := 0
  let can (n : Node) := (t[n.1]?).any (mayFail seed ·.step.name)
  for _ in List.range 6 do
    let count ← TryEach.lengths
    let all := nodes t count
    let p := writtenOut t count
    let node i := all[i]?.getD (0, [])
    let w ← TryEach.world p
    for ended in ← TryEach.walk p w [] do
      let done := succeeded p w ended
      let open_ := done.filter fun k => can (node k)
      for k in List.range p.length do
        if mayStart p w ended k then
          if let some (_, said) := told.find? (·.1 == (node k).1) then
            for fails in [[], ← TryEach.some? 2 open_, open_] do
              checked := checked + 1
              let read := said.readEach t count (done.map node) (fun n => fails.any (node · == n))
              let right := (ending p done fails.contains).read.map fun (a, b) => (a.map node, b.map node)
              if read != right then
                return (checked, some s!"{repr (node k)} fails after {repr (done.reverse.map node)}, undoing {repr (fails.map node)} fails, {repr all}: told {repr said}, right is {repr right}")
  return (checked, none)

/-- What `withWaits` wants to know. -/
def through (loops : List (Nat × Fact × Fact)) : List (Nat × Fact) := loops.map fun (number, x, _) => (number, x)

def comparedEach (seed : Nat) (t : PlannedCalls) (loops : List (Nat × Fact × Fact)) : Answer → Verdict
  | .refused codes => if t.accepted (through loops) then .onlyToolRefuses codes else .bothRefuse
  | .accepted order _ told =>
    let calls : PlannedCalls := order.filterMap fun name => t.find? (·.call.step.name == name)
    let placed := calls.committed (through loops)
    let position name := (List.range placed.length).find? fun i => at? placed.steps i (·.name == name)
    if calls.length != t.length then .wrong s!"not all steps have a place: {order}"
    else if !calls.accepted (through loops) then .wrong s!"accepted, but not well-formed: {order}"
    else if (calls.filter (·.call.step.canEnd)).any fun c => told.all (·.1 != c.call.step.name) then .wrong "a step can fail, and nothing is said of it"
    else match told.mapM fun (name, said) => do return (← position name, ← said.told position) with
      | none => .wrong s!"a name that no step has: {repr told}"
      | some told =>
        -- `readEach` goes by the position, so the parts must be told in that order.
        let inOrder : Told → Bool
          | .recorded => true
          | .undo parts _ => (parts.zip (parts.drop 1)).all fun (a, b) => a.step > b.step
        if told.any (!inOrder ·.2) then .wrong s!"the undo is not told from the last step: {repr told}"
        else match ((differsEach seed placed told).run (mkStdGen seed)).1 with
        | (count, none) => .same count
        | (_, some text) => .wrong text

/-! ### Specifications in a `For each`, or with one -/

/-- What the tool says of the item for which the step fails has `of this` in the name, and may be certain for it alone. -/
structure Own where
  told : Told
  own : List Nat

/-- As `Told.readEach`, for a step that fails for item `a` of the runner. -/
def Own.readEach (o : Own) (a : Items) (t : Plan) (count : Count) (done : List Node) (fails : Node → Bool) : Option (List Node × List Node) :=
  match o.told with
  | .recorded => none
  | .undo parts stops =>
    if done.any fun n => stops.contains n.1 then none
    else
      let items := itemsOf t count
      let tried := (nodes t count).reverse.filter fun n =>
        (!o.own.contains n.1 || n.2.take a.length == a) && parts.any fun r => r.step == n.1 && (views items n).all (r.holds t done fails ·)
      some (tried.filter (!fails ·), tried.filter fails)

/-- Opened for at most one item, and only failures of the steps in `inner`. -/
def differsRuns (seed : Nat) (t : Plan) (list : List Nat) (told : List (Nat × Own)) : Try.Gen (Nat × Option String) := do
  let mut checked := 0
  let can (n : Node) := (t[n.1]?).any (mayFail seed ·.step.name)
  for _ in List.range 8 do
    let count ← TryEach.lengths
    let all := nodes t count
    let p := writtenOut t count
    let node i := all[i]?.getD (0, [])
    let item ← list.mapM fun l => return 1 + (← Try.below (max 1 (count [] l)))
    let any ← TryEach.world p
    let w : World := { any with answer := fun x => if x.name == "runner" then (if x.items == item then "opened" else "whole") else any.answer x }
    for ended in ← TryEach.walk p w [] do
      let done := succeeded p w ended
      let open_ := done.filter fun k => can (node k)
      for k in List.range p.length do
        if mayStart p w ended k then
          if let some (_, said) := told.find? (·.1 == (node k).1) then
            for fails in [[], ← TryEach.some? 2 open_, open_] do
              checked := checked + 1
              let read := said.readEach ((node k).2.take list.length) t count (done.map node) (fun n => fails.any (node · == n))
              let right := (ending p done fails.contains).read.map fun (a, b) => (a.map node, b.map node)
              if read != right then
                return (checked, some s!"{repr (node k)} fails after {repr (done.reverse.map node)}, undoing {repr (fails.map node)} fails, {repr all}: told {repr said.told}, own {said.own}, right is {repr right}")
  return (checked, none)

def comparedRuns (seed : Nat) (r : TryRuns.Runs) : Answer → Verdict
  | .refused codes => if r.plan.wellFormed r.through && r.plan.losesNoItem r.through then .onlyToolRefuses codes else .bothRefuse
  | .accepted order inner told =>
    let n := r.plan
    let placed (p : Plan) (order : List String) (through : List (Nat × Fact)) : Plan :=
      withWaits ((order.filterMap fun name => p.find? (·.step.name == name)).map fun c => { c with step := { c.step with ends := [], waits := [] } }) through
    let name := (n.outer[n.runner]?.map (·.step.name)).getD ""
    let outer := placed n.outer order (TryRuns.outerThrough r)
    let m : NestedPlan := { n with outer, runner := order.idxOf name, inner := placed n.inner inner (TryRuns.innerThrough r) }
    let opened := m.opened r.through
    let whole := if m.loops.isEmpty then 0 else 1
    let outside step := (List.range outer.length).find? fun i => at? outer.steps i (·.name == step)
    let within step := ((List.range m.inner.length).find? fun i => at? m.inner.steps i (·.name == step)).map (m.runner + whole + ·)
    let across (step : String) : Option Nat :=
      match step.splitOn " of ", outside step with
      | [_], some j => if j < m.runner then some j else if j > m.runner then some (j + m.inner.length - 1 + whole) else if whole == 1 then some j else within step
      | own :: _, _ => within own
      | [], _ => none
    let inOrder : Told → Bool
      | .recorded => true
      | .undo parts _ => (parts.zip (parts.drop 1)).all fun (a, b) => a.step > b.step
    let parts := told.map fun (step, said) => (step.splitOn "/", said)
    let ours := (parts.filter (·.1.length == 1)).mapM fun (step, said) => do return (← outside step.head!, ← said.told outside)
    let theirs := (parts.filter (·.1.length == 2)).mapM fun (step, said) => do
      return (← within step.getLast!, ({ told := ← said.told across, own := (said.names.filter fun (name : String) => (name.splitOn " of this ").length > 1).filterMap across } : Own))
    let missing := (outer.any fun s => s.step.canEnd && s.step.name != name && parts.all (·.1 != [s.step.name]))
      || m.inner.any fun s => s.step.canEnd && parts.all (·.1.getLast? != some s.step.name)
    if outer.length != n.outer.length || m.inner.length != n.inner.length then .wrong s!"not all steps have a place: {order}, {inner}"
    else if !(m.wellFormed r.through && m.losesNoItem r.through) then .wrong s!"accepted, but not well-formed: {order}, inside {inner}"
    else if missing then .wrong "a step can fail, and nothing is said of it"
    else match ours, theirs with
      | some ours, some theirs =>
        if ours.any (!inOrder ·.2) || theirs.any (!inOrder ·.2.told) then .wrong s!"the undo is not told from the last step: {repr told}"
        else match ((differsEach seed outer ours).run (mkStdGen seed)).1, ((differsRuns seed opened m.lists theirs).run (mkStdGen seed)).1 with
          | (one, none), (two, none) => .same (one + two)
          | (_, some text), _ => .wrong s!"outside, {text}"
          | _, (_, some text) => .wrong s!"inside, {text}"
      | _, _ => .wrong s!"a name that no step has: {repr told}"

/-! ## The kinds of processes -/

/-- An inverse restores only what the call used up. -/
def writable (p : Process) : Process := p.map fun s =>
  { s with
    effect := match s.effect with
      | .change facts => .change (facts.filter s.replaces.contains)
      | other => other }

def plain (p : Process) : Calls := (writable p).map fun s => { step := s }

/-- Mostly not well-formed, but not quite anything: at least a call is not at odds with itself. -/
def wild (size : Nat) : Try.Gen Process := do
  let mut p ← (List.range size).mapM (Try.wildStep size)
  for j in List.range size do
    if ← Try.oneIn 4 then
      let k ← Try.below size
      let onlySome ← Try.oneIn 2
      if k != j then
        p := (p.modify j fun s => { s with instead := some s!"s{k}", onlySome }).modify k fun s => { s with fallback := some s!"s{k}", conditions := [] }
  return p.map fun s => { s with
    effect := if !s.changes && !s.replaces.isEmpty then .change [] else s.effect
    uses := s.uses.filter (!s.gives.contains ·)
    replaces := s.replaces.filter (!s.gives.contains ·) }

/-- The runner changes something when a step inside does. The choices go in, and mean the same inside. -/
def fitting (n : Nested) : Option Nested := do
  let r ← n.outer[n.runner]?
  let changes := n.inner.any (·.changes)
  let effect := if !changes then .nothing else if r.changes then r.effect else .change []
  return { n with outer := n.outer.set n.runner { r with effect }, taken := n.taken ++ [("A" : Fact), ("B" : Fact)] }

/-- A random case: what to write, and how to judge the answer. -/
structure Case where
  text : String
  verdict : Answer → Verdict

def make (kind : String) (seed : Nat) : Case :=
  let calls (random : Try.Gen Calls) : Try.Gen Case := do
    let p ← random
    return { text := text seed p (← Try.shuffle p), verdict := compared seed p }
  let random : Try.Gen Case := match kind with
    | "likely" => calls (plain <$> Try.process (2 + seed % 4))
    | "wild" => calls (plain <$> wild (2 + seed % 3))
    | "transactions" => calls (TryTransactions.calls (3 + seed % 3) writable fun _ => true)
    | "each" => do
      let plain := do
        let t ← if seed % 6 == 2 then TryEach.writtenPlan (4 + seed % 3) false (chain := true) else TryEach.writtenPlan (2 + seed % 5) (seed % 3 == 0)
        pure (t, TryEach.single t.plan)
      let (t, p) ← if seed % 3 == 1 then TryEach.writtenCalls (3 + seed % 4) else plain
      let blocks := (p.map (·.loops)).eraseDups.flatMap fun l => if l.isEmpty then (p.filter (·.loops.isEmpty)).map ([·]) else [p.filter (·.loops == l)]
      let mixed ← (← Try.shuffle blocks).mapM Try.shuffle
      return { text := eachText seed t.loops p mixed.flatten, verdict := comparedEach seed p t.loops }
    | "runs" => do
      let some r ← TryRuns.runs (2 + seed % 4) (if seed % 3 == 0 then .inLoop else if seed % 3 == 1 then .hasLoop else .both) writable | return { text := "", verdict := fun _ => .wrong "nothing to compare" }
      let mixed (p : Plan) : Try.Gen PlannedCalls := do
        let p := TryEach.single p
        let blocks := (p.map (·.loops)).eraseDups.flatMap fun l => if l.isEmpty then (p.filter (·.loops.isEmpty)).map ([·]) else [p.filter (·.loops == l)]
        return (← (← Try.shuffle blocks).mapM Try.shuffle).flatten
      return { text := runsText seed r (← mixed r.plan.outer) (← mixed r.plan.inner), verdict := comparedRuns seed r }
    | "nested" => do
      let n := (← TryNested.nested (2 + seed % 3) writable fitting).getD { outer := [], runner := 0, inner := [], taken := [], given := [] }
      let mixed (p : Process) := Try.shuffle (p.map fun s => { step := s })
      return { text := nestedText seed n (← mixed n.outer) (← mixed n.inner), verdict := comparedNested seed n }
    | _ => return { text := "", verdict := fun _ => .wrong s!"there is no kind {kind}" }
  (random.run (mkStdGen seed)).1

end Compare

open Compare in
def main (args : List String) : IO UInt32 := do
  let [act, kind, count, first] := args | IO.println "compare write|check likely|wild|transactions|nested|each|runs <count> <first>"; return 2
  let seeds := List.range' (first.toNat?.getD 0) (count.toNat?.getD 0)
  if act == "write" then
    for seed in seeds do
      IO.println s!"=== {seed}"
      IO.print (make kind seed).text
    return 0
  let blocks := ((← (← IO.getStdin).readToEnd).splitOn "=== ").drop 1
  let answers := blocks.map fun b => ((b.trimAscii.toString.splitOn "\n").head!, (b.trimAscii.toString.splitOn "\n").drop 1)
  let mut (same, cases, refused, only, wrong) := (0, 0, 0, 0, 0)
  for seed in seeds do
    match (answers.find? (·.1 == toString seed)).bind (answer ·.2) with
    | none => IO.println s!"{seed}: no answer that can be read"; wrong := wrong + 1
    | some a => match (make kind seed).verdict a with
      | .same n => same := same + 1; cases := cases + n
      | .bothRefuse => refused := refused + 1
      | .onlyToolRefuses codes => 
        if codes == ["PS133"] then only := only + 1
        else IO.println s!"{seed}: only the tool refuses it: {codes}"; wrong := wrong + 1
      | .wrong text => IO.println s!"{seed}: {text}"; wrong := wrong + 1
  IO.println s!"{kind}, {count} from {first}: {same} accepted by both and the same in {cases} cases, {refused} refused by both, {only} only by the tool (PS133: a fact is not always there), {wrong} wrong"
  if same * 8 < seeds.length then
    IO.println "too few of them are accepted for this to say much"
    return 1
  return if wrong == 0 then 0 else 1
