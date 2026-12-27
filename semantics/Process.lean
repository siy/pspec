/-!
# What a process does

The meaning of a specification's steps: which may run when, what they leave behind, and what is undone when one fails.
Everything here can be run. `Derive.lean` has what the tool tells a reader about undoing, and `Try.lean` compares the two.

`Each.lean` adds `For each`, `Transactions.lean` transactions, and `Nested.lean` steps that run another specification. Left out so
far: `must follow`.
-/

namespace PS

/-- In a `For each` every item has its own facts. Such a fact names the list, and all that the list stands in, the outermost first.
Once the steps are written out for each item, `items` has the item in each of them, from 1. When it has fewer, the fact is all that is left of
the list as a whole. -/
structure Fact where
  name : String
  lists : List Nat := []
  items : List Nat := []
deriving DecidableEq, Repr

instance : Coe String Fact := ⟨fun name => { name }⟩

/-- `X is c`: the only kind of condition here. Two conditions exclude each other when they ask one fact for different cases. -/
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
  /-- All must hold. -/
  conditions : List Condition := []
  /-- Runs only when a step fails that has the same name as `instead`. -/
  fallback : Option Fact := none
  /-- The fallback that is tried when this one fails. Without it, the process fails. -/
  instead : Option Fact := none
  /-- The fallback is for some failures only, so this step can also end the process. -/
  onlySome : Bool := false
  /-- What a step waits for though it uses nothing of it: that a step ends which says so in `ends`. -/
  waits : List Fact := []
  ends : List Fact := []
deriving Repr

/-- The steps in position. A step is named by its position. -/
abbrev Process := List Step

/-- What nobody knows in advance: the case of each fact that is a choice, and which steps will fail and hand over to their fallback.
A step can also fail with something that its fallback is not for, or have none; then the process fails. -/
structure World where
  answer : Fact → String
  fails : Nat → Bool

def meet (one other : List Fact) : Bool := one.any other.contains

namespace Step

/-- It can fail with something that no fallback is for. -/
def canEnd (s : Step) : Bool := s.instead == none || s.onlySome

def changes (s : Step) : Bool := s.effect != .nothing

def isForGood (s : Step) : Bool := s.effect == .forGood

def restores (s : Step) : List Fact :=
  match s.effect with
  | .change facts => facts
  | _ => []

def holdsIn (w : World) (s : Step) : Bool := s.conditions.all fun c => w.answer c.fact == c.case

def excludes (s t : Step) : Bool :=
  s.conditions.any fun c => t.conditions.any fun d => c.fact == d.fact && c.case != d.case

/-- Whenever `t` runs, `s` runs too and does not fail, or the process does. -/
def runsWith (s t : Step) : Bool :=
  s.fallback == none && s.instead == none && s.conditions.all t.conditions.contains

end Step

/-- A property of the step at a position; there is none behind the end. -/
def at? (p : Process) (i : Nat) (f : Step → Bool) : Bool := (p[i]?).any f

def both? (p : Process) (i j : Nat) (f : Step → Step → Bool) : Bool :=
  (p[i]?).any fun s => (p[j]?).any (f s)

/-- `i` hands over to `k` when it fails. -/
def tries (p : Process) (i k : Nat) : Bool := both? p i k fun s t => s.instead != none && s.instead == t.fallback

/-- `i` fails, and its fallback is tried. -/
def handsOver (p : Process) (w : World) (i : Nat) : Bool := w.fails i && at? p i (·.instead != none)

/-- A step runs when its condition holds; a fallback, when one that tries it runs and fails. Chains longer than the process say
nothing new. -/
def runs (p : Process) (w : World) (k : Nat) : Bool := go p.length k
where
  go : Nat → Nat → Bool
    | 0, _ => false
    | n + 1, k => at? p k fun s =>
        s.holdsIn w && (s.fallback == none || (List.range p.length).any fun i => tries p i k && handsOver p w i && go n i)

/-- `j` waits for what `i` gives, for `i` to fail, or just for its end. -/
def feeds (p : Process) (i j : Nat) : Bool :=
  i != j && (both? p i j (fun s t => meet s.gives t.uses && !s.excludes t || meet s.ends t.waits) || tries p i j)

/-- `j` comes after `i`, directly or by way of others. Paths longer than the process say nothing new. -/
def before (p : Process) (i j : Nat) : Bool := go p.length i j
where
  go : Nat → Nat → Nat → Bool
    | 0, _, _ => false
    | n + 1, i, j => feeds p i j || (List.range p.length).any fun k => feeds p i k && go n k j

/-- What `k` uses up is there: of the steps that give it, one is done. -/
def isThere (p : Process) (done : List Nat) (k : Nat) : Bool :=
  at? p k fun s => s.replaces.all fun x =>
    !(p.any (·.gives.contains x)) || done.any fun i => at? p i (·.gives.contains x)

/-- Of the steps that ended, those that did not fail. -/
def succeeded (p : Process) (w : World) (ended : List Nat) : List Nat := ended.filter (!handsOver p w ·)

/-- Everything `k` waits for has ended. What does not run in this world is not waited for. -/
def mayStart (p : Process) (w : World) (ended : List Nat) (k : Nat) : Bool :=
  runs p w k && !ended.contains k && isThere p (succeeded p w ended) k
    && (List.range p.length).all fun i => !(before p i k && runs p w i) || ended.contains i

/-- What can have happened: the steps that ended, the latest first, also those that failed and handed over. Steps that do not
wait for each other end in any order. -/
inductive History (p : Process) (w : World) : List Nat → Prop where
  | start : History p w []
  | step {ended : List Nat} {k : Nat} : History p w ended → mayStart p w ended k → History p w (k :: ended)

/-! ## Changes in place -/

/-- `k` uses up what `i` gave. When never both run, it was given by another step. -/
def usesUp (p : Process) (k i : Nat) : Bool := both? p k i fun s t => meet s.replaces t.gives && !t.excludes s

/-- The changes in place after a history. A failed call left none, so only what is done counts. -/
def inPlace (p : Process) : List Nat → List Nat
  | [] => []
  | k :: done =>
    let rest := (inPlace p done).filter fun i => !usesUp p k i
    if at? p k (·.changes) then k :: rest else rest

/-- Everything that `k` used up of `i` is there again when `k` is undone. -/
def returnsAll (p : Process) (k i : Nat) : Bool :=
  both? p k i fun s t => t.gives.all fun x => !s.replaces.contains x || s.restores.contains x

/-- The changes that come back when `k` is undone, after the steps in `back`: those of which nothing is used up any more. A
change may have given several facts, and several steps may have used them up. -/
def broughtBack (p : Process) (done back : List Nat) (k : Nat) : List Nat :=
  done.filter fun i => at? p i (·.changes) && usesUp p k i
    && done.all fun j => !usesUp p j i || returnsAll p j i && (j == k || back.contains j)

/-- What undoing comes to: the steps undone, in order; those whose inverse failed; and what nobody looked at. -/
structure Undone where
  order : List Nat := []
  failed : List Nat := []
  left : List Nat := []
deriving DecidableEq, Repr

/-- Undoes what is in place below position `n`, latest first. `fails` says whose inverse fails. Undoing goes on after one that
fails, but what that one would have brought back stays gone. `back` has the steps undone so far. -/
def undo (p : Process) (done : List Nat) (fails : Nat → Bool) : Nat → List Nat → List Nat → Undone
  | 0, left, _ => { left }
  | k + 1, left, back =>
    if left.contains k then
      if fails k then
        let rest := undo p done fails k (left.filter (· != k)) back
        { rest with failed := k :: rest.failed }
      else
        let rest := undo p done fails k (left.filter (· != k) ++ broughtBack p done back k) (k :: back)
        { rest with order := k :: rest.order }
    else
      undo p done fails k left back

/-- How a failed process ends. -/
inductive Ending where
  /-- A person gets the list of those whose inverse `failed`. -/
  | undone (all : Undone)
  /-- Nothing is undone; a person gets the list of what is in place. -/
  | recorded (inPlace : List Nat)
deriving DecidableEq, Repr

/-- `done` has also what was running when the process failed, and ended well after it. -/
def ending (p : Process) (done : List Nat) (fails : Nat → Bool) : Ending :=
  if done.any fun k => at? p k (·.isForGood) then
    .recorded (inPlace p done)
  else
    .undone (undo p done fails p.length (inPlace p done) [])

/-! ## When a step fails, others may still run -/

/-- Nothing new starts, and what runs may end. That is the same as if it had ended before: so everything that is said about
a failure after some history holds for the steps that were running too. -/
theorem running_may_end {p : Process} {w : World} {ended : List Nat} {r f : Nat} (hd : History p w ended)
    (hr : mayStart p w ended r = true) (hf : mayStart p w ended f = true) (hne : r ≠ f) :
    History p w (r :: ended) ∧ mayStart p w (r :: ended) f = true := by
  refine ⟨.step hd hr, ?_⟩
  have more : ∀ i ∈ succeeded p w ended, i ∈ succeeded p w (r :: ended) := by
    intro i hi
    have ⟨h, g⟩ := List.mem_filter.mp hi
    exact List.mem_filter.mpr ⟨List.mem_cons_of_mem _ h, g⟩
  have still : isThere p (succeeded p w ended) f = true → isThere p (succeeded p w (r :: ended)) f = true := by
    unfold isThere at?
    cases p[f]? with
    | none => simp
    | some s =>
      simp only [Option.any_some, List.all_eq_true, Bool.or_eq_true, List.any_eq_true]
      exact fun h x hx => (h x hx).imp id fun ⟨i, hi, g⟩ => ⟨i, more i hi, g⟩
  unfold mayStart at hf ⊢
  simp only [Bool.and_eq_true, List.all_eq_true, Bool.or_eq_true, Bool.not_eq_true', List.contains_cons,
    Bool.or_eq_false_iff, beq_eq_false_iff_ne] at hf ⊢
  exact ⟨⟨⟨hf.1.1.1, fun h => hne h.symm, hf.1.1.2⟩, still hf.1.2⟩, fun i hi => (hf.2 i hi).imp id Or.inr⟩

/-! ## Nothing is forgotten -/

/-- What a step uses up was given before it. The order of the steps sees to that, because a step uses what it replaces. -/
def UsesUpEarlier (p : Process) : Prop :=
  ∀ k i, usesUp p k i = true → i < k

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

theorem undo_leaves_nothing {p : Process} (hp : UsesUpEarlier p) (done : List Nat) (fails : Nat → Bool) :
    ∀ n left back, (∀ i ∈ left, i < n) → (undo p done fails n left back).left = [] := by
  intro n
  induction n with
  | zero =>
    intro left _ h
    cases left with
    | nil => rfl
    | cons i _ => exact absurd (h i (by simp)) (Nat.not_lt_zero i)
  | succ k ih =>
    intro left back h
    have others : ∀ i ∈ left.filter (· != k), i < k := by
      intro i hi
      have ⟨hm, hne⟩ := List.mem_filter.mp hi
      have := h i hm
      have : i ≠ k := by simpa using hne
      omega
    unfold undo
    split
    · split
      · exact ih _ _ others
      · apply ih
        intro i hi
        rcases List.mem_append.mp hi with hi | hi
        · exact others i hi
        · have hb := (List.mem_filter.mp hi).2
          simp only [Bool.and_eq_true] at hb
          exact hp k i hb.1.2
    · rename_i hk
      apply ih
      intro i hi
      have := h i hi
      have : i ≠ k := by
        rintro rfl
        exact hk (by simpa using hi)
      omega

/-- Every change that is in place is undone, or its inverse was tried and failed. -/
theorem undo_tries_everything (p : Process) (done : List Nat) (fails : Nat → Bool) :
    ∀ n left back, ∀ i ∈ left, i < n →
      i ∈ (undo p done fails n left back).order ∨ i ∈ (undo p done fails n left back).failed := by
  intro n
  induction n with
  | zero => intro _ _ i _ h; exact absurd h (Nat.not_lt_zero i)
  | succ k ih =>
    intro left back i hi hlt
    unfold undo
    by_cases hik : i = k
    · subst hik
      have : left.contains i = true := by simpa using hi
      simp only [this, ite_true]
      split <;> simp
    · have hk : i < k := by omega
      have hf : i ∈ left.filter (· != k) := List.mem_filter.mpr ⟨hi, by simpa using hik⟩
      split
      · split
        · exact (ih _ _ i hf hk).imp id (List.mem_cons_of_mem _)
        · exact (ih _ _ i (List.mem_append_left _ hf) hk).imp (List.mem_cons_of_mem _) id
      · exact ih _ _ i hi hk

/-- A person is told of nothing else than what could not be undone. -/
theorem undo_records_failures_only (p : Process) (done : List Nat) (fails : Nat → Bool) :
    ∀ n left back, ∀ i ∈ (undo p done fails n left back).failed, fails i = true := by
  intro n
  induction n with
  | zero => intro left _ i h; simp [undo] at h
  | succ k ih =>
    intro left back i
    unfold undo
    split
    · split
      · rename_i hk
        intro h
        rcases List.mem_cons.mp h with rfl | h
        · exact hk
        · exact ih _ _ i h
      · exact ih _ _ i
    · exact ih _ _ i

/-- How a failed process ends well: every change in place is undone, or a person is told of it. -/
def Accounted (p : Process) (done : List Nat) (fails : Nat → Bool) : Ending → Prop
  | .recorded all => all = inPlace p done
  | .undone u => u.left = [] ∧ (∀ i ∈ u.failed, fails i = true) ∧ ∀ i ∈ inPlace p done, i ∈ u.order ∨ i ∈ u.failed

/-- Whatever happened before a failure, and whichever inverse fails. -/
theorem clean_or_recorded {p : Process} (hp : UsesUpEarlier p) (done : List Nat) (fails : Nat → Bool) :
    Accounted p done fails (ending p done fails) := by
  unfold ending
  split
  · rfl
  · exact ⟨undo_leaves_nothing hp done fails _ _ _ (inPlace_lt p done), undo_records_failures_only p done fails _ _ _,
      fun i hi => undo_tries_everything p done fails _ _ _ i hi (inPlace_lt p done i hi)⟩

end PS
