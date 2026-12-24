import Derive

/-!
# The reader is told what is done

`derivation_is_right`: for every process that the tool accepts, in every world, after everything that can have happened, and
whichever inverse fails, what a reader takes from the derivation is what undoing does.

The proof follows each change to the step that used it up, if one did, and from there to the one that used that up. The
text of the tool and the undo both go along this chain, and there is only one: two steps use up one fact only when never
both run.
-/

namespace PS

/-! ## Reading the definitions -/

theorem at?_iff {p : Process} {i : Nat} {f : Step → Bool} : at? p i f = true ↔ ∃ s, p[i]? = some s ∧ f s = true := by
  unfold at?
  cases p[i]? <;> simp

theorem both?_iff {p : Process} {i j : Nat} {f : Step → Step → Bool} :
    both? p i j f = true ↔ ∃ s t, p[i]? = some s ∧ p[j]? = some t ∧ f s t = true := by
  unfold both?
  cases p[i]? <;> cases p[j]? <;> simp

theorem meet_iff {a b : List Fact} : meet a b = true ↔ ∃ x, x ∈ a ∧ x ∈ b := by
  simp [meet]

/-- What `wellFormed` says of facts and changes, one property at a time. -/
structure Shape (p : Process) : Prop where
  uses : ∀ {k : Nat} {s : Step} {x : Fact}, p[k]? = some s → x ∈ s.replaces → x ∈ s.uses
  restores : ∀ {k : Nat} {s : Step} {x : Fact}, p[k]? = some s → x ∈ s.restores → x ∈ s.replaces
  whole : ∀ {k i : Nat} {s t : Step} {x y : Fact}, p[k]? = some s → p[i]? = some t → x ∈ s.restores → x ∈ t.gives →
    y ∈ s.replaces → y ∈ t.gives → y ∈ s.restores
  changes : ∀ {k : Nat} {s : Step} {x : Fact}, p[k]? = some s → x ∈ s.replaces → s.changes = true
  order : ∀ {i j : Nat} {s t : Step} {x : Fact}, p[i]? = some s → p[j]? = some t → x ∈ s.gives → x ∈ t.replaces →
    s.excludes t = false → i < j

/-- And what it says of steps that never both run. -/
structure Wf (p : Process) : Prop extends Shape p where
  either : ∀ {i j : Nat} {s t : Step} {x : Fact}, p[i]? = some s → p[j]? = some t → i ≠ j → x ∈ s.replaces → x ∈ t.replaces →
    either p i j = true
  free : ∀ {k : Nat} {s : Step}, p[k]? = some s → s.fallback ≠ none → s.conditions = []
  behind : ∀ {i j : Nat} {t : Step}, p[j]? = some t → tries p i j = true → t.fallback ≠ none
  single : ∀ {i j k : Nat}, k < p.length → i ≠ j → tries p i k = true → tries p j k = true → neverWith p i j = true

theorem wf_of_wellFormed {p : Process} (hp : wellFormed p = true) : Wf p := by
  unfold wellFormed at hp
  rw [Bool.and_eq_true] at hp
  obtain ⟨h1, h2⟩ := hp
  have one : ∀ {k : Nat} {s : Step}, p[k]? = some s → _ := fun {k s} h => List.all_eq_true.mp h1 s (List.mem_of_getElem? h)
  have two : ∀ {i j : Nat} {s t : Step}, p[i]? = some s → p[j]? = some t →
      ((!meet s.gives t.uses || decide (i < j) || s.excludes t || !meet s.gives t.replaces && neverWith p i j)
        && (i == j || !(meet s.gives t.gives || meet s.replaces t.replaces) || either p i j)
        && (s.instead == none || s.instead != t.fallback || decide (i < j))
        && (i == j || s.instead == none || s.instead != t.instead || neverWith p i j)
        && (!meet t.restores s.gives || returnsAll p j i)) = true := by
    intro i j s t hi hj
    have li := (List.getElem?_eq_some_iff.mp hi).1
    have lj := (List.getElem?_eq_some_iff.mp hj).1
    have h := List.all_eq_true.mp (List.all_eq_true.mp h2 i (List.mem_range.mpr li)) j (List.mem_range.mpr lj)
    obtain ⟨s', t', hs, ht, h⟩ := both?_iff.mp h
    rw [hi] at hs; rw [hj] at ht
    cases hs; cases ht
    exact h
  refine ⟨⟨?_, ?_, ?_, ?_, ?_⟩, ?_, ?_, ?_, ?_⟩
  · intro k s x h hx
    have := one h
    simp only [Bool.and_eq_true, List.all_eq_true, List.contains_iff_mem] at this
    exact this.1.1.1 x hx
  · intro k s x h hx
    have := one h
    simp only [Bool.and_eq_true, List.all_eq_true, List.contains_iff_mem] at this
    exact this.1.1.2 x hx
  · intro k i s t x y hk hi h1 h2 h3 h4
    have := two hi hk
    have hm : meet s.restores t.gives = true := meet_iff.mpr ⟨x, h1, h2⟩
    simp only [hm, Bool.and_eq_true, Bool.not_true, Bool.false_or] at this
    obtain ⟨s', t', hs, ht, h⟩ := both?_iff.mp this.2
    rw [hk] at hs; rw [hi] at ht
    cases hs; cases ht
    simpa [h3] using List.all_eq_true.mp h y h4
  · intro k s x h hx
    have := one h
    simp only [Bool.and_eq_true, Bool.or_eq_true] at this
    rcases this.1.2 with h | h
    · exact h
    · rw [List.isEmpty_iff.mp h] at hx; cases hx
  · intro i j s t x hi hj hg hr hx
    have := two hi hj
    have hu : x ∈ t.uses := by
      have := one hj
      simp only [Bool.and_eq_true, List.all_eq_true, List.contains_iff_mem] at this
      exact this.1.1.1 x hr
    have hm : meet s.gives t.uses = true := meet_iff.mpr ⟨x, hg, hu⟩
    have hm' : meet s.gives t.replaces = true := meet_iff.mpr ⟨x, hg, hr⟩
    simp only [hm, hm', hx, Bool.and_eq_true, Bool.not_true, Bool.false_and, Bool.false_or, Bool.or_false, decide_eq_true_eq] at this
    exact this.1.1.1.1
  · intro i j s t x hi hj hne h1 h2
    have := two hi hj
    have hm : meet s.replaces t.replaces = true := meet_iff.mpr ⟨x, h1, h2⟩
    simp only [hm, Bool.and_eq_true, Bool.or_true, Bool.not_true, Bool.or_false, Bool.or_eq_true, beq_iff_eq] at this
    exact this.1.1.1.2.resolve_left hne
  · intro k s h hf
    have := one h
    simp only [Bool.and_eq_true, Bool.or_eq_true, beq_iff_eq, List.isEmpty_iff] at this
    exact this.2.resolve_left hf
  · intro i j t hj h
    obtain ⟨s, t', _, ht, h⟩ := both?_iff.mp h
    rw [hj] at ht; cases ht
    simp only [Bool.and_eq_true, bne_iff_ne, beq_iff_eq] at h
    exact h.2 ▸ h.1
  · intro i j k _ hne h1 h2
    obtain ⟨s, u, hi, hu, h1⟩ := both?_iff.mp h1
    obtain ⟨t, u', hj, hu', h2⟩ := both?_iff.mp h2
    rw [hu] at hu'; cases hu'
    simp only [Bool.and_eq_true, bne_iff_ne, beq_iff_eq] at h1 h2
    have := two hi hj
    simp only [Bool.and_eq_true] at this
    have := this.1.2
    have e : s.instead = t.instead := h1.2.trans h2.2.symm
    simpa [hne, h1.1, e ▸ h1.1, e] using this

/-! ## Who runs -/

/-- `k` runs and does not fail, or fails and the process with it. -/
def works (p : Process) (w : World) (k : Nat) : Bool := runs p w k && !handsOver p w k

theorem works_iff {p : Process} {w : World} {k : Nat} :
    works p w k = true ↔ runs p w k = true ∧ handsOver p w k = false := by
  simp [works]

theorem holds_of_runs {p : Process} {w : World} {k : Nat} (h : runs p w k = true) : at? p k (·.holdsIn w) = true := by
  unfold runs at h
  cases hn : p.length with
  | zero => rw [hn] at h; simp [runs.go] at h
  | succ n =>
    rw [hn] at h
    unfold runs.go at h
    obtain ⟨s, hs, h⟩ := at?_iff.mp h
    rw [Bool.and_eq_true] at h
    exact at?_iff.mpr ⟨s, hs, h.1⟩

theorem runs_more {p : Process} {w : World} : ∀ n k, runs.go p w n k = true → runs.go p w (n + 1) k = true := by
  intro n
  induction n with
  | zero => intro k h; simp [runs.go] at h
  | succ n ih =>
    intro k h
    unfold runs.go at h ⊢
    obtain ⟨s, hs, h⟩ := at?_iff.mp h
    refine at?_iff.mpr ⟨s, hs, ?_⟩
    rw [Bool.and_eq_true, Bool.or_eq_true] at h ⊢
    refine ⟨h.1, h.2.imp id fun h => ?_⟩
    obtain ⟨i, hi, h⟩ := List.any_eq_true.mp h
    rw [Bool.and_eq_true] at h
    exact List.any_eq_true.mpr ⟨i, hi, by rw [Bool.and_eq_true]; exact ⟨h.1, ih i h.2⟩⟩

/-- Behind a fallback that runs stands a step that ran and failed. -/
theorem trier {p : Process} {w : World} {i k : Nat} (hi : tries p i k = true) (h : runs p w k = true) :
    ∃ j, j < p.length ∧ tries p j k = true ∧ handsOver p w j = true ∧ runs p w j = true := by
  unfold runs at h
  obtain ⟨n, hn⟩ : ∃ n, p.length = n + 1 := by
    cases hn : p.length with
    | zero => rw [hn] at h; simp [runs.go] at h
    | succ n => exact ⟨n, rfl⟩
  rw [hn] at h
  unfold runs.go at h
  obtain ⟨s, hs, h⟩ := at?_iff.mp h
  simp only [Bool.and_eq_true, Bool.or_eq_true, beq_iff_eq] at h
  have h := h.2.resolve_left (by
    obtain ⟨_, t, _, ht, h⟩ := both?_iff.mp hi
    rw [hs] at ht; cases ht
    simp only [Bool.and_eq_true, bne_iff_ne, beq_iff_eq] at h
    exact h.2 ▸ h.1)
  simp only [List.any_eq_true, Bool.and_eq_true] at h
  obtain ⟨j, hj, ⟨h1, h2⟩, h3⟩ := h
  exact ⟨j, List.mem_range.mp hj, h1, h2, by unfold runs; rw [hn]; exact runs_more n j h3⟩

theorem excludes_iff {s t : Step} :
    s.excludes t = true ↔ ∃ c ∈ s.conditions, ∃ d ∈ t.conditions, c.fact = d.fact ∧ c.case ≠ d.case := by
  simp [Step.excludes]

/-- Steps that both run do not exclude each other. -/
theorem not_excludes {w : World} {s t : Step} (hs : s.holdsIn w = true) (ht : t.holdsIn w = true) :
    s.excludes t = false := by
  rw [← Bool.not_eq_true, excludes_iff]
  rintro ⟨c, hc, d, hd, e, ne⟩
  have h1 := List.all_eq_true.mp hs c hc
  have h2 := List.all_eq_true.mp ht d hd
  rw [beq_iff_eq] at h1 h2
  exact ne (by rw [← h1, ← h2, e])

theorem no_exclusion {p : Process} {w : World} {i j : Nat} (hi : runs p w i = true) (hj : runs p w j = true) :
    both? p i j Step.excludes = false := by
  rw [← Bool.not_eq_true]; intro h
  obtain ⟨s, t, hs, ht, h⟩ := both?_iff.mp h
  obtain ⟨_, e1, r1⟩ := at?_iff.mp (holds_of_runs hi)
  obtain ⟨_, e2, r2⟩ := at?_iff.mp (holds_of_runs hj)
  rw [hs] at e1; cases e1
  rw [ht] at e2; cases e2
  rw [not_excludes r1 r2] at h; cases h

theorem triedOnlyAfter_iff {p : Process} {k : Nat} {such : Nat → Bool} :
    triedOnlyAfter p k such = true ↔ (∃ i, tries p i k = true) ∧ ∀ i, tries p i k = true → such i = true := by
  have lt : ∀ {i}, tries p i k = true → i < p.length := fun h => (both?_lt h).1
  unfold triedOnlyAfter
  simp only [Bool.and_eq_true, List.any_eq_true, List.all_eq_true, List.mem_range, Bool.or_eq_true, Bool.not_eq_true']
  constructor
  · rintro ⟨⟨i, _, h⟩, all⟩
    exact ⟨⟨i, h⟩, fun j hj => (all j (lt hj)).resolve_left (by simp [hj])⟩
  · rintro ⟨⟨i, h⟩, all⟩
    refine ⟨⟨i, lt h, h⟩, fun j _ => ?_⟩
    by_cases hj : tries p j k = true
    · exact .inr (all j hj)
    · exact .inl (by simpa using hj)

/-- Of the steps of `p`, `R` run and `H` hand over to their fallback. In a flat process these are the steps themselves; in a plan
they are the steps seen from one item. -/
structure Running (p : Process) (R H : Nat → Prop) : Prop where
  apart : ∀ {i j}, R i → R j → both? p i j Step.excludes = false
  trier : ∀ {i k}, tries p i k = true → R k → ∃ j, tries p j k = true ∧ H j ∧ R j

theorem running (p : Process) (w : World) :
    Running p (fun i => runs p w i = true) (fun i => handsOver p w i = true) :=
  ⟨no_exclusion, fun hi h => let ⟨j, _, r⟩ := trier hi h; ⟨j, r⟩⟩

section
variable {p : Process} {R H : Nat → Prop}

/-- The step that ran and failed is such a one, too. -/
theorem such_trier (rn : Running p R H) {k : Nat} {such : Nat → Bool}
    (h : triedOnlyAfter p k such = true) (hk : R k) : ∃ j, such j = true ∧ H j ∧ R j := by
  obtain ⟨⟨i, hi⟩, all⟩ := triedOnlyAfter_iff.mp h
  obtain ⟨j, hj, ho, hr⟩ := rn.trier hi hk
  exact ⟨j, all j hj, ho, hr⟩

theorem neverWith_go (rn : Running p R H) : ∀ n i j, neverWith.go p n i j = true → R i → R j → False := by
  intro n
  induction n with
  | zero => intro i j h; simp [neverWith.go] at h
  | succ n ih =>
    intro i j h hi hj
    unfold neverWith.go at h
    rw [Bool.or_eq_true, Bool.or_eq_true] at h
    rcases h with (h | h) | h
    · rw [rn.apart hi hj] at h; cases h
    · obtain ⟨t, ht, _, hr⟩ := such_trier rn h hi
      exact ih t j ht hr hj
    · obtain ⟨t, ht, _, hr⟩ := such_trier rn h hj
      exact ih i t ht hi hr

theorem insteadOf_go (rn : Running p R H) {j : Nat} (rj : R j) (oj : ¬H j) :
    ∀ n i, insteadOf.go p j n i = true → R i → False := by
  intro n
  induction n with
  | zero => intro i h; simp [insteadOf.go] at h
  | succ n ih =>
    intro i h hi
    unfold insteadOf.go at h
    rw [Bool.or_eq_true] at h
    rcases h with h | h
    · exact neverWith_go rn _ i j h hi rj
    · obtain ⟨t, ht, ho, hr⟩ := such_trier rn h hi
      rw [Bool.or_eq_true] at ht
      rcases ht with ht | ht
      · exact oj (beq_iff_eq.mp ht ▸ ho)
      · exact ih t ht hr

/-- What the tool takes for never both is never both. -/
theorem never_both (rn : Running p R H) {i j : Nat} (hi : R i) (oi : ¬H i) (hj : R j) (oj : ¬H j) :
    either p i j = false := by
  rw [← Bool.not_eq_true]; intro h
  unfold either at h
  rw [Bool.or_eq_true] at h
  rcases h with h | h
  · exact insteadOf_go rn hj oj _ i h hi
  · exact insteadOf_go rn hi oi _ j h hj

/-- A step does not meet those that never run with a fallback behind it. -/
theorem replaced_apart (wf : Wf p) (rn : Running p R H) {i : Nat} (hi : R i) :
    ∀ n m t, neverWith.go p n m t = true → R t → (i = m ∨ ∃ c, isReplacedBy.go p i c m = true) → False := by
  intro n
  induction n with
  | zero => intro m t h; simp [neverWith.go] at h
  | succ n ih =>
    intro m t h ht hm
    rcases hm with rfl | ⟨c, hc⟩
    · exact neverWith_go rn _ i t h hi ht
    · cases c with
      | zero => simp [isReplacedBy.go] at hc
      | succ c =>
        unfold isReplacedBy.go at hc
        obtain ⟨j, _, hj⟩ := List.any_eq_true.mp hc
        rw [Bool.and_eq_true, Bool.or_eq_true] at hj
        unfold neverWith.go at h
        rw [Bool.or_eq_true, Bool.or_eq_true] at h
        rcases h with (h | h) | h
        · obtain ⟨s, _, hs, _, h⟩ := both?_iff.mp h
          unfold Step.excludes at h
          rw [wf.free hs (wf.behind hs hj.1)] at h
          simp at h
        · exact ih j t ((triedOnlyAfter_iff.mp h).2 j hj.1) ht (hj.2.imp beq_iff_eq.mp fun h => ⟨c, h⟩)
        · obtain ⟨t', h', _, hr⟩ := such_trier rn h ht
          exact ih m t' h' hr (.inr ⟨c + 1, by unfold isReplacedBy.go; exact hc⟩)

/-- When the fallback runs, the step it stands in for has failed. -/
theorem not_replaced (wf : Wf p) (rn : Running p R H) {i f : Nat} (hi : R i) (oi : ¬H i) (hf : R f) :
    isReplacedBy p i f = false := by
  rw [← Bool.not_eq_true]
  have : ∀ n f, isReplacedBy.go p i n f = true → R f → False := by
    intro n
    induction n with
    | zero => intro f h; simp [isReplacedBy.go] at h
    | succ n ih =>
      intro f h hf
      unfold isReplacedBy.go at h
      obtain ⟨j, _, hj⟩ := List.any_eq_true.mp h
      rw [Bool.and_eq_true, Bool.or_eq_true] at hj
      obtain ⟨t, ht, ho, hr⟩ := rn.trier hj.1 hf
      by_cases e : j = t
      · subst e
        rcases hj.2 with h | h
        · exact oi (beq_iff_eq.mp h ▸ ho)
        · exact ih j h hr
      · exact replaced_apart wf rn hi _ j t (wf.single (both?_lt hj.1).2 e hj.1 ht) hr
          (hj.2.imp beq_iff_eq.mp fun h => ⟨n, h⟩)
  exact fun h => this _ f h hf

end

/-- In a flat process, two steps that the tool takes for never both never both succeed. -/
theorem not_either {p : Process} {w : World} {i j : Nat} (hi : works p w i = true) (hj : works p w j = true) :
    either p i j = false :=
  have ⟨ri, oi⟩ := works_iff.mp hi
  have ⟨rj, oj⟩ := works_iff.mp hj
  never_both (running p w) ri (by simp [oi]) rj (by simp [oj])

theorem before_of_feeds {p : Process} {i j : Nat} (h : feeds p i j = true) : before p i j = true := by
  have hi : i < p.length := by
    unfold feeds at h
    rw [Bool.and_eq_true, Bool.or_eq_true] at h
    exact h.2.elim (fun h => (both?_lt h).1) (fun h => (both?_lt h).1)
  unfold before
  obtain ⟨n, hn⟩ : ∃ n, p.length = n + 1 := ⟨p.length - 1, by omega⟩
  rw [hn]
  unfold before.go
  simp [h]

theorem at?_lt' {p : Process} {k : Nat} {s : Step} (h : p[k]? = some s) : k < p.length :=
  (List.getElem?_eq_some_iff.mp h).1

/-! ## What can have happened -/

/-- `f` can start, and what is done was done as it should be. Of the steps that failed and handed over nothing is left. -/
structure CanStart (p : Process) (w : World) (done : List Nat) (f : Nat) : Prop where
  works : PS.works p w f = true
  new : f ∉ done
  waits : ∀ {i}, before p i f = true → PS.works p w i = true → i ∈ done

structure Done (p : Process) (w : World) (done : List Nat) : Prop where
  works : ∀ k ∈ done, PS.works p w k = true
  waits : ∀ k ∈ done, ∀ {i}, before p i k = true → PS.works p w i = true → i ∈ done

theorem mem_succeeded {p : Process} {w : World} {ended : List Nat} {i : Nat} :
    i ∈ succeeded p w ended ↔ i ∈ ended ∧ handsOver p w i = false := by
  simp [succeeded]

theorem canStart {p : Process} {w : World} {ended : List Nat} {k : Nat} (h : mayStart p w ended k = true)
    (hk : handsOver p w k = false) : CanStart p w (succeeded p w ended) k := by
  unfold mayStart at h
  simp only [Bool.and_eq_true, Bool.not_eq_true'] at h
  refine ⟨works_iff.mpr ⟨h.1.1.1, hk⟩, fun hm => ?_, ?_⟩
  · have := (mem_succeeded.mp hm).1
    simp [this] at h
  · intro i hb hw
    have ⟨hr, ho⟩ := works_iff.mp hw
    have := List.all_eq_true.mp h.2 i (List.mem_range.mpr (at?_lt (holds_of_runs hr)))
    exact mem_succeeded.mpr ⟨by simpa [hb, hr] using this, ho⟩

theorem succeeded_over {p : Process} {w : World} {ended : List Nat} {k : Nat} (hk : handsOver p w k = true) :
    succeeded p w (k :: ended) = succeeded p w ended := by
  simp [succeeded, hk]

theorem succeeded_cons {p : Process} {w : World} {ended : List Nat} {k : Nat} (hk : handsOver p w k = false) :
    succeeded p w (k :: ended) = k :: succeeded p w ended := by
  simp [succeeded, hk]

theorem history_done {p : Process} {w : World} {ended : List Nat} (h : History p w ended) :
    Done p w (succeeded p w ended) := by
  induction h with
  | start => exact ⟨by simp [succeeded], by simp [succeeded]⟩
  | @step ended k _ hk ih =>
    by_cases ho : handsOver p w k = true
    · rw [succeeded_over ho]; exact ih
    · have ho : handsOver p w k = false := by simpa using ho
      have cs := canStart hk ho
      rw [succeeded_cons ho]
      constructor
      · intro i hi
        rcases List.mem_cons.mp hi with rfl | hi
        · exact cs.works
        · exact ih.works i hi
      · intro j hj i hb hw
        rcases List.mem_cons.mp hj with rfl | hj
        · exact List.mem_cons_of_mem _ (cs.waits hb hw)
        · exact List.mem_cons_of_mem _ (ih.waits j hj hb hw)

/-! ## Who used a change up -/

theorem usesUp_iff {p : Process} {k i : Nat} :
    usesUp p k i = true ↔ ∃ s t x, p[k]? = some s ∧ p[i]? = some t ∧ x ∈ s.replaces ∧ x ∈ t.gives ∧
      t.excludes s = false := by
  unfold usesUp
  rw [both?_iff]
  constructor
  · rintro ⟨s, t, hs, ht, h⟩
    rw [Bool.and_eq_true, Bool.not_eq_true'] at h
    obtain ⟨x, h1, h2⟩ := meet_iff.mp h.1
    exact ⟨s, t, x, hs, ht, h1, h2, h.2⟩
  · rintro ⟨s, t, x, hs, ht, h1, h2, h3⟩
    exact ⟨s, t, hs, ht, by simp [meet_iff.mpr ⟨x, h1, h2⟩, h3]⟩

/-- `k` gives the change of `i` back when it is undone. -/
def givesBack (p : Process) (k i : Nat) : Bool := usesUp p k i && both? p k i fun s t => meet s.restores t.gives

theorem usesUp_of_givesBack {p : Process} {k i : Nat} (h : givesBack p k i = true) : usesUp p k i = true := by
  unfold givesBack at h
  exact ((Bool.and_eq_true _ _).mp h).1

theorem lt_of_usesUp {p : Process} (wf : Shape p) {k i : Nat} (h : usesUp p k i = true) : i < k := by
  obtain ⟨s, t, x, hs, ht, h1, h2, h3⟩ := usesUp_iff.mp h
  exact wf.order ht hs h2 h1 h3

theorem changes_of_usesUp {p : Process} (wf : Shape p) {k i : Nat} (h : usesUp p k i = true) :
    at? p k (·.changes) = true := by
  obtain ⟨s, t, x, hs, ht, h1, _⟩ := usesUp_iff.mp h
  exact at?_iff.mpr ⟨s, hs, wf.changes hs h1⟩

/-- To give something back is to give all of it back. -/
theorem returnsAll_iff {p : Process} (wf : Shape p) {k i : Nat} (hu : usesUp p k i = true) :
    returnsAll p k i = true ↔ givesBack p k i = true := by
  obtain ⟨s, t, x, hs, ht, h1, h2, _⟩ := usesUp_iff.mp hu
  unfold givesBack
  rw [hu, Bool.true_and]
  constructor
  · intro h
    obtain ⟨s', t', hs', ht', h⟩ := both?_iff.mp h
    rw [hs] at hs'; rw [ht] at ht'
    cases hs'; cases ht'
    exact both?_iff.mpr ⟨s, t, hs, ht, meet_iff.mpr ⟨x, by simpa [h1] using List.all_eq_true.mp h x h2, h2⟩⟩
  · intro h
    obtain ⟨s', t', hs', ht', h⟩ := both?_iff.mp h
    rw [hs] at hs'; rw [ht] at ht'
    cases hs'; cases ht'
    obtain ⟨y, h3, h4⟩ := meet_iff.mp h
    refine both?_iff.mpr ⟨s, t, hs, ht, List.all_eq_true.mpr fun z hz => ?_⟩
    by_cases hr : z ∈ s.replaces
    · simp [wf.whole hs ht h3 h4 hr hz]
    · simp [hr]

/-- What is used up was given before. -/
theorem before_of_usesUp {p : Process} (wf : Shape p) {w : World} {k i : Nat} (hk : works p w k = true)
    (hi : works p w i = true) (h : usesUp p k i = true) : before p i k = true := by
  have hlt := lt_of_usesUp wf h
  obtain ⟨s, t, x, hs, ht, h1, h2, _⟩ := usesUp_iff.mp h
  obtain ⟨_, e1, r1⟩ := at?_iff.mp (holds_of_runs (works_iff.mp hk).1)
  obtain ⟨_, e2, r2⟩ := at?_iff.mp (holds_of_runs (works_iff.mp hi).1)
  rw [hs] at e1; cases e1
  rw [ht] at e2; cases e2
  apply before_of_feeds
  unfold feeds
  rw [Bool.and_eq_true, Bool.or_eq_true]
  refine ⟨by simp; omega, .inl <| both?_iff.mpr ⟨t, s, ht, hs, ?_⟩⟩
  rw [not_excludes r2 r1, meet_iff.mpr ⟨x, h2, wf.uses hs h1⟩]
  rfl

/-- In place is what was changed and not used up by anything done. -/
theorem mem_inPlace {p : Process} (wf : Shape p) {w : World} {ended : List Nat} (h : History p w ended) (i : Nat) :
    i ∈ inPlace p (succeeded p w ended) ↔ i ∈ succeeded p w ended ∧ at? p i (·.changes) = true ∧
      ∀ k ∈ succeeded p w ended, usesUp p k i = false := by
  induction h with
  | start => simp [inPlace, succeeded]
  | @step ended k hd hk ih =>
    by_cases ho : handsOver p w k = true
    · rw [succeeded_over ho]; exact ih
    have ho : handsOver p w k = false := by simpa using ho
    have cs := canStart hk ho
    have hd := history_done hd
    rw [succeeded_cons ho]
    generalize succeeded p w ended = done at ih cs hd
    have split : i ∈ inPlace p (k :: done) ↔
        (i = k ∧ at? p k (·.changes) = true) ∨ (i ∈ inPlace p done ∧ usesUp p k i = false) := by
      rw [show inPlace p (k :: done) = if at? p k (·.changes) then k :: (inPlace p done).filter fun i => !usesUp p k i
        else (inPlace p done).filter fun i => !usesUp p k i from rfl]
      by_cases hc : at? p k (·.changes) = true <;> simp [hc]
    rw [split, ih]
    constructor
    · rintro (⟨rfl, hc⟩ | ⟨⟨hm, hc, hn⟩, hu⟩)
      · refine ⟨by simp, hc, ?_⟩
        intro j hj
        rw [← Bool.not_eq_true]
        intro hu
        rcases List.mem_cons.mp hj with rfl | hj
        · exact absurd (lt_of_usesUp wf hu) (Nat.lt_irrefl _)
        · exact cs.new (hd.waits j hj (before_of_usesUp wf (hd.works j hj) cs.works hu) cs.works)
      · refine ⟨List.mem_cons_of_mem _ hm, hc, ?_⟩
        intro j hj
        rcases List.mem_cons.mp hj with rfl | hj
        · exact hu
        · exact hn j hj
    · rintro ⟨hm, hc, hn⟩
      by_cases hik : i = k
      · subst hik; exact .inl ⟨rfl, hc⟩
      · exact .inr ⟨⟨(List.mem_cons.mp hm).resolve_left hik, hc, fun j hj => hn j (List.mem_cons_of_mem _ hj)⟩,
          hn k (by simp)⟩

/-! ## Undoing, step by step -/

/-- `T` says which steps are looked at when undoing: those whose change is in place, and those that got back all that others had
used up of it. -/
def Follows (p : Process) (done : List Nat) (fails : Nat → Bool) (T : Nat → Bool) : Prop :=
  ∀ i, T i = true ↔ i ∈ done ∧ at? p i (·.changes) = true ∧
    ∀ k ∈ done, usesUp p k i = true → givesBack p k i = true ∧ T k = true ∧ fails k = false

theorem undo_follows {p : Process} (wf : Shape p) {done : List Nat} {fails T : Nat → Bool}
    (hT : Follows p done fails T) :
    ∀ n left back, (∀ i, i < n → (i ∈ left ↔ i ∈ done ∧ at? p i (·.changes) = true ∧
        ∀ k ∈ done, usesUp p k i = true → n ≤ k ∧ givesBack p k i = true ∧ T k = true ∧ fails k = false)) →
      (∀ j, j ∈ back ↔ n ≤ j ∧ T j = true ∧ fails j = false) →
      (undo p done fails n left back).order = (List.range n).reverse.filter (fun i => T i && !fails i) ∧
      (undo p done fails n left back).failed = (List.range n).reverse.filter (fun i => T i && fails i) := by
  intro n
  induction n with
  | zero => intro left back _ _; simp [undo]
  | succ k ih =>
    intro left back hl hb
    have hk : k ∈ left ↔ T k = true := by
      rw [hl k (Nat.lt_succ_self k), hT k]
      constructor
      · rintro ⟨a, b, c⟩
        exact ⟨a, b, fun j hj hu => (c j hj hu).2⟩
      · rintro ⟨a, b, c⟩
        exact ⟨a, b, fun j hj hu => ⟨lt_of_usesUp wf hu, c j hj hu⟩⟩
    have range : (List.range (k + 1)).reverse = k :: (List.range k).reverse := by
      rw [List.range_succ, List.reverse_append]; rfl
    have keep : ∀ i, i < k → (i ∈ left.filter (· != k) ↔ i ∈ left) := by
      intro i hi
      simp only [List.mem_filter, bne_iff_ne]
      exact ⟨And.left, fun h => ⟨h, by omega⟩⟩
    -- what was left before, when nothing comes back from `k`
    have same : ¬(T k = true ∧ fails k = false) → ∀ i, i < k → (i ∈ left ↔ i ∈ done ∧ at? p i (·.changes) = true ∧
        ∀ j ∈ done, usesUp p j i = true → k ≤ j ∧ givesBack p j i = true ∧ T j = true ∧ fails j = false) := by
      intro hno i hi
      rw [hl i (by omega)]
      refine and_congr_right fun _ => and_congr_right fun _ => ?_
      constructor
      · intro c j hj hu
        have ⟨h, r⟩ := c j hj hu
        exact ⟨by omega, r⟩
      · intro c j hj hu
        have ⟨h, r⟩ := c j hj hu
        have : j ≠ k := by rintro rfl; exact hno r.2
        exact ⟨by omega, r⟩
    have sameBack : ¬(T k = true ∧ fails k = false) → ∀ j, j ∈ back ↔ k ≤ j ∧ T j = true ∧ fails j = false := by
      intro hno j
      rw [hb j]
      constructor
      · rintro ⟨h, r⟩; exact ⟨by omega, r⟩
      · rintro ⟨h, r⟩
        have : j ≠ k := by rintro rfl; exact hno r
        exact ⟨by omega, r⟩
    unfold undo
    rw [range]
    by_cases ht : T k = true
    · have hc : k ∈ left := hk.mpr ht
      by_cases hf : fails k = true
      · have := ih (left.filter (· != k)) back (fun i hi => (keep i hi).trans (same (by simp [hf]) i hi)) (sameBack (by simp [hf]))
        simp [hc, ht, hf, this]
      · have hf : fails k = false := by simpa using hf
        have kd : k ∈ done := ((hT k).mp ht).1
        have := ih (left.filter (· != k) ++ broughtBack p done back k) (k :: back) (by
          intro i hi
          have from_k : i ∈ broughtBack p done back k ↔ i ∈ done ∧ at? p i (·.changes) = true ∧ usesUp p k i = true ∧
              ∀ j ∈ done, usesUp p j i = true → returnsAll p j i = true ∧ (j = k ∨ j ∈ back) := by
            unfold broughtBack
            simp only [List.mem_filter, Bool.and_eq_true, List.all_eq_true, Bool.or_eq_true, Bool.not_eq_true', beq_iff_eq,
              List.contains_iff_mem, and_assoc]
            refine and_congr_right fun _ => and_congr_right fun _ => and_congr_right fun _ => forall_congr' fun j => forall_congr' fun _ => ?_
            cases usesUp p j i <;> simp
          rw [List.mem_append, keep i hi, hl i (by omega), from_k]
          constructor
          · rintro (⟨a, b, c⟩ | ⟨a, b, _, c⟩)
            · refine ⟨a, b, fun j hj hu => ?_⟩
              have ⟨h, r⟩ := c j hj hu
              exact ⟨by omega, r⟩
            · refine ⟨a, b, fun j hj hu => ?_⟩
              have ⟨h, r⟩ := c j hj hu
              refine ⟨?_, (returnsAll_iff wf hu).mp h, ?_⟩
              · rcases r with rfl | r
                · exact Nat.le_refl _
                · have := ((hb j).mp r).1; omega
              · rcases r with rfl | r
                · exact ⟨ht, hf⟩
                · exact ((hb j).mp r).2
          · rintro ⟨a, b, c⟩
            by_cases hu : usesUp p k i = true
            · refine .inr ⟨a, b, hu, fun j hj hj' => ?_⟩
              have ⟨h, g, r⟩ := c j hj hj'
              refine ⟨(returnsAll_iff wf hj').mpr g, ?_⟩
              by_cases e : j = k
              · exact .inl e
              · exact .inr ((hb j).mpr ⟨by omega, r⟩)
            · refine .inl ⟨a, b, fun j hj hj' => ?_⟩
              have ⟨h, r⟩ := c j hj hj'
              have : j ≠ k := by rintro rfl; exact hu hj'
              exact ⟨by omega, r⟩) (by
          intro j
          rw [List.mem_cons, hb j]
          constructor
          · rintro (rfl | ⟨h, r⟩)
            · exact ⟨Nat.le_refl _, ht, hf⟩
            · exact ⟨by omega, r⟩
          · rintro ⟨h, r⟩
            by_cases e : j = k
            · exact .inl e
            · exact .inr ⟨by omega, r⟩)
        simp [hc, ht, hf, this]
    · have hc : k ∉ left := fun h => ht (hk.mp h)
      have hf : T k = false := by simpa using ht
      have := ih left back (same fun h => ht h.1) (sameBack fun h => ht h.1)
      simp [hc, hf, this]

/-! ## The ways that the tool names -/

theorem isDone_of_isDoneBy {p : Process} {w : World} {done : List Nat} {f i : Nat} (cs : CanStart p w done f)
    (h : isDoneBy p i f = true) : i ∈ done := by
  unfold isDoneBy at h
  rw [Bool.and_eq_true] at h
  obtain ⟨s, t, hs, ht, hw⟩ := both?_iff.mp h.2
  obtain ⟨_, e, r⟩ := at?_iff.mp (holds_of_runs (works_iff.mp cs.works).1)
  rw [ht] at e; cases e
  unfold Step.runsWith at hw
  simp only [Bool.and_eq_true, List.all_eq_true, List.contains_iff_mem, beq_iff_eq] at hw
  refine cs.waits h.1 (works_iff.mpr ⟨?_, ?_⟩)
  · unfold runs
    obtain ⟨n, hn⟩ : ∃ n, p.length = n + 1 := ⟨p.length - 1, by have := at?_lt' hs; omega⟩
    rw [hn]
    unfold runs.go
    refine at?_iff.mpr ⟨s, hs, ?_⟩
    simp only [hw.1.1, beq_self_eq_true, Bool.true_or, Bool.and_true]
    unfold Step.holdsIn at r ⊢
    exact List.all_eq_true.mpr fun c hc => List.all_eq_true.mp r c (hw.2 c hc)
  · unfold handsOver at?
    simp [hs, hw.1.2]

theorem possible_of_done {p : Process} (wf : Wf p) {w : World} {done : List Nat} {f i : Nat} (hd : Done p w done)
    (cs : CanStart p w done f) (hi : i ∈ done) (hc : at? p i (·.changes) = true) : i ∈ possible p f := by
  unfold possible
  have hw := hd.works i hi
  have hr := (works_iff.mp hw).1
  have hf := (works_iff.mp cs.works).1
  have h1 : i ≠ f := by rintro rfl; exact cs.new hi
  have h2 : before p f i = false := by
    rw [← Bool.not_eq_true]; intro h; exact cs.new (hd.waits i hi h cs.works)
  have h3 := no_exclusion hr hf
  have h4 := not_replaced wf (running p w) hr (by simp [(works_iff.mp hw).2]) hf
  simp [at?_lt (holds_of_runs hr), h1, h2, h3, h4, hc]

/-! From here on `D` says which steps are done. In a flat process that is one list; in a plan, what is done seen from one item. -/

def gone (p : Process) (among : List Nat) (D : Nat → Bool) (n i : Nat) : Prop :=
  ∃ way ∈ removals.go p among n i, ∀ k ∈ way, D k = true

def back (p : Process) (among : List Nat) (D fails : Nat → Bool) (n i : Nat) : Prop :=
  ∃ way ∈ returns.go p among n i, (∀ k ∈ way, D k = true) ∧ way.getLast?.any fails = true

/-- What a view must be like: the tool looks at everything that is done, and nothing done is for good. -/
structure View (p : Process) (among : List Nat) (D : Nat → Bool) : Prop where
  among : ∀ {k}, D k = true → at? p k (·.changes) = true → k ∈ among
  noStop : ∀ {k}, D k = true → at? p k (·.isForGood) = false

section
variable {p : Process} {among : List Nat} {D fails : Nat → Bool}

/-- A step that is done and uses something up is one that the tool looks at. -/
theorem user_is_among (wf : Shape p) (v : View p among D) {k i : Nat} (hk : D k = true) (hu : usesUp p k i = true) :
    k ∈ among.filter fun k => usesUp p k i && !at? p k (·.isForGood) := by
  rw [List.mem_filter]
  exact ⟨v.among hk (changes_of_usesUp wf hu), by simp [hu, v.noStop hk]⟩

theorem gone_succ (wf : Shape p) (v : View p among D) (n i : Nat) :
    gone p among D (n + 1) i ↔
      ∃ k, D k = true ∧ usesUp p k i = true ∧ (givesBack p k i = false ∨ gone p among D n k) := by
  unfold gone
  constructor
  · rintro ⟨way, hw, hall⟩
    unfold removals.go at hw
    obtain ⟨k, hk, hw⟩ := List.mem_flatMap.mp hw
    have hu : usesUp p k i = true := by
      have := (List.mem_filter.mp hk).2
      simp only [Bool.and_eq_true] at this
      exact this.1
    by_cases hb : givesBack p k i = true
    · have hb' := hb
      unfold givesBack at hb'
      rw [hu, Bool.true_and] at hb'
      rw [ite_eq_left hb'] at hw
      obtain ⟨rest, hr, rfl⟩ := List.mem_map.mp hw
      exact ⟨k, hall k (by simp), hu, .inr ⟨rest, hr, fun j hj => hall j (by simp [hj])⟩⟩
    · have hb' := hb
      unfold givesBack at hb'
      rw [hu, Bool.true_and] at hb'
      rw [ite_eq_right hb'] at hw
      simp only [List.mem_singleton] at hw
      subst hw
      exact ⟨k, hall k (by simp), hu, .inl (by simpa using hb)⟩
  · rintro ⟨k, hk, hu, h⟩
    have ha := user_is_among wf v hk hu
    by_cases hb : givesBack p k i = true
    · obtain ⟨rest, hr, hall⟩ := h.resolve_left (by simp [hb])
      refine ⟨k :: rest, ?_, ?_⟩
      · unfold removals.go
        refine List.mem_flatMap.mpr ⟨k, ha, ?_⟩
        unfold givesBack at hb
        rw [hu, Bool.true_and] at hb
        rw [ite_eq_left hb]
        exact List.mem_map.mpr ⟨rest, hr, rfl⟩
      · intro j hj
        rcases List.mem_cons.mp hj with rfl | hj
        · exact hk
        · exact hall j hj
    · refine ⟨[k], ?_, by simpa using hk⟩
      unfold removals.go
      refine List.mem_flatMap.mpr ⟨k, ha, ?_⟩
      unfold givesBack at hb
      rw [hu, Bool.true_and] at hb
      rw [ite_eq_right hb]
      simp

theorem back_succ (wf : Shape p) (v : View p among D) (n i : Nat) :
    back p among D fails (n + 1) i ↔
      ∃ k, D k = true ∧ givesBack p k i = true ∧ (fails k = true ∨ back p among D fails n k) := by
  unfold back
  constructor
  · rintro ⟨way, hw, hall, hl⟩
    unfold returns.go at hw
    obtain ⟨k, hk, hw⟩ := List.mem_flatMap.mp hw
    have hb : givesBack p k i = true := by
      have := (List.mem_filter.mp hk).2
      simp only [Bool.and_eq_true] at this
      unfold givesBack
      rw [this.1.1, this.2]; rfl
    rcases List.mem_cons.mp hw with rfl | hw
    · exact ⟨k, hall k (by simp), hb, .inl (by simpa using hl)⟩
    · obtain ⟨rest, hr, rfl⟩ := List.mem_map.mp hw
      refine ⟨k, hall k (by simp), hb, ?_⟩
      cases rest with
      | nil => exact .inl (by simpa using hl)
      | cons a rest =>
        exact .inr ⟨a :: rest, hr, fun j hj => hall j (List.mem_cons_of_mem _ hj), by simpa [List.getLast?_cons_cons] using hl⟩
  · rintro ⟨k, hk, hb, h⟩
    have hu := usesUp_of_givesBack hb
    have ha := user_is_among wf v hk hu
    have ha' : k ∈ among.filter fun k => usesUp p k i && !at? p k (·.isForGood) &&
        both? p k i fun s t => meet s.restores t.gives := by
      rw [List.mem_filter] at ha ⊢
      unfold givesBack at hb
      rw [Bool.and_eq_true] at hb
      exact ⟨ha.1, by rw [Bool.and_eq_true]; exact ⟨ha.2, hb.2⟩⟩
    rcases h with h | ⟨rest, hr, hall, hl⟩
    · refine ⟨[k], ?_, by simpa using hk, by simpa using h⟩
      unfold returns.go
      exact List.mem_flatMap.mpr ⟨k, ha', by simp⟩
    · refine ⟨k :: rest, ?_, ?_, ?_⟩
      · unfold returns.go
        exact List.mem_flatMap.mpr ⟨k, ha', List.mem_cons_of_mem _ (List.mem_map.mpr ⟨rest, hr, rfl⟩)⟩
      · intro j hj
        rcases List.mem_cons.mp hj with rfl | hj
        · exact hk
        · exact hall j hj
      · cases rest with
        | nil => simp at hl
        | cons a rest => simpa [List.getLast?_cons_cons] using hl

/-- Ways longer than the process say nothing new: every step on a way stands later than the one before it. -/
theorem fuel (wf : Shape p) (v : View p among D) :
    ∀ n i, p.length ≤ n + i →
      ((gone p among D (n + 1) i ↔ gone p among D n i) ∧
        (back p among D fails (n + 1) i ↔ back p among D fails n i)) := by
  intro n
  induction n with
  | zero =>
    intro i hi
    have none : ∀ k, D k = true → usesUp p k i = false := by
      intro k _
      rw [← Bool.not_eq_true]; intro hu
      obtain ⟨_, _, _, _, ht, _⟩ := usesUp_iff.mp hu
      have := at?_lt' ht
      omega
    rw [gone_succ wf v, back_succ wf v]
    constructor
    · constructor
      · rintro ⟨k, hk, hu, _⟩; rw [none k hk] at hu; cases hu
      · rintro ⟨_, h, _⟩; simp [removals.go] at h
    · constructor
      · rintro ⟨k, hk, hb, _⟩; have := usesUp_of_givesBack hb; rw [none k hk] at this; cases this
      · rintro ⟨_, h, _⟩; simp [returns.go] at h
  | succ n ih =>
    intro i hi
    rw [gone_succ wf v (n + 1), gone_succ wf v n, back_succ wf v (n + 1), back_succ wf v n]
    constructor
    · constructor
      · rintro ⟨k, hk, hu, h⟩
        have := lt_of_usesUp wf hu
        exact ⟨k, hk, hu, h.imp id (ih k (by omega)).1.mp⟩
      · rintro ⟨k, hk, hu, h⟩
        have := lt_of_usesUp wf hu
        exact ⟨k, hk, hu, h.imp id (ih k (by omega)).1.mpr⟩
    · constructor
      · rintro ⟨k, hk, hu, h⟩
        have := lt_of_usesUp wf (usesUp_of_givesBack hu)
        exact ⟨k, hk, hu, h.imp id (ih k (by omega)).2.mp⟩
      · rintro ⟨k, hk, hu, h⟩
        have := lt_of_usesUp wf (usesUp_of_givesBack hu)
        exact ⟨k, hk, hu, h.imp id (ih k (by omega)).2.mpr⟩

end

/-- What the reader expects to be undone or tried. -/
def expected (p : Process) (among : List Nat) (D fails : Nat → Bool) (i : Nat) : Bool :=
  D i && at? p i (·.changes) && !(removals p among i).any (·.all D)
    && !(returns p among i).any fun way => way.all D && way.getLast?.any fails

theorem expected_iff {p : Process} {among : List Nat} {D fails : Nat → Bool} {i : Nat} :
    expected p among D fails i = true ↔ D i = true ∧ at? p i (·.changes) = true ∧
      ¬gone p among D p.length i ∧ ¬back p among D fails p.length i := by
  unfold expected gone back removals returns
  simp only [Bool.and_eq_true, Bool.not_eq_true', ← Bool.not_eq_true, List.any_eq_true, List.all_eq_true,
    and_assoc]

/-- What is expected of a step follows from those that used something of it up: all must give it back. -/
theorem expected_follows {p : Process} (wf : Shape p) {among : List Nat} {D fails : Nat → Bool} (v : View p among D) (i : Nat) :
    expected p among D fails i = true ↔ D i = true ∧ at? p i (·.changes) = true ∧
      ∀ k, D k = true → usesUp p k i = true → givesBack p k i = true ∧ expected p among D fails k = true ∧ fails k = false := by
  rw [expected_iff, ← (fuel (fails := fails) wf v p.length i (by omega)).1, ← (fuel (fails := fails) wf v p.length i (by omega)).2,
    gone_succ wf v, back_succ wf v]
  refine and_congr_right fun hi => and_congr_right fun hc => ?_
  constructor
  · rintro ⟨hg, hb⟩ k hk hu
    have hgb : givesBack p k i = true := by
      by_cases h : givesBack p k i = true
      · exact h
      · exact absurd ⟨k, hk, hu, .inl (by simpa using h)⟩ hg
    refine ⟨hgb, expected_iff.mpr ⟨hk, changes_of_usesUp wf hu, ?_, ?_⟩, ?_⟩
    · exact fun h => hg ⟨k, hk, hu, .inr h⟩
    · exact fun h => hb ⟨k, hk, hgb, .inr h⟩
    · rw [← Bool.not_eq_true]; exact fun h => hb ⟨k, hk, hgb, .inl h⟩
  · intro h
    constructor
    · rintro ⟨k, hk, hu, hx⟩
      have ⟨hgb, he, _⟩ := h k hk hu
      rcases hx with hx | hx
      · rw [hgb] at hx; cases hx
      · exact (expected_iff.mp he).2.2.1 hx
    · rintro ⟨k, hk, hb, hx⟩
      have ⟨_, he, hf⟩ := h k hk (usesUp_of_givesBack hb)
      rcases hx with hx | hx
      · rw [hf] at hx; cases hx
      · exact (expected_iff.mp he).2.2.2 hx

theorem expected_lt {p : Process} {among : List Nat} {D fails : Nat → Bool} {i : Nat} (h : expected p among D fails i = true) :
    i < p.length := at?_lt (expected_iff.mp h).2.1

/-- Undoing starts with what is in place, and nothing undone. -/
theorem place_start {p : Process} {done : List Nat} {fails T : Nat → Bool} {i : Nat}
    (place : i ∈ inPlace p done ↔ i ∈ done ∧ at? p i (·.changes) = true ∧ ∀ k ∈ done, usesUp p k i = false) :
    i ∈ inPlace p done ↔ i ∈ done ∧ at? p i (·.changes) = true ∧
      ∀ k ∈ done, usesUp p k i = true → p.length ≤ k ∧ givesBack p k i = true ∧ T k = true ∧ fails k = false := by
  rw [place]
  refine and_congr_right fun _ => and_congr_right fun _ => ?_
  constructor
  · intro h k hk hu; rw [h k hk] at hu; cases hu
  · intro h k hk
    rw [← Bool.not_eq_true]; intro hu
    obtain ⟨_, _, _, hs, _⟩ := usesUp_iff.mp hu
    have := at?_lt' hs
    have := (h k hk hu).1
    omega

theorem nothing_back {n : Nat} {fails T : Nat → Bool} (lt : ∀ {j}, T j = true → j < n) :
    ∀ j, j ∈ ([] : List Nat) ↔ n ≤ j ∧ T j = true ∧ fails j = false := by
  intro j
  constructor
  · intro h; cases h
  · rintro ⟨h, ht, _⟩; have := lt ht; omega

/-! ## The two lists are one -/

theorem read_parts {g : Nat → Option Reversal} {h : Reversal → Bool} {T : Nat → Bool} :
    ∀ l : List Nat, (∀ i ∈ l, match g i with
        | none => T i = false
        | some r => r.step = i ∧ h r = T i) →
      ((l.filterMap g).filter h).map (·.step) = l.filter T := by
  intro l
  induction l with
  | nil => intro _; rfl
  | cons i l ih =>
    intro hl
    have hi := hl i (by simp)
    have := ih fun j hj => hl j (List.mem_cons_of_mem _ hj)
    cases hg : g i with
    | none =>
      rw [hg] at hi
      simp only at hi
      simp [hg, hi, this]
    | some r =>
      rw [hg] at hi
      simp only at hi
      by_cases ht : T i = true
      · simp [hg, ht, hi.1, hi.2, this]
      · simp [hg, ht, hi.2, this]

theorem derivation_is_right : DerivationIsRight := by
  intro p hp w ended f fails hh hf hi
  have wf := wf_of_wellFormed hp
  have cs := canStart hf (by
    obtain ⟨s, hs, h⟩ := at?_iff.mp hi
    unfold handsOver at?
    simp [hs, beq_iff_eq.mp h])
  have hd := history_done hh
  have place := mem_inPlace wf.toShape hh
  generalize succeeded p w ended = done at cs hd place
  have changes_of_good : ∀ {i}, at? p i (·.isForGood) = true → at? p i (·.changes) = true := by
    intro i h
    obtain ⟨s, hs, h⟩ := at?_iff.mp h
    refine at?_iff.mpr ⟨s, hs, ?_⟩
    unfold Step.isForGood at h
    unfold Step.changes
    rw [beq_iff_eq.mp h]; rfl
  have stop : ∀ i ∈ done, at? p i (·.isForGood) = true → i ∈ (possible p f).filter fun i => at? p i (·.isForGood) :=
    fun i hi h => List.mem_filter.mpr ⟨possible_of_done wf hd cs hi (changes_of_good h), h⟩
  by_cases hg : ∃ i ∈ done, at? p i (·.isForGood) = true
  · obtain ⟨i, hi, h⟩ := hg
    have e : ending p done fails = .recorded (inPlace p done) := by
      unfold ending
      rw [ite_eq_left (List.any_eq_true.mpr ⟨i, hi, h⟩)]
    rw [e]
    unfold derive
    simp only
    split
    · rfl
    · unfold Told.read
      simp only
      rw [ite_eq_left (List.any_eq_true.mpr ⟨i, stop i hi h, by simpa using hi⟩)]
      rfl
  · have hn : ∀ k ∈ done, at? p k (·.isForGood) = false := by
      intro k hk
      rw [← Bool.not_eq_true]; exact fun h => hg ⟨k, hk, h⟩
    have notStop : ∀ i ∈ done, i ∉ (possible p f).filter fun i => at? p i (·.isForGood) := by
      intro i hi h
      have := (List.mem_filter.mp h).2
      rw [hn i hi] at this; cases this
    have e : ending p done fails = .undone (undo p done fails p.length (inPlace p done) []) := by
      unfold ending
      rw [ite_eq_right]
      simpa using hn
    have view : View p (possible p f) done.contains :=
      ⟨fun h => possible_of_done wf hd cs (by simpa using h), fun h => hn _ (by simpa using h)⟩
    have follows := undo_follows wf.toShape (T := expected p (possible p f) done.contains fails) (fun i => by
      simpa only [List.contains_iff_mem] using expected_follows (fails := fails) wf.toShape view i) p.length (inPlace p done) [] (fun i _ => place_start (place i)) (nothing_back expected_lt)
    rw [e]
    unfold derive
    simp only
    rw [ite_eq_right (by
      simp only [List.any_eq_true, not_exists, not_and]
      exact fun i hi h => notStop i (isDone_of_isDoneBy cs h) hi)]
    unfold Told.read
    simp only
    rw [ite_eq_right (by
      simp only [List.any_eq_true, List.contains_iff_mem, not_exists, not_and]
      exact fun i hi h => notStop i h hi)]
    show _ = some ((undo p done fails p.length (inPlace p done) []).order, (undo p done fails p.length (inPlace p done) []).failed)
    rw [follows.1, follows.2]
    rw [read_parts (T := expected p (possible p f) done.contains fails)]
    · have all : (possible p f).reverse.filter (expected p (possible p f) done.contains fails) =
          (List.range p.length).reverse.filter (expected p (possible p f) done.contains fails) := by
        have : (possible p f).reverse = (List.range p.length).reverse.filter fun i =>
            i != f && at? p i (·.changes) && !before p f i && !both? p i f Step.excludes && !isReplacedBy p i f := by
          unfold possible; rw [List.filter_reverse]
        rw [this, List.filter_filter]
        apply List.filter_congr
        intro i _
        by_cases h : expected p (possible p f) done.contains fails i = true
        · have hi := expected_iff.mp h
          have := (List.mem_filter.mp (possible_of_done wf hd cs (by simpa using hi.1) hi.2.1)).2
          simp only [h, this, Bool.and_true]
        · simp only [Bool.not_eq_true] at h
          simp [h]
      rw [all, List.filter_filter, List.filter_filter]
      simp only [Bool.and_comm]
    · intro i hi
      have hi := List.mem_reverse.mp hi
      have hc : at? p i (·.changes) = true := by
        have := (List.mem_filter.mp hi).2
        simp only [Bool.and_eq_true] at this
        exact this.1.1.1.2
      -- leaving out what is certainly done changes nothing
      have ways : ((removals p (possible p f) i).map (·.filter fun k => !isDoneBy p k f)).any (·.all done.contains) =
          (removals p (possible p f) i).any (·.all done.contains) := by
        rw [List.any_map]
        congr 1
        funext way
        rw [Bool.eq_iff_iff]
        simp only [Function.comp, List.all_eq_true, List.mem_filter, List.contains_iff_mem]
        constructor
        · intro h k hk
          by_cases hb : isDoneBy p k f = true
          · exact isDone_of_isDoneBy cs hb
          · exact h k ⟨hk, by simpa using hb⟩
        · exact fun h k hk => h k hk.1
      by_cases hs : i ∈ (possible p f).filter fun i => at? p i (·.isForGood)
      · have : i ∉ done := fun h => notStop i h hs
        simp [hs, expected, this]
      · by_cases he : ((removals p (possible p f) i).map (·.filter fun k => !isDoneBy p k f)).contains [] = true
        · have : (removals p (possible p f) i).any (·.all done.contains) = true := by
            rw [← ways, List.any_eq_true]
            exact ⟨[], by simpa using he, rfl⟩
          simp only [he, Bool.or_true, ite_true]
          unfold expected
          rw [this]
          simp
        · have hs' : ((possible p f).filter fun i => at? p i (·.isForGood)).contains i = false := by
            rw [← Bool.not_eq_true]; intro h; exact hs (by simpa using h)
          simp only [hs', he, Bool.or_self, Bool.false_eq_true, ite_false, true_and]
          rw [ways]
          unfold expected
          have : (isDoneBy p i f || done.contains i) = done.contains i := by
            by_cases hb : isDoneBy p i f = true
            · have := isDone_of_isDoneBy cs hb
              simp [this]
            · simp [hb]
          rw [this, hc, Bool.and_true]

end PS
