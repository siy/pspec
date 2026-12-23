import Process

/-!
# What a reader is told

For a step that fails, the tool says in advance what is undone, whatever happened until then. This is that derivation, and
the theorem that it says the same as the meaning does. The theorem is stated and not proved yet; `Try.lean` tests it.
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

/-- The changes that may be in place when `f` fails. -/
def possible (p : Process) (f : Nat) : List Nat :=
  (List.range p.length).filter fun i =>
    i != f && at? p i (·.changes) && !before p f i && !both? p i f Step.excludes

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

/-- What the tool refuses, or sees to by putting the steps in order. For every two steps `s` and `t`, at `i` and `j`:

- who gives a fact stands before who uses it;
- a step uses what it replaces, and restores only what it replaced; one that changes nothing replaces nothing;
- two steps give or use up the same fact only when they exclude each other. -/
def wellFormed (p : Process) : Bool :=
  p.all (fun s => s.replaces.all s.uses.contains && s.restores.all s.replaces.contains && s.gives.length <= 1
      && (s.changes || s.replaces.isEmpty))
    && (List.range p.length).all fun i => (List.range p.length).all fun j => both? p i j fun s t =>
      (!meet s.gives t.uses || i < j)
        && (i == j || !(meet s.gives t.gives || meet s.replaces t.replaces) || s.excludes t)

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

theorem restoresEarlier_of_wellFormed {p : Process} (hp : wellFormed p = true) : RestoresEarlier p := by
  intro k i h
  have ⟨hk, hi⟩ := both?_lt h
  unfold wellFormed at hp
  simp only [Bool.and_eq_true, List.all_eq_true] at hp
  have hs := hp.1 p[k] (List.getElem_mem hk)
  have hij := hp.2 i (List.mem_range.mpr hi) k (List.mem_range.mpr hk)
  simp only [both?, List.getElem?_eq_getElem hk, List.getElem?_eq_getElem hi, Option.any_some, meet,
    List.any_eq_true, List.contains_iff_mem] at h
  have ⟨x, hx, hg⟩ := h
  have hr : x ∈ p[k].replaces := by simpa using hs.1.1.2 x hx
  have hu : x ∈ p[k].uses := by simpa using hs.1.1.1 x hr
  have hm : meet p[i].gives p[k].uses = true := by
    simp only [meet, List.any_eq_true, List.contains_iff_mem]
    exact ⟨x, hg, hu⟩
  simp only [both?, List.getElem?_eq_getElem hk, List.getElem?_eq_getElem hi, Option.any_some, hm,
    Bool.and_eq_true, Bool.or_eq_true, Bool.not_true, decide_eq_true_eq] at hij
  simpa using hij.1

/-- For every process that the tool accepts, and whichever inverse fails: every change is undone, or a person is told of it. -/
theorem accepted_is_clean_or_recorded {p : Process} (hp : wellFormed p = true) (done : List Nat) (fails : Nat → Bool) :
    Accounted p done fails (ending p done fails) :=
  clean_or_recorded (restoresEarlier_of_wellFormed hp) done fails

/-- The derivation is right: in every world, after everything that can have happened when `f` fails, the reader expects
what is done. -/
def DerivationIsRight : Prop :=
  ∀ (p : Process), wellFormed p = true → ∀ (w : World) (done : List Nat) (f : Nat) (fails : Nat → Bool),
    History p w done → mayStart p w done f = true →
      (derive p f).read done fails = (ending p done fails).read

end PS
