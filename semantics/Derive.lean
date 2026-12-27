import Process

/-!
# What a reader is told

For a step that fails, the tool says in advance what is undone, whatever happened until then. This is that derivation, and
the theorem that it says the same as the meaning does. `Right.lean` proves it, and `Try.lean` tests it.
-/

namespace PS

/-- One line of the undo. `certain` is false for `if done`. The change is gone once all steps of one of `goneWith` are done.
Each of `backWith` is a way in which it was used up and comes back: when its steps are done and undoing the last of them
fails, the change stays gone. -/
structure Reversal where
  step : Nat
  certain : Bool
  goneWith : List (List Nat)
  backWith : List (List Nat)
deriving Repr

inductive Told where
  | recorded
  /-- Nothing is undone when one of `stops` is done. -/
  | undo (parts : List Reversal) (stops : List Nat)
deriving Repr

/-- `i` is certainly done when `j` runs. -/
def isDoneBy (p : Process) (i j : Nat) : Bool := before p i j && both? p i j Step.runsWith

/-- `f` is tried only because `i` failed, directly or through other fallbacks. -/
def isReplacedBy (p : Process) (i f : Nat) : Bool := go p.length f
where
  go : Nat → Nat → Bool
    | 0, _ => false
    | n + 1, f => (List.range p.length).any fun j => tries p j f && (i == j || go n j)

/-- The changes that may be in place when `f` fails. -/
def possible (p : Process) (f : Nat) : List Nat :=
  (List.range p.length).filter fun i =>
    i != f && at? p i (·.changes) && !before p f i && !both? p i f Step.excludes && !isReplacedBy p i f

/-- The ways in which the change of `i` goes for good, each with the steps that must all be done. Each step on such a way
stands later than the one before it, so there are no more of them than steps. -/
def removals (p : Process) (among : List Nat) (i : Nat) : List (List Nat) := go p.length i
where
  go : Nat → Nat → List (List Nat)
    | 0, _ => []
    | n + 1, i =>
      (among.filter fun k => usesUp p k i && !at? p k (·.isForGood)).flatMap fun k =>
        if both? p k i fun s t => meet s.restores t.gives then (go n k).map (k :: ·) else [[k]]

/-- The ways from the change of `i` to a step that must be undone first to have it back: the one that used it up and gives it
back, or one that did so to that one. -/
def returns (p : Process) (among : List Nat) (i : Nat) : List (List Nat) := go p.length i
where
  go : Nat → Nat → List (List Nat)
    | 0, _ => []
    | n + 1, i =>
      (among.filter fun k => usesUp p k i && !at? p k (·.isForGood) && both? p k i fun s t => meet s.restores t.gives).flatMap
        fun k => [k] :: (go n k).map (k :: ·)

def derive (p : Process) (f : Nat) : Told :=
  let among := possible p f
  let stops := among.filter fun i => at? p i (·.isForGood)
  if stops.any (isDoneBy p · f) then
    .recorded
  else
    let parts := among.reverse.filterMap fun i =>
      let ways := (removals p among i).map (·.filter fun k => !isDoneBy p k f)
      if stops.contains i || ways.contains [] then none
      else some { step := i, certain := isDoneBy p i f, goneWith := ways, backWith := returns p among i }
    .undo parts stops

/-- What a reader who knows which steps are done, and whose inverse fails, takes from it: what is undone, and what a person is
told of. Nothing when nothing is undone. -/
def Told.read (done : List Nat) (fails : Nat → Bool) : Told → Option (List Nat × List Nat)
  | .recorded => none
  | .undo parts stops =>
    if stops.any done.contains then none
    else
      let tried := (parts.filter fun r =>
        (r.certain || done.contains r.step) && !r.goneWith.any (·.all done.contains)
          && !r.backWith.any fun way => way.all done.contains && way.getLast?.any fails).map (·.step)
      some (tried.filter (!fails ·), tried.filter fails)

def Ending.read : Ending → Option (List Nat × List Nat)
  | .undone u => some (u.order, u.failed)
  | .recorded _ => none

/-- Some step tries `k`, and all that do are such. One is not enough, because it may be another one that fails. -/
def triedOnlyAfter (p : Process) (k : Nat) (such : Nat → Bool) : Bool :=
  (List.range p.length).any (tries p · k) && (List.range p.length).all fun i => !tries p i k || such i

/-- Never both, not even when one fails. -/
def neverWith (p : Process) (i j : Nat) : Bool := go p.length i j
where
  go : Nat → Nat → Nat → Bool
    | 0, _, _ => false
    | n + 1, i, j => both? p i j Step.excludes || triedOnlyAfter p i (go n · j) || triedOnlyAfter p j (go n i ·)

/-- `i` never runs when `j` succeeds. -/
def insteadOf (p : Process) (i j : Nat) : Bool := go p.length i
where
  go : Nat → Nat → Bool
    | 0, _ => false
    | n + 1, i => neverWith p i j || triedOnlyAfter p i fun t => t == j || go n t

/-- Never both with success. -/
def either (p : Process) (i j : Nat) : Bool := insteadOf p i j || insteadOf p j i

/-- `k` gives the change of `i` back when it is undone. -/
def givesBack (p : Process) (k i : Nat) : Bool := usesUp p k i && both? p k i fun s t => meet s.restores t.gives

/-- What the tool refuses, or sees to by putting the steps in order. For every two steps `s` and `t`, at `i` and `j`:

- who gives a fact stands before who uses it, unless never both run; and before who uses it up, unless their conditions exclude
  each other;
- a step uses what it replaces, and restores only what it replaced; one that changes nothing replaces nothing;
- a step that restores something of what another one gave restores all that it used up of it;
- two steps give or use up the same fact only when never both succeed;
- a fallback stands behind the step that tries it, has no condition of its own, and two steps try the same one only when never
  both run. -/
def wellFormed (p : Process) : Bool :=
  p.all (fun s => s.replaces.all s.uses.contains && s.restores.all s.replaces.contains
      && (s.changes || s.replaces.isEmpty) && (s.fallback == none || s.conditions.isEmpty))
    && (List.range p.length).all fun i => (List.range p.length).all fun j => both? p i j fun s t =>
      (!meet s.gives t.uses || i < j || s.excludes t || !meet s.gives t.replaces && neverWith p i j)
        && (i == j || !(meet s.gives t.gives || meet s.replaces t.replaces) || either p i j)
        && (s.instead == none || s.instead != t.fallback || i < j)
        && (i == j || s.instead == none || s.instead != t.instead || neverWith p i j)
        && (!meet t.restores s.gives || returnsAll p j i)

theorem both?_lt {p : Process} {i j : Nat} {f : Step → Step → Bool} (h : both? p i j f = true) :
    i < p.length ∧ j < p.length := by
  unfold both? at h
  constructor
  · by_cases hi : i < p.length
    · exact hi
    · simp [List.getElem?_eq_none (Nat.le_of_not_lt hi)] at h
  · by_cases hj : j < p.length
    · exact hj
    · simp [List.getElem?_eq_none (Nat.le_of_not_lt hj)] at h

theorem usesUpEarlier_of_wellFormed {p : Process} (hp : wellFormed p = true) : UsesUpEarlier p := by
  intro k i h
  unfold usesUp at h
  have ⟨hk, hi⟩ := both?_lt h
  unfold wellFormed at hp
  simp only [Bool.and_eq_true, List.all_eq_true] at hp
  have hs := hp.1 p[k] (List.getElem_mem hk)
  have hij := hp.2 i (List.mem_range.mpr hi) k (List.mem_range.mpr hk)
  simp only [both?, List.getElem?_eq_getElem hk, List.getElem?_eq_getElem hi, Option.any_some, meet,
    List.any_eq_true, List.contains_iff_mem, Bool.and_eq_true, Bool.not_eq_true'] at h
  have ⟨⟨x, hx, hg⟩, hn⟩ := h
  have hu : x ∈ p[k].uses := by simpa using hs.1.1.1 x hx
  have hm : meet p[i].gives p[k].uses = true := by
    simp only [meet, List.any_eq_true, List.contains_iff_mem]
    exact ⟨x, hg, hu⟩
  have hr : meet p[i].gives p[k].replaces = true := by
    simp only [meet, List.any_eq_true, List.contains_iff_mem]
    exact ⟨x, hg, hx⟩
  simp only [both?, List.getElem?_eq_getElem hk, List.getElem?_eq_getElem hi, Option.any_some, hm, hr, hn,
    Bool.and_eq_true, Bool.or_eq_true, Bool.not_true, Bool.false_and, decide_eq_true_eq] at hij
  simpa using hij.1.1.1.1

/-- For every process that the tool accepts, and whichever inverse fails: every change is undone, or a person is told of it. -/
theorem accepted_is_clean_or_recorded {p : Process} (hp : wellFormed p = true) (done : List Nat) (fails : Nat → Bool) :
    Accounted p done fails (ending p done fails) :=
  clean_or_recorded (usesUpEarlier_of_wellFormed hp) done fails

/-- The derivation is right: in every world, after everything that can have happened when `f` fails and with it the process, the
reader expects what is done. `f` may have a fallback, as long as it is not tried: it is not for this failure. -/
def DerivationIsRight : Prop :=
  ∀ (p : Process), wellFormed p = true → ∀ (w : World) (ended : List Nat) (f : Nat) (fails : Nat → Bool),
    History p w ended → mayStart p w ended f = true → handsOver p w f = false →
      (derive p f).read (succeeded p w ended) fails = (ending p (succeeded p w ended) fails).read

end PS
