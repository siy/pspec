import Right

/-!
# Transactions

The calls of a transaction happen together or not at all. What makes that so is that they count only from the commit on. Here
that is a step of its own behind the last call: the calls alone leave nothing, and the commit makes the whole change. It gives
what they give, uses up what they use up, and has the inverse of the transaction. So a process with transactions is a process
like any other, only that one change may give several facts.

The text names the transaction where the commit stands. Nobody has to know that there is one.
-/

namespace PS

/-- A step, and the transaction that its call belongs to. Its effect says what the transaction's inverse restores of what it
uses up. -/
structure Called where
  step : Step
  within : Option String := none
deriving Repr

abbrev Calls := List Called

namespace Calls

def members (p : Calls) (name : String) : List Step := (p.filter (·.within == some name)).map (·.step)

def given (p : Calls) (name : String) : List Fact := (p.members name).flatMap (·.gives)

end Calls

/-- What one call gives another of the same transaction, before anybody else can have it. -/
def inside (name : String) (x : Fact) : Fact := { x with name := name ++ "/" ++ x.name }

/-- That a call of the transaction is done. -/
def called (name : String) : Fact := { name := name ++ "/" }

/-- A call before the commit: it changes nothing yet. -/
def Calls.pending (p : Calls) (name : String) (s : Step) : Step :=
  { s with
    uses := s.uses.map fun x => if (p.given name).contains x then inside name x else x
    gives := s.gives.map (inside name)
    replaces := []
    effect := .nothing
    ends := [called name] }

/-- What one call gave and another of the same transaction used up is still given, because others may want to know it, and wait for
the commit then. But nobody can use it up again. -/
def Calls.commit (p : Calls) (name : String) : Step :=
  let all := p.members name
  let replaced := all.flatMap (·.replaces)
  let taken := replaced.filter fun x => !(p.given name).contains x
  { name
    uses := taken
    gives := p.given name
    replaces := taken
    effect := .change ((all.flatMap (·.restores)).filter taken.contains)
    conditions := (all.head?.map (·.conditions)).getD []
    waits := [called name] }

/-- The process with a commit behind the last call of each transaction. -/
def Calls.committed (p : Calls) : Process :=
  p.zipIdx.flatMap fun (c, i) => match c.within with
    | none => [c.step]
    | some name => p.pending name c.step :: if (p.drop (i + 1)).any (·.within == some name) then [] else [p.commit name]

/-- Nobody else uses up what one call of a transaction gave and another one used up. -/
def Calls.usedUpInside (p : Calls) : Bool :=
  p.all fun c => c.within.all fun name => p.all fun d =>
    d.within == c.within || !d.step.replaces.any fun x => c.step.replaces.contains x && (p.given name).contains x

/-- No two calls of a transaction use up the same fact: there is only one. -/
def Calls.usedUpOnce (p : Calls) : Bool :=
  p.all fun c => c.within.all fun name => decide ((p.members name).flatMap (·.replaces.eraseDups)).Nodup

/-- What the tool refuses, or sees to by putting the steps in order. A transaction has only calls that change something and can
be undone, all under the same conditions, and none is a fallback or has one. The rest is said of the process with the commits. -/
def Calls.wellFormed (p : Calls) : Bool :=
  PS.wellFormed p.committed && p.usedUpInside && p.usedUpOnce && p.all fun c => c.within.all fun name =>
    c.step.changes && !c.step.isForGood && c.step.fallback == none && c.step.instead == none
      && c.step.conditions == (p.commit name).conditions

/-- The reader is told what is done, also with transactions. -/
theorem transactions_are_right {p : Calls} (hp : p.wellFormed = true) (w : World) (ended : List Nat) (f : Nat) (fails : Nat → Bool)
    (hh : History p.committed w ended) (hf : mayStart p.committed w ended f = true)
    (hi : at? p.committed f (·.instead == none) = true) :
    (derive p.committed f).read (succeeded p.committed w ended) fails =
      (ending p.committed (succeeded p.committed w ended) fails).read :=
  derivation_is_right p.committed (by unfold Calls.wellFormed at hp; simp only [Bool.and_eq_true] at hp; exact hp.1.1.1) w ended f fails hh hf hi

/-! ## Half a transaction is nothing -/

/-- What comes before a step has ended before it, if it runs. -/
theorem before_ended {p : Process} {w : World} {ended : List Nat} {m c : Nat} (hh : History p w ended)
    (first : before p m c = true) (hm : m < p.length) (hr : runs p w m = true) (h : c ∈ ended) : m ∈ ended := by
  induction hh with
  | start => cases h
  | @step ended k _ hk ih =>
    rcases List.mem_cons.mp h with rfl | h
    · unfold mayStart at hk
      simp only [Bool.and_eq_true, List.all_eq_true] at hk
      have := hk.2 m (List.mem_range.mpr hm)
      rw [first, hr] at this
      exact List.mem_cons_of_mem _ (by simpa using this)
    · exact List.mem_cons_of_mem _ (ih h)

/-- What a step waits for has ended before it, if it runs. -/
theorem waited_for {p : Process} {w : World} {ended : List Nat} {m c : Nat} (hh : History p w ended)
    (fed : both? p m c (fun s t => meet s.ends t.waits) = true) (hne : m ≠ c) (hr : runs p w m = true) (h : c ∈ ended) :
    m ∈ ended := by
  refine before_ended hh (before_of_feeds ?_) (both?_lt fed).1 hr h
  unfold feeds
  rw [Bool.and_eq_true, Bool.or_eq_true]
  obtain ⟨s, t, hs, ht, e⟩ := both?_iff.mp fed
  exact ⟨by simpa using hne, .inl (both?_iff.mpr ⟨s, t, hs, ht, by simp [e]⟩)⟩

/-- A commit comes after every call of its transaction that runs. -/
theorem commit_waits {p : Calls} {name : String} {s : Step} {w : World} {ended : List Nat} {m c : Nat}
    (hh : History p.committed w ended) (hm : p.committed[m]? = some (p.pending name s)) (hc : p.committed[c]? = some (p.commit name))
    (hne : m ≠ c) (hr : runs p.committed w m = true) (h : c ∈ ended) : m ∈ ended :=
  waited_for hh (both?_iff.mpr ⟨_, _, hm, hc, by simp [Calls.pending, Calls.commit, meet]⟩) hne hr h

/-- Only what is done is undone or tried. -/
theorem undo_only_done (p : Process) (done : List Nat) (fails : Nat → Bool) :
    ∀ n left back, (∀ i ∈ left, i ∈ done) →
      ∀ i, i ∈ (undo p done fails n left back).order ∨ i ∈ (undo p done fails n left back).failed → i ∈ done := by
  intro n
  induction n with
  | zero => intro left back _ i h; simp [undo] at h
  | succ k ih =>
    intro left back hl i
    have rest : ∀ j ∈ left.filter (· != k), j ∈ done := fun j hj => hl j (List.mem_filter.mp hj).1
    unfold undo
    split
    · rename_i hk
      have hk : k ∈ done := hl k (by simpa using hk)
      split
      · rintro (h | h)
        · exact ih _ _ rest i (.inl h)
        · rcases List.mem_cons.mp h with rfl | h
          · exact hk
          · exact ih _ _ rest i (.inr h)
      · have more : ∀ j ∈ left.filter (· != k) ++ broughtBack p done back k, j ∈ done := by
          intro j hj
          rcases List.mem_append.mp hj with hj | hj
          · exact rest j hj
          · exact (List.mem_filter.mp hj).1
        rintro (h | h)
        · rcases List.mem_cons.mp h with rfl | h
          · exact hk
          · exact ih _ _ more i (.inl h)
        · exact ih _ _ more i (.inr h)
    · exact ih _ _ hl i

theorem inPlace_done (p : Process) (done : List Nat) : ∀ i ∈ inPlace p done, i ∈ done := by
  induction done with
  | nil => simp [inPlace]
  | cons k done ih =>
    intro i hi
    unfold inPlace at hi
    split at hi
    · rcases List.mem_cons.mp hi with rfl | hi
      · simp
      · exact List.mem_cons_of_mem _ (ih i (List.mem_filter.mp hi).1)
    · exact List.mem_cons_of_mem _ (ih i (List.mem_filter.mp hi).1)

/-- What is not done is not undone, and nobody is told of it. -/
theorem not_told {p : Process} {done : List Nat} {c : Nat} (fails : Nat → Bool) (out : c ∉ done) :
    match ending p done fails with
    | .undone u => c ∉ u.order ∧ c ∉ u.failed
    | .recorded all => c ∉ all := by
  have place := inPlace_done p done
  unfold ending
  split
  · rename_i e
    split at e
    · cases e
    · cases e
      have := undo_only_done p done fails p.length (inPlace p done) [] place c
      exact ⟨fun h => out (this (.inl h)), fun h => out (this (.inr h))⟩
  · rename_i e
    split at e
    · cases e; exact fun h => out (place c h)
    · cases e

/-- As long as one call of a transaction that runs has not ended, nothing of the transaction is in place, nothing of it is undone,
and nobody is told of it. The calls themselves never are: they change nothing. -/
theorem half_is_nothing {p : Calls} {name : String} {s : Step} {w : World} {ended : List Nat} {m c : Nat} (fails : Nat → Bool)
    (hh : History p.committed w ended) (hm : p.committed[m]? = some (p.pending name s)) (hc : p.committed[c]? = some (p.commit name))
    (hne : m ≠ c) (runs : PS.runs p.committed w m = true) (h : m ∉ ended) :
    match ending p.committed (succeeded p.committed w ended) fails with
    | .undone u => c ∉ u.order ∧ c ∉ u.failed
    | .recorded all => c ∉ all :=
  not_told fails fun hd => h (commit_waits hh hm hc hne runs (List.mem_filter.mp hd).1)

end PS
