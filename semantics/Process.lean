/-!
# What a process does

The meaning of a specification's steps: which may run when, what they leave behind, and what is undone when one fails.
Everything here can be run. `Derive.lean` has what the tool tells a reader about undoing, and `Try.lean` compares the two.

Left out so far: `For each`, steps that run another specification, fallbacks, transactions, and `must follow`.
-/

namespace PS

abbrev Fact := String

/-- `X is c`: the only condition here. Two conditions exclude each other when they ask one fact for different cases. -/
structure Condition where
  fact : Fact
  case : String
deriving DecidableEq, Repr

/-- What a call does outside. The inverse of a change may restore what the call used up. -/
inductive Effect where
  | nothing
  | change (restores : List Fact)
  | forGood
deriving DecidableEq, Repr

structure Step where
  name : String
  uses : List Fact := []
  gives : List Fact := []
  replaces : List Fact := []
  effect : Effect := .nothing
  condition : Option Condition := none
deriving Repr

/-- The steps in position. A step is named by its position. -/
abbrev Process := List Step

/-- The case of each fact that is a choice. Nobody knows it in advance. -/
abbrev World := Fact → String

def meet (one other : List Fact) : Bool := one.any other.contains

namespace Step

def changes (s : Step) : Bool := s.effect != .nothing

def isForGood (s : Step) : Bool := s.effect == .forGood

def restores (s : Step) : List Fact :=
  match s.effect with
  | .change facts => facts
  | _ => []

def runsIn (w : World) (s : Step) : Bool :=
  match s.condition with
  | none => true
  | some c => w c.fact == c.case

def excludes (s t : Step) : Bool :=
  match s.condition, t.condition with
  | some c, some d => c.fact == d.fact && c.case != d.case
  | _, _ => false

/-- Whenever `t` runs, `s` runs too. -/
def runsWith (s t : Step) : Bool :=
  s.condition == none || s.condition == t.condition

end Step

/-- A property of the step at a position; there is none behind the end. -/
def at? (p : Process) (i : Nat) (f : Step → Bool) : Bool := (p[i]?).any f

def both? (p : Process) (i j : Nat) (f : Step → Step → Bool) : Bool :=
  (p[i]?).any fun s => (p[j]?).any (f s)

/-- `j` waits for what `i` gives. -/
def feeds (p : Process) (i j : Nat) : Bool :=
  i != j && both? p i j fun s t => meet s.gives t.uses && !s.excludes t

/-- `j` comes after `i`, directly or by way of others. Paths longer than the process say nothing new. -/
def before (p : Process) (i j : Nat) : Bool := go p.length i j
where
  go : Nat → Nat → Nat → Bool
    | 0, _, _ => false
    | n + 1, i, j => feeds p i j || (List.range p.length).any fun k => feeds p i k && go n k j

/-- Everything `k` waits for is done. What does not run in this world is not waited for. -/
def mayStart (p : Process) (w : World) (done : List Nat) (k : Nat) : Bool :=
  at? p k (·.runsIn w) && !done.contains k
    && (List.range p.length).all fun i => !(before p i k && at? p i (·.runsIn w)) || done.contains i

/-- What can have happened, the latest first. Steps that do not wait for each other end in any order. -/
inductive History (p : Process) (w : World) : List Nat → Prop where
  | start : History p w []
  | step {done : List Nat} {k : Nat} : History p w done → mayStart p w done k → History p w (k :: done)

/-! ## Changes in place -/

/-- `k` uses up what `i` gave. -/
def usesUp (p : Process) (k i : Nat) : Bool := both? p k i fun s t => meet s.replaces t.gives

/-- The changes in place after a history. A failed call left none, so only what is done counts. -/
def inPlace (p : Process) : List Nat → List Nat
  | [] => []
  | k :: done =>
    let rest := (inPlace p done).filter fun i => !usesUp p k i
    if at? p k (·.changes) then k :: rest else rest

/-- The changes that come back when `k` is undone. -/
def broughtBack (p : Process) (done : List Nat) (k : Nat) : List Nat :=
  done.filter fun i => at? p i (·.changes) && both? p k i fun s t => meet s.restores t.gives

/-- Undoes what is in place below position `n`, latest first. Gives the steps undone, in order, and what is left. -/
def undo (p : Process) (done : List Nat) : Nat → List Nat → List Nat × List Nat
  | 0, left => ([], left)
  | k + 1, left =>
    if left.contains k then
      let (undone, rest) := undo p done k (left.filter (· != k) ++ broughtBack p done k)
      (k :: undone, rest)
    else
      undo p done k left

/-- How a failed process ends. -/
inductive Ending where
  /-- Undone in this order; `left` is still in place. -/
  | undone (order : List Nat) (left : List Nat)
  /-- Nothing is undone; a person gets the list of what is in place. -/
  | recorded (inPlace : List Nat)
deriving DecidableEq, Repr

def ending (p : Process) (done : List Nat) : Ending :=
  if done.any fun k => at? p k (·.isForGood) then
    .recorded (inPlace p done)
  else
    let (order, left) := undo p done p.length (inPlace p done)
    .undone order left

/-! ## Nothing is forgotten -/

/-- What a step restores was given before it. The order of the steps sees to that, because a step uses what it replaces. -/
def RestoresEarlier (p : Process) : Prop :=
  ∀ k i, both? p k i (fun s t => meet s.restores t.gives) = true → i < k

theorem at?_lt {p : Process} {i : Nat} {f : Step → Bool} (h : at? p i f = true) : i < p.length := by
  unfold at? at h
  by_cases hi : i < p.length
  · exact hi
  · simp [List.getElem?_eq_none (Nat.le_of_not_lt hi)] at h

theorem inPlace_lt (p : Process) (done : List Nat) : ∀ i ∈ inPlace p done, i < p.length := by
  induction done with
  | nil => simp [inPlace]
  | cons k done ih =>
    intro i hi
    unfold inPlace at hi
    split at hi
    · rename_i hk
      rcases List.mem_cons.mp hi with rfl | hi
      · exact at?_lt hk
      · exact ih i (List.mem_filter.mp hi).1
    · exact ih i (List.mem_filter.mp hi).1

theorem undo_leaves_nothing {p : Process} (hp : RestoresEarlier p) (done : List Nat) :
    ∀ n left, (∀ i ∈ left, i < n) → (undo p done n left).2 = [] := by
  intro n
  induction n with
  | zero =>
    intro left h
    cases left with
    | nil => rfl
    | cons i _ => exact absurd (h i (by simp)) (Nat.not_lt_zero i)
  | succ k ih =>
    intro left h
    unfold undo
    split
    · apply ih
      intro i hi
      rcases List.mem_append.mp hi with hi | hi
      · have ⟨hm, hne⟩ := List.mem_filter.mp hi
        have := h i hm
        have : i ≠ k := by simpa using hne
        omega
      · have hb := (List.mem_filter.mp hi).2
        simp only [Bool.and_eq_true] at hb
        exact hp k i hb.2
    · rename_i hk
      apply ih
      intro i hi
      have := h i hi
      have : i ≠ k := by
        rintro rfl
        exact hk (by simpa using hi)
      omega

/-- Whatever happened before a failure: every change is undone, or a person is told of every change in place. -/
theorem clean_or_recorded {p : Process} (hp : RestoresEarlier p) (done : List Nat) :
    (∃ order, ending p done = .undone order []) ∨ ending p done = .recorded (inPlace p done) := by
  unfold ending
  split
  · exact Or.inr rfl
  · refine Or.inl ⟨(undo p done p.length (inPlace p done)).1, ?_⟩
    have := undo_leaves_nothing hp done p.length (inPlace p done) (inPlace_lt p done)
    simp [this]

end PS
