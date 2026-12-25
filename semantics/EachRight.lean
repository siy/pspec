import Right
import Each

/-!
# A reader is told what is done, also with `For each`

`plan_is_right`: for every well-formed plan and lists of any length, what a reader takes from the text, which names each step
once, is what undoing does when the steps are written out for every item.

A step uses up only what belongs to its own item, so a change can be followed from one item alone, as `Right.lean` does it for a
flat process. That holds for each item, and the text says the same for all of them.
-/

namespace PS

/-! ## The rules of a plan, one at a time -/

theorem steps_get {t : Plan} {i : Nat} {s : Step} : t.steps[i]? = some s ↔ ∃ q, t[i]? = some q ∧ q.step = s := by
  simp [Plan.steps]

theorem loop_of {t : Plan} {i : Nat} {q : Planned} (h : t[i]? = some q) : t.loop i = q.loop := by
  simp [Plan.loop, h]

/-- Everything a step says about facts of an item is about its own. -/
structure Keeps (q : Planned) : Prop where
  gives : q.loop ≠ none → ∀ x ∈ q.step.gives, x.list = q.loop.map (·.list)
  ends : ∀ x ∈ q.step.ends, x.list = q.loop.map (·.list)
  fallback : ∀ x, q.step.fallback = some x → x.list = q.loop.map (·.list) ∧ x.item = 0
  instead : ∀ x, q.step.instead = some x → x.list = q.loop.map (·.list) ∧ x.item = 0
  replaces : q.loop ≠ none → ∀ x ∈ q.step.replaces, x.list = q.loop.map (·.list)
  condition : ∀ c ∈ q.step.conditions, (c.fact.list = none ∨ c.fact.list = q.loop.map (·.list)) ∧ c.fact.item = 0
  plain : ∀ x, x ∈ q.step.uses ∨ x ∈ q.step.gives ∨ x ∈ q.step.replaces ∨ x ∈ q.step.restores ∨ x ∈ q.step.ends ∨
    x ∈ q.step.waits → x.item = 0

theorem keeps_of {q : Planned} (h : q.keepsToItsItem = true) : Keeps q := by
  unfold Planned.keepsToItsItem at h
  simp only [Bool.and_eq_true, List.all_eq_true, beq_iff_eq, Option.all_eq_true, Bool.or_eq_true, List.mem_append,
    Option.isNone_iff_eq_none, Option.mem_toList, List.mem_map] at h
  obtain ⟨⟨⟨⟨⟨⟨⟨h1, h2⟩, h3⟩, h4⟩, h5⟩, h6⟩, h7⟩, h8⟩ := h
  exact {
    gives := fun hl => h1.resolve_left hl
    ends := h2
    fallback := fun x hx => ⟨h3 x hx, h8 x (.inl (.inl hx))⟩
    instead := fun x hx => ⟨h4 x hx, h8 x (.inl (.inr hx))⟩
    replaces := fun hl => h5.resolve_left hl
    condition := fun c hc => ⟨h6 c hc, h8 _ (.inr ⟨c, hc, rfl⟩)⟩
    plain := fun x hx => h7 x (by
      rcases hx with h | h | h | h | h | h <;> simp [h]) }

structure WfPlan (t : Plan) : Prop where
  stays : ∀ {i j}, usesUp t.steps j i = true → t.inLoop i = true → t.inLoop j = false → t.staysOutside t.length j = true
  steps : Wf t.steps
  keeps : ∀ {i : Nat} {q : Planned}, t[i]? = some q → Keeps q
  tries : ∀ {i j}, tries t.steps i j = true → t.loop i = t.loop j
  feeds : ∀ {i j}, feeds t.steps i j = true → i < j
  waitsApart : ∀ {i j}, both? t.steps i j (fun r s => meet r.ends s.waits) = true → t.together i j = false
  between : ∀ {i j k}, i < k → k < j → t.inLoop i = true → t.loop i = t.loop j → k < t.length → j < t.length → t.loop k = t.loop i
  waits : ∀ {i j k}, before t.steps i j = true → t.together i j = false → t.together j k = true → k < t.length →
    both? t.steps i k (fun r s => meet r.ends s.waits) = true
  waits' : ∀ {i j k}, before t.steps i j = true → t.together i j = false → t.together i k = true → k < t.length →
    both? t.steps k j (fun r s => meet r.ends s.waits) = true

theorem feeds_lt_length {p : Process} {i j : Nat} (h : feeds p i j = true) : i < p.length ∧ j < p.length := by
  unfold feeds at h
  rw [Bool.and_eq_true, Bool.or_eq_true] at h
  exact h.2.elim both?_lt both?_lt

theorem before_lt_length {p : Process} : ∀ n i j, before.go p n i j = true → i < p.length ∧ j < p.length := by
  intro n
  induction n with
  | zero => intro i j h; simp [before.go] at h
  | succ n ih =>
    intro i j h
    unfold before.go at h
    rw [Bool.or_eq_true, List.any_eq_true] at h
    rcases h with h | ⟨k, _, h⟩
    · exact feeds_lt_length h
    · rw [Bool.and_eq_true] at h
      exact ⟨(feeds_lt_length h.1).1, (ih k j h.2).2⟩

theorem steps_length (t : Plan) : t.steps.length = t.length := by simp [Plan.steps]

theorem wfPlan_of {t : Plan} (h : wellFormedPlan t = true) : WfPlan t := by
  unfold wellFormedPlan at h
  rw [Bool.and_eq_true, Bool.and_eq_true, Bool.and_eq_true] at h
  obtain ⟨⟨⟨h0, h1⟩, h2⟩, h3⟩ := h
  have len := steps_length t
  have pair : ∀ {i j}, i < t.length → j < t.length → _ := fun {i j} hi hj =>
    List.all_eq_true.mp (List.all_eq_true.mp h3 i (List.mem_range.mpr hi)) j (List.mem_range.mpr hj)
  have three : ∀ {i j k}, i < t.length → j < t.length → k < t.length → _ := fun {i j k} hi hj hk =>
    List.all_eq_true.mp (Bool.and_eq_true _ _ ▸ pair hi hj).2 k (List.mem_range.mpr hk)
  constructor
  · intro i j hu hi hj
    have ⟨lj, li⟩ := both?_lt hu
    have := List.all_eq_true.mp (List.all_eq_true.mp h0 i (List.mem_range.mpr (len ▸ li))) j (List.mem_range.mpr (len ▸ lj))
    simpa [hu, hi, hj] using this
  · exact wf_of_wellFormed h1
  · exact fun hq => keeps_of (List.all_eq_true.mp h2 _ (List.mem_of_getElem? hq))
  · intro i j h
    have ⟨hi, hj⟩ := both?_lt h
    have := pair (len ▸ hi) (len ▸ hj)
    simp only [Bool.and_eq_true, h, Bool.not_true, Bool.false_or, beq_iff_eq] at this
    exact this.1.1.1
  · intro i j h
    have ⟨hi, hj⟩ := feeds_lt_length h
    have := pair (len ▸ hi) (len ▸ hj)
    simp only [Bool.and_eq_true, h, Bool.not_true, Bool.false_or, decide_eq_true_eq] at this
    exact this.1.1.2
  · intro i j h
    have ⟨hi, hj⟩ := both?_lt h
    have := pair (len ▸ hi) (len ▸ hj)
    simp only [Bool.and_eq_true, h, Bool.not_true, Bool.false_or, Bool.not_eq_true'] at this
    exact this.1.2
  · intro i j k hik hkj hl he hk hj
    have := three (by omega) hj hk (i := i)
    simp only [Bool.and_eq_true] at this
    have := this.1.1
    simpa [hik, hkj, hl, he] using this
  · intro i j k hb hn ht hk
    have ⟨hi, hj⟩ := before_lt_length _ i j hb
    have := three (len ▸ hi) (len ▸ hj) hk
    simp only [Bool.and_eq_true] at this
    simpa [hb, hn, ht] using this.1.2
  · intro i j k hb hn ht hk
    have ⟨hi, hj⟩ := before_lt_length _ i j hb
    have := three (len ▸ hi) (len ▸ hj) hk
    simp only [Bool.and_eq_true] at this
    simpa [hb, hn, ht] using this.2

/-! ## The list of nodes -/

/-- The step is there for this item. -/
def Valid (t : Plan) (count : Nat → Nat) (n : Node) : Prop :=
  n.1 < t.length ∧ match t.loop n.1 with
    | none => n.2 = 0
    | some l => 1 ≤ n.2 ∧ n.2 ≤ count l.list

theorem first_of (t : Plan) (l : Loop) : ∀ n i, i < n → t.loop i = some l →
    ∃ j, j ≤ i ∧ t.loop j = some l ∧ ∀ k, k < j → t.loop k ≠ some l := by
  intro n
  induction n with
  | zero => intro i h; omega
  | succ n ih =>
    intro i hi h
    by_cases e : ∃ k, k < i ∧ t.loop k = some l
    · obtain ⟨k, hk, hl⟩ := e
      obtain ⟨j, hj, r⟩ := ih k (by omega) hl
      exact ⟨j, by omega, r⟩
    · exact ⟨i, Nat.le_refl i, h, fun k hk hl => e ⟨k, hk, hl⟩⟩

/-- The nodes that are listed where `i` stands. -/
def nodesAt (t : Plan) (count : Nat → Nat) (i : Nat) : List Node :=
  match t.loop i with
  | none => [(i, 0)]
  | some l =>
    if (List.range i).any fun j => t.loop j == some l then []
    else (List.range (count l.list)).flatMap fun a =>
      ((List.range t.length).filter fun j => t.loop j == some l).map (·, a + 1)

theorem nodes_eq (t : Plan) (count : Nat → Nat) : nodes t count = (List.range t.length).flatMap (nodesAt t count) := rfl

theorem mem_nodesAt {t : Plan} {count : Nat → Nat} {i : Nat} {n : Node} :
    n ∈ nodesAt t count i ↔ (t.loop i = none ∧ n = (i, 0)) ∨
      ∃ l, t.loop i = some l ∧ (∀ k, k < i → t.loop k ≠ some l) ∧ t.loop n.1 = some l ∧ n.1 < t.length ∧ 1 ≤ n.2 ∧
        n.2 ≤ count l.list := by
  unfold nodesAt
  cases hl : t.loop i with
  | none => simp
  | some l =>
    by_cases h : ∃ k, k < i ∧ t.loop k = some l
    · obtain ⟨k, hk, he⟩ := h
      have : ((List.range i).any fun j => t.loop j == some l) = true :=
        List.any_eq_true.mpr ⟨k, List.mem_range.mpr hk, by simp [he]⟩
      simp only [this, ite_true, List.not_mem_nil, false_iff]
      rintro (⟨h, _⟩ | ⟨l', h, hn, _⟩)
      · cases h
      · cases h; exact hn k hk he
    · have hn : ∀ k, k < i → t.loop k ≠ some l := fun k hk he => h ⟨k, hk, he⟩
      have : ((List.range i).any fun j => t.loop j == some l) = false := by
        rw [← Bool.not_eq_true]; intro h
        obtain ⟨k, hk, he⟩ := List.any_eq_true.mp h
        exact hn k (List.mem_range.mp hk) (beq_iff_eq.mp he)
      obtain ⟨j, b⟩ := n
      simp only [this, Bool.false_eq_true, ite_false, List.mem_flatMap, List.mem_range, List.mem_map, List.mem_filter,
        beq_iff_eq, Prod.mk.injEq]
      constructor
      · rintro ⟨a, ha, k, ⟨hk, he⟩, rfl, rfl⟩
        exact .inr ⟨l, rfl, hn, he, hk, by omega, by omega⟩
      · rintro (⟨h, _⟩ | ⟨l', h, _, he, hk, h1, h2⟩)
        · cases h
        · cases h
          exact ⟨b - 1, by omega, j, ⟨hk, he⟩, rfl, by omega⟩

theorem mem_nodes {t : Plan} {count : Nat → Nat} {n : Node} : n ∈ nodes t count ↔ Valid t count n := by
  rw [nodes_eq, List.mem_flatMap]
  unfold Valid
  constructor
  · rintro ⟨i, hi, h⟩
    rcases mem_nodesAt.mp h with ⟨hl, rfl⟩ | ⟨l, _, _, hl, hn, h⟩
    · exact ⟨List.mem_range.mp hi, by simp [hl]⟩
    · exact ⟨hn, by rw [hl]; exact h⟩
  · rintro ⟨hn, h⟩
    cases hl : t.loop n.1 with
    | none =>
      rw [hl] at h
      exact ⟨n.1, List.mem_range.mpr hn, mem_nodesAt.mpr (.inl ⟨hl, Prod.ext rfl h⟩)⟩
    | some l =>
      rw [hl] at h
      obtain ⟨j, hj, he, hf⟩ := first_of t l _ n.1 (Nat.lt_succ_self _) hl
      exact ⟨j, List.mem_range.mpr (by omega), mem_nodesAt.mpr (.inr ⟨l, he, hf, hl, hn, h⟩)⟩

/-- `m` may stand before `n`: it is another node, and not one that must stand behind. -/
def MayPrecede (t : Plan) (m n : Node) : Prop :=
  m ≠ n ∧ ¬(n.1 < m.1 ∧ (t.loop n.1 ≠ t.loop m.1 ∨ t.loop n.1 = none ∨ n.2 = m.2))

theorem nodes_ordered {t : Plan} (wf : WfPlan t) (count : Nat → Nat) : (nodes t count).Pairwise (MayPrecede t) := by
  rw [nodes_eq, List.pairwise_flatMap]
  constructor
  · intro i _
    unfold nodesAt
    split
    · simp
    · split
      · exact .nil
      · rename_i l _ _
        rw [List.pairwise_flatMap]
        constructor
        · intro a _
          rw [List.pairwise_map]
          refine (List.pairwise_lt_range.filter _).imp ?_
          intro x y h
          refine ⟨fun e => ?_, fun ⟨h', _⟩ => ?_⟩
          · have := congrArg Prod.fst e; simp only at this; omega
          · simp only at h'; omega
        · refine List.pairwise_lt_range.imp ?_
          intro a b hab x hx y hy
          obtain ⟨j, hj, rfl⟩ := List.mem_map.mp hx
          obtain ⟨k, hk, rfl⟩ := List.mem_map.mp hy
          have hj := beq_iff_eq.mp (List.mem_filter.mp hj).2
          have hk := beq_iff_eq.mp (List.mem_filter.mp hk).2
          refine ⟨fun e => ?_, fun ⟨_, h⟩ => ?_⟩
          · have := congrArg Prod.snd e; simp only at this; omega
          · simp only [hj, hk, ne_eq, not_true, false_or, reduceCtorEq] at h; omega
  · refine List.pairwise_lt_range.imp_of_mem ?_
    intro i j _ hj hij x hx y hy
    have hj := List.mem_range.mp hj
    -- `y` stands in the group that starts at `j`, `x` in the one that starts at `i`
    have hy' : t.loop y.1 = t.loop j ∧ j ≤ y.1 ∧ (t.loop j = none → y.1 = j) ∧ (∀ l, t.loop j = some l → t.loop i ≠ some l) := by
      rcases mem_nodesAt.mp hy with ⟨hl, rfl⟩ | ⟨l, hl, hf, he, _⟩
      · exact ⟨rfl, Nat.le_refl _, fun _ => rfl, fun l h => by rw [hl] at h; cases h⟩
      · refine ⟨by rw [he, hl], ?_, fun h => (by rw [hl] at h; cases h), fun l' h => ?_⟩
        · exact Nat.le_of_not_lt fun h => hf _ h he
        · rw [hl] at h; cases h; exact hf i hij
    have hx' : (t.loop i = none ∧ x.1 = i) ∨ ∃ l, t.loop i = some l ∧ t.loop x.1 = some l ∧ i ≤ x.1 ∧ x.1 < t.length := by
      rcases mem_nodesAt.mp hx with ⟨hl, rfl⟩ | ⟨l, hl, hf, he, hn, _⟩
      · exact .inl ⟨hl, rfl⟩
      · exact .inr ⟨l, hl, he, Nat.le_of_not_lt fun h => hf _ h he, hn⟩
    have lt : x.1 < y.1 := by
      rcases hx' with ⟨_, h⟩ | ⟨l, hl, he, hi, hn⟩
      · omega
      · refine Nat.lt_of_lt_of_le (Nat.lt_of_not_le fun h => ?_) hy'.2.1
        have hjx : j ≠ x.1 := by
          rintro rfl
          exact hy'.2.2.2 l he hl
        have := wf.between hij (by omega : j < x.1) (by simp [Plan.inLoop, hl]) (by rw [hl, he]) hj hn
        exact hy'.2.2.2 l (by rw [this, hl]) hl
    exact ⟨fun e => by rw [e] at lt; omega, fun ⟨h, _⟩ => by omega⟩

section
variable {t : Plan} {count : Nat → Nat}

theorem node_unique (wf : WfPlan t) {h k : Nat} {n : Node} (hh : (nodes t count)[h]? = some n)
    (hk : (nodes t count)[k]? = some n) : h = k := by
  have ord := List.pairwise_iff_getElem.mp (nodes_ordered wf count)
  obtain ⟨lh, eh⟩ := List.getElem?_eq_some_iff.mp hh
  obtain ⟨lk, ek⟩ := List.getElem?_eq_some_iff.mp hk
  rcases Nat.lt_trichotomy h k with h' | h' | h'
  · exact absurd (eh.trans ek.symm) (ord h k lh lk h').1
  · exact h'
  · exact absurd (ek.trans eh.symm) (ord k h lk lh h').1

theorem node_lt (wf : WfPlan t) {h k : Nat} {m n : Node} (hh : (nodes t count)[h]? = some m)
    (hk : (nodes t count)[k]? = some n) (hlt : m.1 < n.1)
    (hn : t.loop m.1 ≠ t.loop n.1 ∨ t.loop m.1 = none ∨ m.2 = n.2) : h < k := by
  have ord := List.pairwise_iff_getElem.mp (nodes_ordered wf count)
  obtain ⟨lh, eh⟩ := List.getElem?_eq_some_iff.mp hh
  obtain ⟨lk, ek⟩ := List.getElem?_eq_some_iff.mp hk
  rcases Nat.lt_trichotomy h k with h' | h' | h'
  · exact h'
  · subst h'; rw [eh] at ek; subst ek; omega
  · have := (ord k h lk lh h').2
    rw [eh, ek] at this
    exact absurd ⟨hlt, hn⟩ this

/-- A step of the written-out process, and what it was made from. -/
theorem written_get {k : Nat} {s : Step} : (writtenOut t count)[k]? = some s ↔
    ∃ n q, (nodes t count)[k]? = some n ∧ t[n.1]? = some q ∧ s = q.forItem count n.2 := by
  unfold writtenOut
  rw [List.getElem?_map]
  constructor
  · intro h
    obtain ⟨n, hn, h⟩ := Option.map_eq_some_iff.mp h
    have hv := (mem_nodes.mp (List.mem_of_getElem? hn)).1
    refine ⟨n, t[n.1], hn, List.getElem?_eq_getElem hv, ?_⟩
    rw [← h, List.getElem?_eq_getElem hv]; rfl
  · rintro ⟨n, q, hn, hq, rfl⟩
    rw [hn, Option.map_some, hq]; rfl

theorem written_length : (writtenOut t count).length = (nodes t count).length := by simp [writtenOut]

end


/-! ## From the plan to an item -/

theorem fact_eq {x y : Fact} (n : x.name = y.name) (l : x.list = y.list) (i : x.item = y.item) : x = y := by
  cases x; cases y; simp_all

theorem ofItem_some {a l : Nat} {x : Fact} (h : x.list = some l) : ofItem a x = { x with item := a } := by simp [ofItem, h]

theorem ofItem_none {a : Nat} {x : Fact} (h : x.list = none) : ofItem a x = x := by simp [ofItem, h]

/-- Two facts of the plan that mean the same for some items are the same, and so are the items. -/
theorem ofItem_inj {a b : Nat} {x y : Fact} (hx : x.item = 0) (hy : y.item = 0) (h : ofItem a x = ofItem b y) :
    x = y ∧ (x.list = none ∨ a = b) := by
  cases hl : x.list with
  | none =>
    cases hm : y.list with
    | none => rw [ofItem_none hl, ofItem_none hm] at h; exact ⟨h, .inl rfl⟩
    | some m =>
      rw [ofItem_none hl, ofItem_some hm] at h
      have := congrArg Fact.list h
      simp only [hl, hm] at this; cases this
  | some l =>
    cases hm : y.list with
    | none =>
      rw [ofItem_some hl, ofItem_none hm] at h
      have := congrArg Fact.list h
      simp only [hl, hm] at this; cases this
    | some m =>
      rw [ofItem_some hl, ofItem_some hm] at h
      have h1 := congrArg Fact.name h
      have h2 := congrArg Fact.list h
      have h3 := congrArg Fact.item h
      exact ⟨fact_eq h1 h2 (by rw [hx, hy]), .inr h3⟩

theorem mem_ofAll {count : Nat → Nat} {a : Nat} {x y : Fact} (hx : x.item = 0) (hy : y.item = 0) :
    ofItem a x ∈ ofAll count y ↔ x = y ∧ ∀ l, x.list = some l → a ≤ count l := by
  unfold ofAll
  cases hl : y.list with
  | none =>
    simp only [List.mem_singleton]
    constructor
    · intro h
      have ⟨e, _⟩ := ofItem_inj (b := a) hx hy (h.trans (ofItem_none hl).symm)
      exact ⟨e, fun l h => by rw [e, hl] at h; cases h⟩
    · rintro ⟨rfl, _⟩; exact ofItem_none hl
  | some l =>
    simp only [List.mem_cons, List.mem_map, List.mem_range]
    constructor
    · rintro (h | ⟨b, hb, h⟩)
      · have h : ofItem 0 y = ofItem a x := by
          rw [h, ofItem_some hl]
          exact fact_eq rfl rfl hy.symm
        have ⟨e, i⟩ := ofItem_inj hy hx h
        subst e
        refine ⟨rfl, fun m hm => ?_⟩
        have := i.resolve_left (by simp [hl])
        omega
      have h : ofItem (b + 1) y = ofItem a x := by rw [ofItem_some hl, ← h, hl]
      have ⟨e, i⟩ := ofItem_inj hy hx h
      subst e
      refine ⟨rfl, fun m hm => ?_⟩
      rw [hl] at hm; cases hm
      have := i.resolve_left (by simp [hl])
      omega
    · rintro ⟨rfl, h⟩
      have := h l hl
      by_cases ha : a = 0
      · subst ha
        refine .inl ?_
        rw [ofItem_some hl]
        exact fact_eq rfl rfl hx.symm
      · have e : a - 1 + 1 = a := by omega
        exact .inr ⟨a - 1, by omega, by rw [ofItem_some hl, e, hl]⟩

/-- Two steps exclude each other for the items that concern each other when they do so in the plan. -/
theorem excludes_seen {count : Nat → Nat} {q r : Planned} (kq : Keeps q) (kr : Keeps r) {a b : Nat}
    (h : ∀ l, q.loop.map (·.list) = some l → r.loop.map (·.list) = some l → a = b) :
    (r.forItem count b).excludes (q.forItem count a) = r.step.excludes q.step := by
  rw [Bool.eq_iff_iff]
  constructor
  · intro he
    obtain ⟨_, h1, _, h2, e, ne⟩ := excludes_iff.mp he
    obtain ⟨d, hd, rfl⟩ := List.mem_map.mp h1
    obtain ⟨c, hc, rfl⟩ := List.mem_map.mp h2
    exact excludes_iff.mpr ⟨d, hd, c, hc, (ofItem_inj (kr.condition d hd).2 (kq.condition c hc).2 e).1, ne⟩
  · intro he
    obtain ⟨d, hd, c, hc, same, ne⟩ := excludes_iff.mp he
    refine excludes_iff.mpr ⟨_, List.mem_map.mpr ⟨d, hd, rfl⟩, _, List.mem_map.mpr ⟨c, hc, rfl⟩, ?_, ne⟩
    show ofItem _ d.fact = ofItem _ c.fact
    rw [same]
    cases hl : c.fact.list with
    | none => rw [ofItem_none hl, ofItem_none hl]
    | some l =>
      have hq := (kq.condition c hc).1.resolve_left (by simp [hl])
      have hr := (kr.condition d hd).1.resolve_left (by simp [same, hl])
      rw [h l (by rw [← hq, hl]) (by rw [← hr, same, hl])]

theorem mem_meant {count : Nat → Nat} {loop : Option Loop} {a b : Nat} {x y : Fact} (hx : x.item = 0) (hy : y.item = 0) :
    ofItem b x ∈ meant count loop a y ↔ x = y ∧
      ∀ l, x.list = some l → if loop.map (·.list) = some l then b = a else b ≤ count l := by
  unfold meant
  by_cases h : (y.list.isSome && y.list == loop.map (·.list)) = true
  · rw [ite_eq_left h]
    simp only [Bool.and_eq_true, beq_iff_eq] at h
    obtain ⟨l, hl⟩ := Option.isSome_iff_exists.mp h.1
    simp only [List.mem_singleton]
    constructor
    · intro e
      have ⟨e, i⟩ := ofItem_inj hx hy e
      subst e
      refine ⟨rfl, fun m hm => ?_⟩
      rw [ite_eq_left (by rw [← h.2, hm])]
      exact i.resolve_left (by simp [hl])
    · rintro ⟨rfl, i⟩
      have := i l hl
      rw [ite_eq_left (by rw [← h.2, hl])] at this
      rw [this]
  · rw [ite_eq_right h, mem_ofAll hx hy]
    constructor
    · rintro ⟨rfl, i⟩
      refine ⟨rfl, fun l hl => ?_⟩
      rw [ite_eq_right (fun e => h (by simp [hl, e]))]
      exact i l hl
    · rintro ⟨rfl, i⟩
      refine ⟨rfl, fun l hl => ?_⟩
      have := i l hl
      rwa [ite_eq_right (fun e => h (by simp [hl, e]))] at this

/-- What a fact means for some item is a fact of some item. -/
theorem meant_form {count : Nat → Nat} {loop : Option Loop} {a : Nat} {x y : Fact} (hy : y.item = 0) (h : x ∈ meant count loop a y) :
    ∃ b, x = ofItem b y := by
  unfold meant at h
  split at h
  · exact ⟨a, List.mem_singleton.mp h⟩
  · unfold ofAll at h
    cases hl : y.list with
    | none => rw [hl] at h; exact ⟨0, by rw [List.mem_singleton.mp h, ofItem_none hl]⟩
    | some l =>
      rw [hl] at h
      rcases List.mem_cons.mp h with h | h
      · exact ⟨0, by rw [h, ofItem_some hl]; exact fact_eq rfl rfl hy⟩
      · obtain ⟨b, _, h⟩ := List.mem_map.mp h
        exact ⟨b + 1, by rw [← h, ofItem_some hl, hl]⟩

section
variable {count : Nat → Nat} {q r : Planned} {a b : Nat}

theorem changes_forItem : (q.forItem count a).changes = q.step.changes := by
  unfold Planned.forItem Step.changes
  cases q.step.effect <;> rfl

theorem forGood_forItem : (q.forItem count a).isForGood = q.step.isForGood := by
  unfold Planned.forItem Step.isForGood
  cases q.step.effect <;> rfl

theorem restores_forItem : (q.forItem count a).restores = q.step.restores.flatMap (meant count q.loop a) := by
  unfold Planned.forItem Step.restores
  cases q.step.effect <;> rfl

/-- What a step uses up or gives back, met with what another one gives. -/
theorem meet_out {ys zs : List Fact} (hy : ∀ y ∈ ys, y.item = 0 ∧ (q.loop ≠ none → y.list = q.loop.map (·.list)))
    (hz : ∀ z ∈ zs, z.item = 0 ∧ (r.loop ≠ none → z.list = r.loop.map (·.list))) (ha : ∀ l, q.loop = some l → a ≤ count l.list)
    (hb : ∀ l, r.loop = some l → b ≤ count l.list) :
    meet (ys.flatMap (meant count q.loop a)) (zs.flatMap (meant count r.loop b)) = true ↔
      meet ys zs = true ∧ (r.loop ≠ none → q.loop ≠ none → a = b) := by
  rw [meet_iff, meet_iff]
  constructor
  · rintro ⟨x, h1, h2⟩
    obtain ⟨y, my, h1⟩ := List.mem_flatMap.mp h1
    obtain ⟨z, mz, h2⟩ := List.mem_flatMap.mp h2
    obtain ⟨c, rfl⟩ := meant_form (hz z mz).1 h2
    obtain ⟨e, i⟩ := (mem_meant (hz z mz).1 (hy y my).1).mp h1
    obtain ⟨_, i'⟩ := (mem_meant (hz z mz).1 (hz z mz).1).mp h2
    subst e
    refine ⟨⟨z, my, mz⟩, fun hr hl => ?_⟩
    obtain ⟨l, hl'⟩ := Option.ne_none_iff_exists'.mp hl
    have own := (hy z my).2 hl
    have own' := (hz z mz).2 hr
    rw [hl', Option.map_some] at own
    have h1 := i l.list own
    have h2 := i' l.list own
    rw [ite_eq_left (by rw [hl', Option.map_some])] at h1
    rw [ite_eq_left (by rw [← own', own])] at h2
    exact h1.symm.trans h2
  · rintro ⟨⟨x, my, mz⟩, h⟩
    have xi := (hy x my).1
    -- the item in which both have a part
    by_cases hr : r.loop = none
    · refine ⟨ofItem (if q.loop = none then 0 else a) x, List.mem_flatMap.mpr ⟨x, my, (mem_meant xi xi).mpr ⟨rfl, fun l hl => ?_⟩⟩,
        List.mem_flatMap.mpr ⟨x, mz, (mem_meant xi xi).mpr ⟨rfl, fun l hl => ?_⟩⟩⟩
      · split
        · rename_i e
          rw [ite_eq_right (by intro h; rw [h] at e; cases e)]
        · rename_i e
          by_cases hq : q.loop = none
          · simp [hq]
          · exact absurd ((hy x my).2 hq ▸ hl) e
      · rw [ite_eq_right (by rw [hr]; simp)]
        split
        · omega
        · rename_i hq
          obtain ⟨m, hm⟩ := Option.ne_none_iff_exists'.mp hq
          have := (hy x my).2 hq
          rw [hl, hm, Option.map_some, Option.some.injEq] at this
          exact this ▸ ha m hm
    · refine ⟨ofItem b x, List.mem_flatMap.mpr ⟨x, my, (mem_meant xi xi).mpr ⟨rfl, fun l hl => ?_⟩⟩,
        List.mem_flatMap.mpr ⟨x, mz, (mem_meant xi xi).mpr ⟨rfl, fun l hl => ?_⟩⟩⟩
      · split
        · rename_i e
          exact (h hr (by rintro h; rw [h] at e; cases e)).symm
        · have := (hz x mz).2 hr
          rw [hl] at this
          obtain ⟨m, hm, e⟩ := Option.map_eq_some_iff.mp this.symm
          exact e ▸ hb m hm
      · have := (hz x mz).2 hr
        rw [ite_eq_left (by rw [← this, hl])]

end

section
variable {t : Plan} {count : Nat → Nat} {h k : Nat} {m n : Node}

/-- A node, with its step. -/
structure NodeAt (t : Plan) (count : Nat → Nat) (k : Nat) (n : Node) (q : Planned) : Prop where
  node : (nodes t count)[k]? = some n
  step : t[n.1]? = some q
  out : (writtenOut t count)[k]? = some (q.forItem count n.2)
  valid : Valid t count n

theorem nodeAt (hk : (nodes t count)[k]? = some n) : ∃ q, NodeAt t count k n q := by
  have hv := mem_nodes.mp (List.mem_of_getElem? hk)
  have hq := List.getElem?_eq_getElem hv.1
  exact ⟨_, hk, hq, written_get.mpr ⟨n, _, hk, hq, rfl⟩, hv⟩

theorem NodeAt.inside {q : Planned} (nk : NodeAt t count k n q) : ∀ l, q.loop = some l → 1 ≤ n.2 ∧ n.2 ≤ count l.list := by
  intro l hl
  have := nk.valid.2
  rw [loop_of nk.step, hl] at this
  exact this

theorem NodeAt.outside {q : Planned} (nk : NodeAt t count k n q) (hl : q.loop = none) : n.2 = 0 := by
  have := nk.valid.2
  rw [loop_of nk.step, hl] at this
  exact this

theorem NodeAt.inPlan {q : Planned} (nk : NodeAt t count k n q) : t.steps[n.1]? = some q.step := steps_get.mpr ⟨q, nk.step, rfl⟩

theorem at?_out {q : Planned} (nk : NodeAt t count k n q) {f : Step → Bool} (hf : f (q.forItem count n.2) = f q.step) :
    at? (writtenOut t count) k f = at? t.steps n.1 f := by
  unfold at?
  rw [nk.out, nk.inPlan]
  exact hf

theorem both?_out {q r : Planned} (nh : NodeAt t count h m q) (nk : NodeAt t count k n r) {f : Step → Step → Bool} :
    (both? (writtenOut t count) h k f = true ↔ f (q.forItem count m.2) (r.forItem count n.2) = true) ∧
      (both? t.steps m.1 n.1 f = true ↔ f q.step r.step = true) := by
  unfold both?
  rw [nh.out, nk.out, nh.inPlan, nk.inPlan]
  simp

theorem inLoop_iff {q : Planned} (nk : NodeAt t count k n q) : t.inLoop n.1 = true ↔ q.loop ≠ none := by
  unfold Plan.inLoop
  rw [loop_of nk.step, Option.isSome_iff_ne_none]

/-- Seen from `n`, the step of `m` is `m`. -/
theorem seen_iff {q : Planned} (nh : NodeAt t count h m q) {a : Nat} : m = seenFrom t a m.1 ↔ (q.loop ≠ none → m.2 = a) := by
  unfold seenFrom
  by_cases hl : t.inLoop m.1 = true
  · rw [ite_eq_left hl]
    exact ⟨fun e _ => congrArg Prod.snd e, fun e => Prod.ext rfl (e ((inLoop_iff nh).mp hl))⟩
  · rw [ite_eq_right hl]
    have hn : q.loop = none := by
      by_cases e : q.loop = none
      · exact e
      · exact absurd ((inLoop_iff nh).mpr e) hl
    exact ⟨fun _ e => absurd hn e, fun _ => Prod.ext rfl (nh.outside hn)⟩

theorem seen_self {q : Planned} (nh : NodeAt t count h m q) : seenFrom t m.2 m.1 = m := ((seen_iff nh).mpr fun _ => rfl).symm

theorem gives_plain {q : Planned} (kq : Keeps q) : ∀ z ∈ q.step.gives, z.item = 0 ∧ (q.loop ≠ none → z.list = q.loop.map (·.list)) :=
  fun z hz => ⟨kq.plain z (.inr (.inl hz)), fun hl => kq.gives hl z hz⟩

/-- A step in a `For each` uses up what is of its own item. One outside may have given it for all. -/
theorem concerns_iff {q r : Planned} (nh : NodeAt t count h m q) (nk : NodeAt t count k n r) :
    (t.inLoop n.1 = true → m = seenFrom t n.2 m.1) ↔ (r.loop ≠ none → q.loop ≠ none → m.2 = n.2) := by
  rw [seen_iff nh, inLoop_iff nk]

theorem usesUp_out (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n) :
    usesUp (writtenOut t count) h k = true ↔ usesUp t.steps m.1 n.1 = true ∧ (t.inLoop n.1 = true → m = seenFrom t n.2 m.1) := by
  obtain ⟨q, nh⟩ := nodeAt hh
  obtain ⟨r, nk⟩ := nodeAt hk
  have kq := wf.keeps nh.step
  unfold usesUp
  rw [(both?_out nh nk).1, (both?_out nh nk).2, concerns_iff nh nk, Bool.and_eq_true, Bool.and_eq_true]
  have met : meet (q.forItem count m.2).replaces (r.forItem count n.2).gives = true ↔ _ :=
    meet_out (fun y hy => ⟨kq.plain y (.inr (.inr (.inl hy))), fun hl => kq.replaces hl y hy⟩) (gives_plain (wf.keeps nk.step))
      (fun l hl => (nh.inside l hl).2) (fun l hl => (nk.inside l hl).2)
  rw [met]
  constructor
  · rintro ⟨⟨h1, h2⟩, h3⟩
    exact ⟨⟨h1, by rwa [excludes_seen kq (wf.keeps nk.step) fun _ hl hl' => h2 (fun e => by simp [e] at hl') fun e => by simp [e] at hl] at h3⟩, h2⟩
  · rintro ⟨⟨h1, h3⟩, h2⟩
    exact ⟨⟨h1, h2⟩, by rwa [excludes_seen kq (wf.keeps nk.step) fun _ hl hl' => h2 (fun e => by simp [e] at hl') fun e => by simp [e] at hl]⟩

theorem givesBack_out (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n) :
    givesBack (writtenOut t count) h k = true ↔ givesBack t.steps m.1 n.1 = true ∧ (t.inLoop n.1 = true → m = seenFrom t n.2 m.1) := by
  have used := usesUp_out wf hh hk
  obtain ⟨q, nh⟩ := nodeAt hh
  obtain ⟨r, nk⟩ := nodeAt hk
  have kq := wf.keeps nh.step
  unfold givesBack
  rw [Bool.and_eq_true, Bool.and_eq_true, used, (both?_out nh nk).1, (both?_out nh nk).2, concerns_iff nh nk, restores_forItem]
  have met := meet_out (count := count) (q := q) (r := r) (a := m.2) (b := n.2)
    (fun y hy => ⟨kq.plain y (.inr (.inr (.inr (.inl hy)))), fun hl => kq.replaces hl y (wf.steps.restores nh.inPlan hy)⟩)
    (gives_plain (wf.keeps nk.step)) (fun l hl => (nh.inside l hl).2) (fun l hl => (nk.inside l hl).2)
  constructor
  · rintro ⟨⟨h1, h2⟩, h3⟩
    exact ⟨⟨h1, (met.mp h3).1⟩, h2⟩
  · rintro ⟨⟨h1, h3⟩, h2⟩
    exact ⟨⟨h1, h2⟩, met.mpr ⟨h3, h2⟩⟩

theorem tries_out (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n) :
    tries (writtenOut t count) h k = true ↔ tries t.steps m.1 n.1 = true ∧ m.2 = n.2 := by
  obtain ⟨q, nh⟩ := nodeAt hh
  obtain ⟨r, nk⟩ := nodeAt hk
  have kq := wf.keeps nh.step
  have kr := wf.keeps nk.step
  unfold tries
  rw [(both?_out nh nk).1, (both?_out nh nk).2]
  simp only [Bool.and_eq_true, bne_iff_ne, beq_iff_eq, Planned.forItem]
  cases hi : q.step.instead with
  | none => simp
  | some x =>
    cases hf : r.step.fallback with
    | none => simp
    | some y =>
      have ⟨xl, xi⟩ := kq.instead x hi
      have ⟨yl, yi⟩ := kr.fallback y hf
      simp only [Option.map_some, ne_eq, reduceCtorEq, not_false_eq_true, Option.some.injEq, true_and]
      constructor
      · intro e
        have ⟨e, i⟩ := ofItem_inj xi yi e
        refine ⟨e, i.elim (fun hn => ?_) id⟩
        have hq : q.loop = none := by rw [xl] at hn; simpa using hn
        have hr : r.loop = none := by rw [e, yl] at hn; simpa using hn
        rw [nh.outside hq, nk.outside hr]
      · rintro ⟨rfl, e⟩; rw [e]

/-- The rules for facts and changes hold for the written-out process. -/
theorem shape_out (wf : WfPlan t) : Shape (writtenOut t count) := by
  constructor
  · intro k s x hs hx
    obtain ⟨n, q, hn, hq, rfl⟩ := written_get.mp hs
    obtain ⟨y, hy, hx⟩ := List.mem_flatMap.mp hx
    exact List.mem_flatMap.mpr ⟨y, wf.steps.uses (steps_get.mpr ⟨q, hq, rfl⟩) hy, hx⟩
  · intro k s x hs hx
    obtain ⟨n, q, hn, hq, rfl⟩ := written_get.mp hs
    rw [restores_forItem] at hx
    obtain ⟨y, hy, hx⟩ := List.mem_flatMap.mp hx
    exact List.mem_flatMap.mpr ⟨y, wf.steps.restores (steps_get.mpr ⟨q, hq, rfl⟩) hy, hx⟩
  · intro h k s s' x w hs hs' h1 h2 h3 h4
    obtain ⟨m, q, hm, hq, rfl⟩ := written_get.mp hs
    obtain ⟨n, r, hn, hr, rfl⟩ := written_get.mp hs'
    have kq := wf.keeps hq
    have gave := gives_plain (wf.keeps hr)
    rw [restores_forItem] at h1 ⊢
    obtain ⟨y, hy, h1⟩ := List.mem_flatMap.mp h1
    obtain ⟨z, hz, h2⟩ := List.mem_flatMap.mp h2
    obtain ⟨_, rfl⟩ := meant_form (gave z hz).1 h2
    obtain ⟨y', hy', h3⟩ := List.mem_flatMap.mp h3
    obtain ⟨z', hz', h4⟩ := List.mem_flatMap.mp h4
    obtain ⟨_, rfl⟩ := meant_form (gave z' hz').1 h4
    obtain ⟨rfl, _⟩ := (mem_meant (gave z hz).1 (kq.plain y (.inr (.inr (.inr (.inl hy)))))).mp h1
    have h3' := h3
    obtain ⟨rfl, _⟩ := (mem_meant (gave z' hz').1 (kq.plain y' (.inr (.inr (.inl hy'))))).mp h3
    exact List.mem_flatMap.mpr ⟨z', wf.steps.whole (steps_get.mpr ⟨q, hq, rfl⟩) (steps_get.mpr ⟨r, hr, rfl⟩) hy hz hy' hz', h3'⟩
  · intro k s x hs hx
    obtain ⟨n, q, hn, hq, rfl⟩ := written_get.mp hs
    obtain ⟨y, hy, _⟩ := List.mem_flatMap.mp hx
    rw [changes_forItem]
    exact wf.steps.changes (steps_get.mpr ⟨q, hq, rfl⟩) hy
  · intro h k s s' x hs hs' hx hx' hn'
    obtain ⟨m, q, hm, hq, rfl⟩ := written_get.mp hs
    obtain ⟨n, r, hn, hr, rfl⟩ := written_get.mp hs'
    obtain ⟨z, hz, hx⟩ := List.mem_flatMap.mp hx
    obtain ⟨y, hy, hx'⟩ := List.mem_flatMap.mp hx'
    have ⟨zi, zl⟩ := gives_plain (wf.keeps hq) z hz
    obtain ⟨c, rfl⟩ := meant_form zi hx
    have i₀ := ((mem_meant zi zi).mp hx).2
    obtain ⟨rfl, i⟩ := (mem_meant zi ((wf.keeps hr).plain y (.inr (.inr (.inl hy))))).mp hx'
    rw [excludes_seen (wf.keeps hr) (wf.keeps hq) fun l h1 h2 => by
      have own := (zl (by intro e; simp [e] at h2)).trans h2
      have h3 := i l own
      have h4 := i₀ l own
      rw [ite_eq_left h1] at h3
      rw [ite_eq_left h2] at h4
      exact h3.symm.trans h4] at hn'
    refine node_lt wf hm hn (wf.steps.order (steps_get.mpr ⟨q, hq, rfl⟩) (steps_get.mpr ⟨r, hr, rfl⟩) hz hy hn') ?_
    by_cases e : t.loop m.1 = t.loop n.1
    · refine .inr ?_
      cases hl : t.loop m.1 with
      | none => exact .inl rfl
      | some l =>
        have hq' := (loop_of hq).symm.trans hl
        have hr' := (loop_of hr).symm.trans (e ▸ hl)
        rw [hq', Option.map_some] at zl
        have h1 := i l.list (zl (by simp))
        have h2 := i₀ l.list (zl (by simp))
        rw [ite_eq_left (by rw [hr', Option.map_some])] at h1
        rw [ite_eq_left (by rw [hq', Option.map_some])] at h2
        exact .inr (h2.symm.trans h1)
    · exact .inl e

/-- Who waits for a step waits for it for every item. -/
theorem waits_out (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n)
    (hw : both? t.steps m.1 n.1 (fun r s => meet r.ends s.waits) = true) : before (writtenOut t count) h k = true := by
  obtain ⟨q, nh⟩ := nodeAt hh
  obtain ⟨r, nk⟩ := nodeAt hk
  have kq := wf.keeps nh.step
  have apart := wf.waitsApart hw
  obtain ⟨x, he, hw⟩ := meet_iff.mp ((both?_out nh nk).2.mp hw)
  have xi := kq.plain x (.inr (.inr (.inr (.inr (.inl he)))))
  apply before_of_feeds
  unfold feeds
  rw [Bool.and_eq_true, Bool.or_eq_true]
  refine ⟨?_, .inl ((both?_out nh nk).1.mpr ?_)⟩
  · rw [bne_iff_ne]; rintro rfl
    rw [hh] at hk; cases hk
    simp [Plan.together] at apart
  · rw [Bool.or_eq_true]
    refine .inr (meet_iff.mpr ⟨ofItem m.2 x, List.mem_map.mpr ⟨x, he, rfl⟩, List.mem_flatMap.mpr ⟨x, hw, ?_⟩⟩)
    refine (mem_ofAll xi xi).mpr ⟨rfl, fun l hl => ?_⟩
    rw [kq.ends x he] at hl
    obtain ⟨l', hl', rfl⟩ := Option.map_eq_some_iff.mp hl
    exact (nh.inside l' hl').2

theorem before_out (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n)
    (hb : before t.steps m.1 n.1 = true) (apart : t.together m.1 n.1 = false) : before (writtenOut t count) h k = true :=
  waits_out wf hh hk (wf.waits hb apart (by simp [Plan.together]) (mem_nodes.mp (List.mem_of_getElem? hk)).1)

theorem excludes_same {q r : Planned} (kq : Keeps q) (kr : Keeps r) {a : Nat}
    (h : (q.forItem count a).excludes (r.forItem count a) = true) : q.step.excludes r.step = true := by
  obtain ⟨_, h1, _, h2, e, ne⟩ := excludes_iff.mp h
  obtain ⟨c, hc, rfl⟩ := List.mem_map.mp h1
  obtain ⟨d, hd, rfl⟩ := List.mem_map.mp h2
  exact excludes_iff.mpr ⟨c, hc, d, hd, (ofItem_inj (kq.condition c hc).2 (kr.condition d hd).2 e).1, ne⟩

theorem feeds_same (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n)
    (hl : t.inLoop m.1 = true) (he : t.loop m.1 = t.loop n.1) (hi : m.2 = n.2) (hf : feeds t.steps m.1 n.1 = true) :
    feeds (writtenOut t count) h k = true := by
  obtain ⟨q, nh⟩ := nodeAt hh
  obtain ⟨r, nk⟩ := nodeAt hk
  have kq := wf.keeps nh.step
  have kr := wf.keeps nk.step
  have hlt := node_lt wf hh hk (wf.feeds hf) (.inr (.inr hi))
  unfold feeds at hf ⊢
  rw [Bool.and_eq_true, Bool.or_eq_true] at hf ⊢
  refine ⟨by simp; omega, ?_⟩
  rcases hf.2 with hf | hf
  · have hf := (both?_out nh nk).2.mp hf
    rw [Bool.or_eq_true, Bool.and_eq_true] at hf
    rcases hf with ⟨hg, hx⟩ | hw
    · refine .inl ((both?_out nh nk).1.mpr ?_)
      rw [Bool.or_eq_true, Bool.and_eq_true]
      refine .inl ⟨?_, ?_⟩
      · obtain ⟨x, h1, h2⟩ := meet_iff.mp hg
        have ⟨xi, xl⟩ := gives_plain kq x h1
        have xl := xl ((inLoop_iff nh).mp hl)
        refine meet_iff.mpr ⟨ofItem m.2 x, List.mem_flatMap.mpr ⟨x, h1, ?_⟩, List.mem_flatMap.mpr ⟨x, h2, ?_⟩⟩
        · refine (mem_meant xi xi).mpr ⟨rfl, fun l hl => ?_⟩
          rw [ite_eq_left (by rw [← hl, xl])]
        · refine (mem_meant xi xi).mpr ⟨rfl, fun l hl => ?_⟩
          rw [ite_eq_left (by rw [← hl, xl, ← loop_of nh.step, ← loop_of nk.step, he])]
          exact hi
      · simp only [Bool.not_eq_true', ← Bool.not_eq_true] at hx ⊢
        exact fun h => hx (excludes_same kq kr (hi ▸ h))
    · have := wf.waitsApart ((both?_out nh nk).2.mpr hw)
      simp [Plan.together, hl, he] at this
  · exact .inr ((tries_out wf hh hk).mpr ⟨hf, hi⟩)

theorem lt_of_before (wf : WfPlan t) : ∀ n i j, before.go t.steps n i j = true → i < j := by
  intro n
  induction n with
  | zero => intro i j h; simp [before.go] at h
  | succ n ih =>
    intro i j h
    unfold before.go at h
    rw [Bool.or_eq_true, List.any_eq_true] at h
    rcases h with h | ⟨k, _, h⟩
    · exact wf.feeds h
    · rw [Bool.and_eq_true] at h
      exact Nat.lt_trans (wf.feeds h.1) (ih k j h.2)

theorem index_of {n : Node} (h : Valid t count n) : ∃ k : Nat, (nodes t count)[k]? = some n :=
  List.getElem?_of_mem (mem_nodes.mpr h)

/-- What comes before in one `For each` comes before for every item by itself. -/
theorem before_same (wf : WfPlan t) : ∀ d i j a h k, before.go t.steps d i j = true → t.inLoop i = true → t.loop i = t.loop j →
    (nodes t count)[h]? = some (i, a) → (nodes t count)[k]? = some (j, a) →
    ∀ e, k - h ≤ e → before.go (writtenOut t count) e h k = true := by
  intro d
  induction d with
  | zero => intro i j a h k hb; simp [before.go] at hb
  | succ d ih =>
    intro i j a h k hb hl he hh hk e hle
    have hlt := node_lt wf hh hk (lt_of_before wf _ _ _ hb) (.inr (.inr rfl))
    obtain ⟨e, rfl⟩ : ∃ e', e = e' + 1 := ⟨e - 1, by omega⟩
    unfold before.go at hb ⊢
    rw [Bool.or_eq_true, List.any_eq_true] at hb ⊢
    rcases hb with hf | ⟨g, _, hb⟩
    · exact .inl (feeds_same wf hh hk hl he rfl hf)
    · rw [Bool.and_eq_true] at hb
      have hg : t.loop i = t.loop g := by
        by_cases eg : t.loop i = t.loop g
        · exact eg
        · have ig := wf.feeds hb.1
          have apart : t.together i g = false := by simp [Plan.together, eg]; omega
          have jl := before_lt_length _ _ _ hb.2
          have := wf.waits' (before_of_feeds hb.1) apart (k := j) (by simp [Plan.together, hl, he]) (steps_length t ▸ jl.2)
          have jg : j < g := wf.feeds (by
            unfold feeds
            rw [Bool.and_eq_true, Bool.or_eq_true]
            have hne : j ≠ g := fun e => eg (e ▸ he)
            refine ⟨by simpa using hne, .inl ?_⟩
            obtain ⟨s, s', hs, hs', hm⟩ := both?_iff.mp this
            exact both?_iff.mpr ⟨s, s', hs, hs', by rw [hm, Bool.or_true]⟩)
          have := lt_of_before wf _ _ _ hb.2
          omega
      have vi := mem_nodes.mp (List.mem_of_getElem? hh)
      have gl := (feeds_lt_length hb.1).2
      rw [steps_length] at gl
      obtain ⟨c, hc⟩ := index_of (t := t) (count := count) (n := (g, a)) ⟨gl, by
        have := vi.2
        simp only [← hg] at this ⊢
        exact this⟩
      have h1 := node_lt wf hh hc (wf.feeds hb.1) (.inr (.inr rfl))
      have h2 := node_lt wf hc hk (lt_of_before wf _ _ _ hb.2) (.inr (.inr rfl))
      refine .inr ⟨c, List.mem_range.mpr ?_, ?_⟩
      · rw [written_length]; exact (List.getElem?_eq_some_iff.mp hc).1
      · rw [Bool.and_eq_true]
        exact ⟨feeds_same wf hh hc hl hg rfl hb.1,
          ih g j a c k hb.2 (by unfold Plan.inLoop at hl ⊢; rw [← hg]; exact hl) (hg ▸ he) hc hk e (by omega)⟩

end

/-! ## Seen from one item -/

section
variable {t : Plan} {count : Nat → Nat} {w : World} {ended done : List Nat} {f : Nat} {m n : Node}

/-- The step is there, seen from item `a`, and has the property in the written-out process. -/
def Seen (t : Plan) (count : Nat → Nat) (a : Nat) (such : Nat → Prop) (i : Nat) : Prop :=
  ∃ k : Nat, (nodes t count)[k]? = some (seenFrom t a i) ∧ such k

theorem seen_same_loop {i j a : Nat} (h : t.loop i = t.loop j) : (seenFrom t a i).2 = (seenFrom t a j).2 := by
  unfold seenFrom Plan.inLoop
  rw [h]

/-- The steps seen from one item run as those of a flat process do. -/
theorem running_seen (wf : WfPlan t) (a : Nat) :
    Running t.steps (Seen t count a fun k => runs (writtenOut t count) w k = true)
      (Seen t count a fun k => handsOver (writtenOut t count) w k = true) := by
  constructor
  · rintro i j ⟨h, hh, rh⟩ ⟨k, hk, rk⟩
    obtain ⟨q, nh⟩ := nodeAt hh
    obtain ⟨r, nk⟩ := nodeAt hk
    have out := no_exclusion rh rk
    rw [← Bool.not_eq_true] at out ⊢
    intro he
    refine out ((both?_out nh nk).1.mpr ?_)
    have he := (both?_out nh nk).2.mp he
    obtain ⟨c, hc, d, hd, same, ne⟩ := excludes_iff.mp he
    refine excludes_iff.mpr ⟨_, List.mem_map.mpr ⟨c, hc, rfl⟩, _, List.mem_map.mpr ⟨d, hd, rfl⟩, ?_, ne⟩
    have kc := (wf.keeps nh.step).condition c hc
    have kd := (wf.keeps nk.step).condition d hd
    show ofItem _ c.fact = ofItem _ d.fact
    rw [← same] at kd ⊢
    cases hl : c.fact.list with
    | none => rw [ofItem_none hl, ofItem_none hl]
    | some l =>
      have e : ∀ {k n q}, NodeAt t count k n q → (c.fact.list = none ∨ c.fact.list = q.loop.map (·.list)) →
          t.inLoop n.1 = true := by
        intro k n q nk h
        refine (inLoop_iff nk).mpr fun hn => ?_
        rw [hl, hn] at h; simp at h
      have h1 := e nh kc.1
      have h2 := e nk kd.1
      simp only [seenFrom] at h1 h2
      simp only [seenFrom, h1, h2, ite_true]
  · rintro i j ht ⟨k, hk, rk⟩
    have hl := wf.tries ht
    have vk := mem_nodes.mp (List.mem_of_getElem? hk)
    have li := (both?_lt ht).1
    rw [steps_length] at li
    have items := seen_same_loop (a := a) hl
    obtain ⟨h, hh⟩ := index_of (t := t) (count := count) (n := seenFrom t a i) ⟨li, by
      have := vk.2
      rw [← items] at this
      simpa only [seenFrom, hl] using this⟩
    obtain ⟨g, lg, tg, og, rg⟩ := trier ((tries_out wf hh hk).mpr ⟨ht, items⟩) rk
    rw [written_length] at lg
    obtain ⟨tm, im⟩ := (tries_out wf (List.getElem?_eq_getElem lg) hk).mp tg
    have hm : (nodes t count)[g]? = some (seenFrom t a (nodes t count)[g].1) := by
      rw [List.getElem?_eq_getElem lg]
      congr 1
      exact Prod.ext rfl (im.trans (seen_same_loop (wf.tries tm)).symm)
    exact ⟨_, tm, ⟨g, hm, og⟩, ⟨g, hm, rg⟩⟩

/-- What is done, seen from item `a`. -/
def doneFrom (t : Plan) (count : Nat → Nat) (done : List Nat) (a i : Nat) : Bool :=
  done.any fun k => (nodes t count)[k]? == some (seenFrom t a i)

theorem doneFrom_iff {a i : Nat} : doneFrom t count done a i = true ↔
    ∃ k, k ∈ done ∧ (nodes t count)[k]? = some (seenFrom t a i) := by
  simp [doneFrom]

theorem done_node (wf : WfPlan t) {k a : Nat} (hk : (nodes t count)[k]? = some n) (e : n = seenFrom t a n.1) :
    doneFrom t count done a n.1 = true ↔ k ∈ done := by
  rw [doneFrom_iff]
  constructor
  · rintro ⟨h, hd, hh⟩
    rw [← e] at hh
    exact node_unique wf hh hk ▸ hd
  · exact fun h => ⟨k, h, by rw [hk, ← e]⟩

theorem apart_symm {i j : Nat} (h : t.together i j = false) : t.together j i = false := by
  rw [← Bool.not_eq_true] at h ⊢
  intro e
  apply h
  unfold Plan.together Plan.inLoop at e ⊢
  simp only [Bool.or_eq_true, beq_iff_eq, Bool.and_eq_true] at e ⊢
  rcases e with e | ⟨e1, e2⟩
  · exact .inl e.symm
  · exact .inr ⟨e2 ▸ e1, e2.symm⟩

theorem replaced_loop (wf : WfPlan t) {i : Nat} : ∀ d j, isReplacedBy.go t.steps i d j = true → t.loop i = t.loop j := by
  intro d
  induction d with
  | zero => intro j h; simp [isReplacedBy.go] at h
  | succ d ih =>
    intro j h
    unfold isReplacedBy.go at h
    obtain ⟨g, _, h⟩ := List.any_eq_true.mp h
    rw [Bool.and_eq_true, Bool.or_eq_true, beq_iff_eq] at h
    exact (h.2.elim (fun e => by rw [e]) (ih g)).trans (wf.tries h.1)

/-- The tool looks at everything that is done, for whatever item. -/
theorem possible_out (wf : WfPlan t) (hd : Done (writtenOut t count) w done) (cs : CanStart (writtenOut t count) w done f)
    (hf : (nodes t count)[f]? = some n) {k : Nat} (hk : (nodes t count)[k]? = some m) (hm : k ∈ done)
    (hc : at? t.steps m.1 (·.changes) = true) : m.1 ∈ possibleIn t n.1 := by
  obtain ⟨q, nk⟩ := nodeAt hk
  obtain ⟨r, nf⟩ := nodeAt hf
  have ⟨rk, ok⟩ := works_iff.mp (hd.works k hm)
  have ⟨rf, _⟩ := works_iff.mp cs.works
  unfold possibleIn
  rw [List.mem_filter, List.mem_range, Bool.and_eq_true]
  refine ⟨nk.valid.1, hc, ?_⟩
  by_cases same : (t.inLoop m.1 && t.together m.1 n.1) = true
  · simp [same]
  · rw [Bool.or_eq_true]
    refine .inr ?_
    have ne : m.1 ≠ n.1 := by
      intro e
      have hl : q.loop = none := by
        by_cases h : q.loop = none
        · exact h
        · exact absurd (by rw [(inLoop_iff nk).mpr h, e]; simp [Plan.together]) same
      have hr : r.loop = none := by rw [← loop_of nf.step, ← e, loop_of nk.step, hl]
      have : m = n := Prod.ext e (by rw [nk.outside hl, nf.outside hr])
      subst this
      exact cs.new (node_unique wf hk hf ▸ hm)
    have apart : t.together m.1 n.1 = false := by
      rw [← Bool.not_eq_true]; intro h
      by_cases hl : t.inLoop m.1 = true
      · exact same (by rw [hl, h]; rfl)
      · simp [Plan.together, ne, hl] at h
    have h1 : before t.steps n.1 m.1 = false := by
      rw [← Bool.not_eq_true]; intro h
      exact cs.new (hd.waits k hm (before_out wf hf hk h (apart_symm apart)) cs.works)
    have h2 : isReplacedBy t.steps m.1 n.1 = false := by
      rw [← Bool.not_eq_true]; intro h
      have hl := replaced_loop wf _ _ h
      have out : t.inLoop m.1 = false := by
        rw [← Bool.not_eq_true]; intro h
        simp [Plan.together, h, hl] at apart
      have out' : t.inLoop n.1 = false := by unfold Plan.inLoop at out ⊢; rw [← hl]; exact out
      have em : m = seenFrom t 0 m.1 := (seen_iff nk).mpr fun h => absurd ((inLoop_iff nk).mpr h) (by simp [out])
      have en : n = seenFrom t 0 n.1 := (seen_iff nf).mpr fun h => absurd ((inLoop_iff nf).mpr h) (by simp [out'])
      have := not_replaced wf.steps (running_seen (count := count) (w := w) wf 0) (i := m.1) (f := n.1)
        ⟨k, em ▸ hk, rk⟩ (by
          rintro ⟨h, hh, oh⟩
          rw [← em] at hh
          rw [node_unique wf hh hk, ok] at oh; cases oh) ⟨f, en ▸ hf, rf⟩
      rw [this] at h; cases h
    have h3 : (both? t.steps m.1 n.1 Step.excludes && at? t.steps m.1 isShared) = false := by
      rw [← Bool.not_eq_true, Bool.and_eq_true]
      rintro ⟨he, hs⟩
      have out := no_exclusion rk rf
      rw [← Bool.not_eq_true] at out
      apply out
      have he := (both?_out nk nf).2.mp he
      refine (both?_out nk nf).1.mpr ?_
      obtain ⟨_, e, hs⟩ := at?_iff.mp hs
      rw [nk.inPlan] at e; cases e
      obtain ⟨c, hc, d, hd, same, ne⟩ := excludes_iff.mp he
      refine excludes_iff.mpr ⟨_, List.mem_map.mpr ⟨c, hc, rfl⟩, _, List.mem_map.mpr ⟨d, hd, rfl⟩, ?_, ne⟩
      have hs := Option.isNone_iff_eq_none.mp (List.all_eq_true.mp hs c hc)
      show ofItem _ c.fact = ofItem _ d.fact
      rw [← same, ofItem_none hs, ofItem_none hs]
    simp [ne, h1, h2, h3]

theorem view_out (wf : WfPlan t) (hd : Done (writtenOut t count) w done) (cs : CanStart (writtenOut t count) w done f)
    (hf : (nodes t count)[f]? = some n) (hn : ∀ k ∈ done, at? (writtenOut t count) k (·.isForGood) = false) (a : Nat) :
    View t.steps (possibleIn t n.1) (doneFrom t count done a) := by
  constructor
  · intro i h hc
    obtain ⟨k, hm, hk⟩ := doneFrom_iff.mp h
    exact possible_out wf hd cs hf hk hm hc
  · intro i h
    obtain ⟨k, hm, hk⟩ := doneFrom_iff.mp h
    obtain ⟨q, nk⟩ := nodeAt hk
    have := hn k hm
    rwa [at?_out nk forGood_forItem] at this

/-- As long as only steps outside use up a change, it does not matter from which item one looks. -/
theorem outside_same (wf : WfPlan t) {among : List Nat} {fails : Node → Bool} {a b : Nat}
    (va : View t.steps among (doneFrom t count done a)) (vb : View t.steps among (doneFrom t count done b)) :
    ∀ d i, t.length ≤ d + i → t.inLoop i = false → t.staysOutside d i = true →
      (expected t.steps among (doneFrom t count done a) (fun k => fails (seenFrom t a k)) i = true ↔
        expected t.steps among (doneFrom t count done b) (fun k => fails (seenFrom t b k)) i = true) := by
  have seen : ∀ {j}, t.inLoop j = false → seenFrom t a j = seenFrom t b j := fun h => by simp [seenFrom, h]
  have same : ∀ {j}, t.inLoop j = false → doneFrom t count done a j = doneFrom t count done b j :=
    fun h => by unfold doneFrom; rw [seen h]
  intro d
  induction d with
  | zero =>
    intro i hi _ _
    have none : ∀ D F, expected t.steps among D F i = false := by
      intro D F
      rw [← Bool.not_eq_true]; intro h
      have := at?_lt (expected_iff.mp h).2.1
      rw [steps_length] at this; omega
    rw [none, none]
  | succ d ih =>
    intro i hi ho hs
    rw [expected_follows wf.steps.toShape va, expected_follows wf.steps.toShape vb, same ho]
    refine and_congr_right fun _ => and_congr_right fun _ => forall_congr' fun k => ?_
    by_cases hu : usesUp t.steps k i = true
    · have lk := (both?_lt hu).1
      rw [steps_length] at lk
      have hs := List.all_eq_true.mp hs k (List.mem_range.mpr lk)
      simp only [hu, Bool.not_true, Bool.false_or, Bool.and_eq_true, Bool.not_eq_true'] at hs
      have := lt_of_usesUp wf.steps.toShape hu
      rw [same hs.1, ih k (by omega) hs.1 hs.2, seen hs.1]
    · simp [hu]

/-- `Plan.views` with all items. -/
def views (t : Plan) (count : Nat → Nat) (n : Node) : List Nat := t.views (itemsOf t count) n

/-- What the reader expects of a node: of one outside, whatever the item. -/
def expectedAt (t : Plan) (count : Nat → Nat) (among done : List Nat) (fails : Node → Bool) (n : Node) : Bool :=
  (views t count n).all fun a => expected t.steps among (doneFrom t count done a) (fun k => fails (seenFrom t a k)) n.1

theorem views_inside {n : Node} (h : t.inLoop n.1 = true) : views t count n = [n.2] := by simp [views, Plan.views, h]

/-- An item from which one looks at a step in a `For each` is one from which one looks at a step outside. -/
theorem view_outside {n : Node} {a : Nat} (h : t.inLoop n.1 = false) (ha : a = 0 ∨ ∃ m ∈ nodes t count, m.2 = a) :
    a ∈ views t count n := by
  simp only [views, Plan.views, itemsOf, h, Bool.false_eq_true, ite_false, List.mem_eraseDups, List.mem_cons, List.mem_map]
  exact ha

theorem views_known {n : Node} {a : Nat} (hn : n ∈ nodes t count) (ha : a ∈ views t count n) : a = 0 ∨ ∃ m ∈ nodes t count, m.2 = a := by
  unfold views Plan.views itemsOf at ha
  split at ha
  · exact .inr ⟨n, hn, (List.mem_singleton.mp ha).symm⟩
  · simpa using ha

theorem view_self {n : Node} (hn : n ∈ nodes t count) : n.2 ∈ views t count n := by
  by_cases h : t.inLoop n.1 = true
  · simp [views_inside h]
  · exact view_outside (by simpa using h) (.inr ⟨n, hn, rfl⟩)

/-- From each of them, the step is the node itself. -/
theorem view_seen {q : Planned} {k a : Nat} {n : Node} (nk : NodeAt t count k n q) (ha : a ∈ views t count n) : n = seenFrom t a n.1 := by
  refine (seen_iff nk).mpr fun hl => ?_
  rw [views_inside ((inLoop_iff nk).mpr hl), List.mem_singleton] at ha
  exact ha.symm

theorem follows_out (wf : WfPlan t) (hd : Done (writtenOut t count) w done) (cs : CanStart (writtenOut t count) w done f)
    (hf : (nodes t count)[f]? = some n) (hn : ∀ k ∈ done, at? (writtenOut t count) k (·.isForGood) = false)
    {fails : Nat → Bool} {failing : Node → Bool} (same : ∀ {k : Nat} {m : Node}, (nodes t count)[k]? = some m → failing m = fails k) :
    Follows (writtenOut t count) done fails fun k =>
      ((nodes t count)[k]?).any (expectedAt t count (possibleIn t n.1) done failing) := by
  have view := view_out wf hd cs hf hn
  have lt : ∀ k ∈ done, k < (nodes t count).length := fun k h =>
    written_length (t := t) (count := count) ▸ at?_lt (holds_of_runs (works_iff.mp (hd.works k h)).1)
  intro k
  dsimp only
  cases hk : (nodes t count)[k]? with
  | none =>
    simp only [Option.any_none, Bool.false_eq_true, false_iff]
    rintro ⟨h, _⟩
    have := List.getElem?_eq_getElem (lt k h)
    rw [hk] at this; cases this
  | some m =>
    obtain ⟨q, nk⟩ := nodeAt hk
    have here := List.mem_of_getElem? hk
    have self : ∀ {a}, a ∈ views t count m → m = seenFrom t a m.1 := fun h => view_seen nk h
    simp only [Option.any_some]
    unfold expectedAt
    rw [List.all_eq_true]
    rw [at?_out nk changes_forItem]
    refine Iff.trans (forall_congr' fun a => forall_congr' fun _ => expected_follows wf.steps.toShape (view a) m.1) ?_
    constructor
    · intro h
      have mine := h m.2 (view_self here)
      refine ⟨(done_node wf hk (self (view_self here))).mp mine.1, mine.2.1, ?_⟩
      intro j hj hu
      have hj' := List.getElem?_eq_getElem (lt j hj)
      generalize (nodes t count)[j]'(lt j hj) = g at hj'
      have ⟨h1, h2⟩ := (usesUp_out wf hj' hk).mp hu
      obtain ⟨_, ng⟩ := nodeAt hj'
      have there := List.mem_of_getElem? hj'
      -- from any item that is one for both
      have from_ : ∀ {a}, a ∈ views t count m → a ∈ views t count g → _ := fun {a} ha hb =>
        (h a ha).2.2 g.1 ((done_node wf hj' (view_seen ng hb)).mpr hj) h1
      have common : ∃ a, a ∈ views t count m ∧ a ∈ views t count g := by
        by_cases hm : t.inLoop m.1 = true
        · refine ⟨m.2, view_self here, ?_⟩
          by_cases hg : t.inLoop g.1 = true
          · have := congrArg Prod.snd (h2 hm)
            simp only [seenFrom, hg, ite_true] at this
            exact this ▸ view_self there
          · exact view_outside (by simpa using hg) (.inr ⟨m, here, rfl⟩)
        · exact ⟨g.2, view_outside (by simpa using hm) (.inr ⟨g, there, rfl⟩), view_self there⟩
      obtain ⟨c, hc, hc'⟩ := common
      have ⟨hb, he, hx⟩ := from_ hc hc'
      refine ⟨(givesBack_out wf hj' hk).mpr ⟨hb, h2⟩, ?_, by rw [← same hj', view_seen ng hc']; exact hx⟩
      rw [hj', Option.any_some, List.all_eq_true]
      intro a ha
      by_cases hg : t.inLoop g.1 = true
      · rw [views_inside hg, List.mem_singleton] at ha hc'
        rw [ha, ← hc']; exact he
      · have hg : t.inLoop g.1 = false := by simpa using hg
        by_cases hm : t.inLoop m.1 = true
        · exact (outside_same wf (view a) (view c) t.length g.1 (by omega) hg (wf.stays h1 hm hg)).mpr he
        · exact (from_ (view_outside (by simpa using hm) (views_known there ha)) ha).2.1
    · intro h a ha
      refine ⟨(done_node wf hk (self ha)).mpr h.1, h.2.1, ?_⟩
      intro j hj hu
      obtain ⟨g, hg, hh⟩ := doneFrom_iff.mp hj
      have concerns : t.inLoop m.1 = true → seenFrom t a j = seenFrom t m.2 (seenFrom t a j).1 := by
        intro hm
        rw [views_inside hm, List.mem_singleton] at ha
        rw [ha]; rfl
      have ⟨hb, he, hx⟩ := h.2.2 g hg ((usesUp_out wf hh hk).mpr ⟨hu, concerns⟩)
      rw [hh, Option.any_some, List.all_eq_true] at he
      refine ⟨((givesBack_out wf hh hk).mp hb).1, he a ?_, by rw [same hh]; exact hx⟩
      by_cases hl : t.inLoop j = true
      · rw [views_inside (by exact hl)]; simp [seenFrom, hl]
      · exact view_outside (by simpa [seenFrom] using hl) (views_known here ha)

/-! ## What is certain -/

theorem doneBy_out {q r : Planned} {h : Nat} (nh : NodeAt t count h m q) (nf : NodeAt t count f n r)
    (hw : both? t.steps m.1 n.1 Step.runsWith = true) (hb : before (writtenOut t count) h f = true)
    (hs : isShared q.step = true ∨ m.2 = n.2) : isDoneBy (writtenOut t count) h f = true := by
  unfold isDoneBy
  rw [Bool.and_eq_true]
  refine ⟨hb, (both?_out nh nf).1.mpr ?_⟩
  have hw := (both?_out nh nf).2.mp hw
  unfold Step.runsWith at hw ⊢
  simp only [Bool.and_eq_true, List.all_eq_true, List.contains_iff_mem, beq_iff_eq] at hw ⊢
  refine ⟨⟨by simp [Planned.forItem, hw.1.1], by simp [Planned.forItem, hw.1.2]⟩, fun x hx => ?_⟩
  obtain ⟨c, hc, rfl⟩ := List.mem_map.mp hx
  refine List.mem_map.mpr ⟨c, hw.2 c hc, ?_⟩
  rcases hs with hs | hs
  · have hs := Option.isNone_iff_eq_none.mp (List.all_eq_true.mp hs c hc)
    simp only [ofItem_none hs]
  · rw [hs]

theorem done_for_all (wf : WfPlan t) (cs : CanStart (writtenOut t count) w done f) (hf : (nodes t count)[f]? = some n)
    (hc : isDoneForAll t m.1 n.1 = true) {k : Nat} (hk : (nodes t count)[k]? = some m) : k ∈ done := by
  obtain ⟨q, nk⟩ := nodeAt hk
  obtain ⟨r, nf⟩ := nodeAt hf
  unfold isDoneForAll isDoneBy at hc
  simp only [Bool.and_eq_true, Bool.not_eq_true'] at hc
  obtain ⟨_, e, hs⟩ := at?_iff.mp hc.2
  rw [nk.inPlan] at e; cases e
  exact isDone_of_isDoneBy cs (doneBy_out nk nf hc.1.1.2 (before_out wf hk hf hc.1.1.1 hc.1.2) (.inl hs))

theorem done_for_sure (wf : WfPlan t) (cs : CanStart (writtenOut t count) w done f) (hf : (nodes t count)[f]? = some n) {i : Nat}
    (hc : isDoneForSure t i n.1 = true) : ∃ k a, k ∈ done ∧ (nodes t count)[k]? = some (i, a) := by
  obtain ⟨r, nf⟩ := nodeAt hf
  unfold isDoneForSure isDoneBy at hc
  simp only [Bool.and_eq_true, Bool.or_eq_true, Bool.not_eq_true'] at hc
  obtain ⟨⟨hb, hw⟩, hl⟩ := hc
  have hlt := lt_of_before wf _ _ _ hb
  have li := (both?_lt hw).1
  rw [steps_length] at li
  by_cases ho : t.inLoop i = true
  · have together := hl.resolve_left (by simp [ho])
    have he : t.loop i = t.loop n.1 := by
      simp only [Plan.together, Bool.or_eq_true, beq_iff_eq, Bool.and_eq_true] at together
      exact together.elim (fun e => by omega) And.right
    obtain ⟨k, hk⟩ := index_of (t := t) (count := count) (n := (i, n.2)) ⟨li, by
      have := nf.valid.2
      simp only [← he] at this ⊢
      exact this⟩
    obtain ⟨q, nk⟩ := nodeAt hk
    have hb' : before (writtenOut t count) k f = true := before_same wf _ i n.1 n.2 k f hb ho he hk hf _ (by
      have := (List.getElem?_eq_some_iff.mp nf.out).1
      omega)
    exact ⟨k, n.2, isDone_of_isDoneBy cs (doneBy_out nk nf hw hb' (.inr rfl)), hk⟩
  · have hn : t.loop i = none := by simpa [Plan.inLoop] using ho
    obtain ⟨k, hk⟩ := index_of (t := t) (count := count) (n := (i, 0)) ⟨li, by simp [hn]⟩
    obtain ⟨q, nk⟩ := nodeAt hk
    have apart : t.together i n.1 = false := by simp [Plan.together, ho]; omega
    refine ⟨k, 0, isDone_of_isDoneBy cs (doneBy_out nk nf hw (before_out wf hk hf hb apart) (.inl ?_)), hk⟩
    refine List.all_eq_true.mpr fun c hc => ?_
    have := ((wf.keeps nk.step).condition c hc).1
    rw [← loop_of nk.step, hn] at this
    simpa using this

end

theorem stays_less {t : Plan} : ∀ {n i}, t.staysOutside (n + 1) i = true → t.staysOutside n i = true := by
  intro n
  induction n with
  | zero => intro i _; rfl
  | succ n ih =>
    intro i h
    unfold Plan.staysOutside at h ⊢
    refine List.all_eq_true.mpr fun j hj => ?_
    have := List.all_eq_true.mp h j hj
    rw [Bool.or_eq_true, Bool.and_eq_true] at this ⊢
    exact this.imp id fun h => ⟨h.1, ih h.2⟩

theorem stays_le {t : Plan} {n m i : Nat} (h : n ≤ m) (hs : t.staysOutside m i = true) : t.staysOutside n i = true := by
  induction h with
  | refl => exact hs
  | step _ ih => exact ih (stays_less hs)

theorem on_way {p : Process} {among : List Nat} : ∀ d i, ∀ way ∈ removals.go p among d i, ∀ k ∈ way, k < p.length := by
  intro d
  induction d with
  | zero => intro i way h; simp [removals.go] at h
  | succ d ih =>
    intro i way hw k hk
    unfold removals.go at hw
    obtain ⟨j, hj, hw⟩ := List.mem_flatMap.mp hw
    have hu := (List.mem_filter.mp hj).2
    rw [Bool.and_eq_true] at hu
    have lj := (both?_lt hu.1).1
    split at hw
    · obtain ⟨rest, hr, rfl⟩ := List.mem_map.mp hw
      exact (List.mem_cons.mp hk).elim (fun e => e ▸ lj) (ih j rest hr k)
    · rw [List.mem_singleton.mp hw, List.mem_singleton] at hk
      exact hk ▸ lj

/-- What can be on a way from a step in a `For each` is there for the same item. -/
theorem ways_valid {t : Plan} {count : Nat → Nat} (wf : WfPlan t) {among : List Nat} {a : Nat} :
    ∀ d i, d ≤ t.length → (∀ l, t.loop i = some l → 1 ≤ a ∧ a ≤ count l.list) → (t.inLoop i = false → t.staysOutside d i = true) →
      ∀ way ∈ removals.go t.steps among d i, ∀ k ∈ way, ∀ l, t.loop k = some l → 1 ≤ a ∧ a ≤ count l.list := by
  intro d
  induction d with
  | zero => intro i _ _ _ way h; simp [removals.go] at h
  | succ d ih =>
    intro i hd hi ho way hw k hk
    unfold removals.go at hw
    obtain ⟨j, hj, hw⟩ := List.mem_flatMap.mp hw
    have hu : usesUp t.steps j i = true := by
      have := (List.mem_filter.mp hj).2
      simp only [Bool.and_eq_true] at this
      exact this.1
    have up : t.inLoop i = false → t.inLoop j = false ∧ t.staysOutside d j = true := by
      intro h
      have lj := (both?_lt hu).1
      rw [steps_length] at lj
      have := List.all_eq_true.mp (ho h) j (List.mem_range.mpr lj)
      simpa [hu] using this
    have valid : ∀ l, t.loop j = some l → 1 ≤ a ∧ a ≤ count l.list := by
      intro l hl
      have inside : t.inLoop i = true := by
        rw [← Bool.not_eq_false]; intro h
        have := (up h).1
        simp [Plan.inLoop, hl] at this
      obtain ⟨s, s', x, hs, hs', hx, hx'⟩ := usesUp_iff.mp hu
      obtain ⟨q, hq, rfl⟩ := steps_get.mp hs
      obtain ⟨r, hr, rfl⟩ := steps_get.mp hs'
      rw [loop_of hq] at hl
      have h1 := (wf.keeps hq).replaces (by simp [hl]) x hx
      rw [(wf.keeps hr).gives (by rw [← loop_of hr]; exact Option.isSome_iff_ne_none.mp inside) x hx'.1, hl, Option.map_some] at h1
      obtain ⟨l', hl', e⟩ := Option.map_eq_some_iff.mp h1
      exact e ▸ hi l' ((loop_of hr).trans hl')
    split at hw
    · obtain ⟨rest, hr, rfl⟩ := List.mem_map.mp hw
      rcases List.mem_cons.mp hk with rfl | hk
      · exact valid
      · refine ih j (by omega) valid (fun h => ?_) rest hr k hk
        by_cases inside : t.inLoop i = true
        · exact stays_le (by omega) (wf.stays hu inside h)
        · exact (up (by simpa using inside)).2
    · simp only [List.mem_singleton] at hw
      subst hw
      simp only [List.mem_singleton] at hk
      subst hk
      exact valid

theorem map_node {ns : List Node} {node : Nat → Node} {T : Node → Bool} (h : ∀ {k : Nat} {n : Node}, ns[k]? = some n → node k = n) :
    ((List.range ns.length).reverse.filter fun k => ns[k]?.any T).map node = ns.reverse.filter T := by
  have all : (List.range ns.length).map node = ns := by
    apply List.ext_getElem?
    intro k
    rw [List.getElem?_map]
    by_cases hk : k < ns.length
    · rw [List.getElem?_range hk, List.getElem?_eq_getElem hk, Option.map_some, h (List.getElem?_eq_getElem hk)]
    · rw [List.getElem?_eq_none (by simpa using hk), List.getElem?_eq_none (by omega)]; rfl
  have : (List.range ns.length).reverse.filter (fun k => ns[k]?.any T) = (List.range ns.length).reverse.filter (T ∘ node) := by
    apply List.filter_congr
    intro k hk
    have hk := List.mem_range.mp (List.mem_reverse.mp hk)
    have := List.getElem?_eq_getElem hk
    rw [this, Function.comp, h this]; rfl
  rw [this, ← List.filter_map, List.map_reverse, all]

theorem plan_is_right : PlanIsRight := by
  intro t ht count w ended f fails p node hh hf hi failing hfail
  have wf := wfPlan_of ht
  have cs := canStart hf (by
    obtain ⟨s, hs, h⟩ := at?_iff.mp hi
    unfold handsOver at?
    simp [hs, beq_iff_eq.mp h])
  have hd := history_done hh
  have place := mem_inPlace (shape_out wf) hh
  generalize succeeded p w ended = done at cs hd place
  have lf : f < (nodes t count).length :=
    written_length (t := t) (count := count) ▸ at?_lt (holds_of_runs (works_iff.mp cs.works).1)
  have nodeOf : ∀ {k : Nat} {n : Node}, (nodes t count)[k]? = some n → node k = n := by
    intro k n h
    show ((nodes t count)[k]?).getD (0, 0) = n
    rw [h]; rfl
  have hfn : (nodes t count)[f]? = some (node f) := by
    have := List.getElem?_eq_getElem lf
    rw [nodeOf this]; exact this
  generalize node f = n at hfn
  have lt : ∀ k ∈ done, k < (nodes t count).length := fun k h =>
    written_length (t := t) (count := count) ▸ at?_lt (holds_of_runs (works_iff.mp (hd.works k h)).1)
  have same : ∀ {k : Nat} {m : Node}, (nodes t count)[k]? = some m → failing m = fails k := by
    intro k m h
    rw [← nodeOf h]
    exact hfail k (written_length (t := t) (count := count) ▸ (List.getElem?_eq_some_iff.mp h).1)
  -- the reader knows which nodes are done
  have knows : ∀ a i, (done.map node).contains (seenFrom t a i) = doneFrom t count done a i := by
    intro a i
    rw [Bool.eq_iff_iff, List.contains_iff_mem, List.mem_map, doneFrom_iff]
    refine exists_congr fun k => and_congr_right fun hk => ?_
    have := List.getElem?_eq_getElem (lt k hk)
    rw [nodeOf this, this, Option.some.injEq]
  have goodOut : ∀ {k : Nat} {m : Node}, (nodes t count)[k]? = some m →
      at? p k (·.isForGood) = at? t.steps m.1 (·.isForGood) := by
    intro k m h
    obtain ⟨q, nk⟩ := nodeAt h
    exact at?_out nk forGood_forItem
  have changes_of_good : ∀ {i}, at? t.steps i (·.isForGood) = true → at? t.steps i (·.changes) = true := by
    intro i h
    obtain ⟨s, hs, h⟩ := at?_iff.mp h
    refine at?_iff.mpr ⟨s, hs, ?_⟩
    unfold Step.isForGood at h
    unfold Step.changes
    rw [beq_iff_eq.mp h]; rfl
  show (deriveEach t n.1).readEach t count (done.map node) failing = (ending p done fails).read.map _
  by_cases hg : ∃ k ∈ done, at? p k (·.isForGood) = true
  · obtain ⟨k, hk, h⟩ := hg
    have e : ending p done fails = .recorded (inPlace p done) := by
      unfold ending
      rw [ite_eq_left (List.any_eq_true.mpr ⟨k, hk, h⟩)]
    have hlk := lt k hk
    have hkn := List.getElem?_eq_getElem hlk
    rw [goodOut hkn] at h
    have stop : (nodes t count)[k].1 ∈ (possibleIn t n.1).filter fun i => at? t.steps i (·.isForGood) :=
      List.mem_filter.mpr ⟨possible_out wf hd cs hfn hkn hk (changes_of_good h), h⟩
    rw [e]
    unfold deriveEach
    simp only
    split
    · rfl
    · unfold Told.readEach
      simp only
      rw [ite_eq_left (List.any_eq_true.mpr ⟨_, List.mem_map.mpr ⟨k, hk, nodeOf hkn⟩, by simpa using stop⟩)]
      rfl
  · have hn : ∀ k ∈ done, at? p k (·.isForGood) = false := by
      intro k hk
      rw [← Bool.not_eq_true]; exact fun h => hg ⟨k, hk, h⟩
    have notStop : ∀ {k : Nat} {m : Node}, k ∈ done → (nodes t count)[k]? = some m →
        m.1 ∉ (possibleIn t n.1).filter fun i => at? t.steps i (·.isForGood) := by
      intro k m hk hm h
      have := (List.mem_filter.mp h).2
      rw [← goodOut hm, hn k hk] at this; cases this
    have e : ending p done fails = .undone (undo p done fails p.length (inPlace p done) []) := by
      unfold ending
      rw [ite_eq_right]
      simpa using hn
    have follows := undo_follows (shape_out wf) (follows_out wf hd cs hfn hn same) p.length (inPlace p done) []
      (fun i _ => place_start (place i)) (nothing_back fun {j} h => by
        rw [show p.length = (nodes t count).length from written_length]
        cases hj : (nodes t count)[j]? with
        | none => rw [hj] at h; cases h
        | some _ => exact (List.getElem?_eq_some_iff.mp hj).1)
    have view := view_out wf hd cs hfn hn
    rw [e]
    unfold deriveEach
    simp only
    rw [ite_eq_right (by
      simp only [List.any_eq_true, not_exists, not_and]
      intro i hi h
      obtain ⟨k, a, hk, hka⟩ := done_for_sure wf cs hfn h
      exact notStop hk hka hi)]
    unfold Told.readEach
    simp only
    rw [ite_eq_right (by
      simp only [List.any_eq_true, List.contains_iff_mem, not_exists, not_and, List.mem_map]
      rintro m ⟨k, hk, rfl⟩ h
      have hkn := List.getElem?_eq_getElem (lt k hk)
      rw [nodeOf hkn] at h
      exact notStop hk hkn h)]
    show _ = some ((undo p done fails p.length (inPlace p done) []).order.map node,
      (undo p done fails p.length (inPlace p done) []).failed.map node)
    rw [follows.1, follows.2]
    have len : p.length = (nodes t count).length := written_length
    have orders : ∀ (g : Bool → Bool), ((List.range p.length).reverse.filter fun k =>
          ((nodes t count)[k]?).any (expectedAt t count (possibleIn t n.1) done failing) && g (fails k)).map node =
        (nodes t count).reverse.filter fun m => expectedAt t count (possibleIn t n.1) done failing m && g (failing m) := by
      intro g
      rw [len, ← map_node (node := node) nodeOf]
      congr 1
      apply List.filter_congr
      intro k hk
      have := List.getElem?_eq_getElem (List.mem_range.mp (List.mem_reverse.mp hk))
      rw [this, Option.any_some, Option.any_some, same this]
    have undone := orders (! ·)
    have failed := orders id
    simp only [id] at failed
    rw [undone, failed]
    -- one line of the text, read for one item, or for all when the step stands outside
    have line : ∀ m ∈ (nodes t count).reverse, ((((possibleIn t n.1).reverse.filterMap fun i =>
          if ((possibleIn t n.1).filter fun i => at? t.steps i (·.isForGood)).contains i ||
              ((removals t.steps (possibleIn t n.1) i).map (·.filter fun k => !isUnsaid t i k n.1)).contains [] then none
          else some { step := i, certain := isDoneForAll t i n.1,
                      goneWith := (removals t.steps (possibleIn t n.1) i).map (·.filter fun k => !isUnsaid t i k n.1),
                      backWith := returns t.steps (possibleIn t n.1) i } : List Reversal)).any fun r =>
            r.step == m.1 && (views t count m).all (r.holds t (done.map node) failing ·)) =
        expectedAt t count (possibleIn t n.1) done failing m := by
      intro m hm
      have here := List.mem_reverse.mp hm
      obtain ⟨k, hk⟩ := List.getElem?_of_mem here
      obtain ⟨q, nk⟩ := nodeAt hk
      have inside : ∀ {a}, a ∈ views t count m → ∀ l, t.loop m.1 = some l → 1 ≤ a ∧ a ≤ count l.list := by
        intro a ha l h
        rw [views_inside (by simp [Plan.inLoop, h]), List.mem_singleton] at ha
        exact ha ▸ nk.inside l ((loop_of nk.step).symm.trans h)
      have sure : ∀ a j, j < t.length → isDoneForAll t j n.1 = true → (∀ l, t.loop j = some l → 1 ≤ a ∧ a ≤ count l.list) →
          doneFrom t count done a j = true := by
        intro a j hj h hv
        obtain ⟨g, hg⟩ := index_of (t := t) (count := count) (n := seenFrom t a j) ⟨hj, by
          unfold seenFrom Plan.inLoop
          cases hl : t.loop j with
          | none => simp
          | some l => simpa using hv l hl⟩
        exact doneFrom_iff.mpr ⟨g, done_for_all wf cs hfn h hg, hg⟩
      -- leaving out what is certainly done changes nothing
      have ways : ∀ {a}, a ∈ views t count m →
          ((removals t.steps (possibleIn t n.1) m.1).map (·.filter fun k => !isUnsaid t m.1 k n.1)).any
            (·.all (doneFrom t count done a)) =
          (removals t.steps (possibleIn t n.1) m.1).any (·.all (doneFrom t count done a)) := by
        intro a ha
        rw [List.any_map, Bool.eq_iff_iff, List.any_eq_true, List.any_eq_true]
        refine exists_congr fun way => and_congr_right fun hw => ?_
        simp only [Function.comp, List.all_eq_true, List.mem_filter]
        constructor
        · intro h j hj
          by_cases hb : isUnsaid t m.1 j n.1 = true
          · unfold isUnsaid at hb
            rw [Bool.and_eq_true, Bool.or_eq_true] at hb
            refine sure a j (steps_length t ▸ on_way _ _ way hw j hj) hb.1 ?_
            by_cases hl : t.inLoop m.1 = true
            · exact ways_valid wf _ _ (by rw [steps_length]; omega) (inside ha) (by simp [hl]) way hw j hj
            · have := hb.2.resolve_left hl
              intro l h; simp [Plan.inLoop, h] at this
          · exact h j ⟨hj, by simpa using hb⟩
        · exact fun h j hj => h j hj.1
      rw [Bool.eq_iff_iff, List.any_eq_true]
      unfold expectedAt expected
      rw [List.all_eq_true]
      constructor
      · rintro ⟨r, hr, h⟩ a ha
        obtain ⟨i, hi, hr⟩ := List.mem_filterMap.mp hr
        split at hr
        · cases hr
        · cases hr
          rw [Bool.and_eq_true, beq_iff_eq, List.all_eq_true] at h
          obtain ⟨rfl, h⟩ := h
          have h := h a ha
          unfold Reversal.holds at h
          simp only [knows, ways ha] at h
          have hc := (List.mem_filter.mp (List.mem_reverse.mp hi)).2
          rw [Bool.and_eq_true] at hc
          rw [Bool.and_eq_true, Bool.and_eq_true, Bool.or_eq_true] at h
          have hD : doneFrom t count done a m.1 = true := h.1.1.elim (fun h => sure a m.1 nk.valid.1 h (inside ha)) id
          rw [Bool.and_eq_true, Bool.and_eq_true, Bool.and_eq_true]
          exact ⟨⟨⟨hD, hc.1⟩, h.1.2⟩, h.2⟩
      · intro h
        have mine := h m.2 (view_self here)
        rw [Bool.and_eq_true, Bool.and_eq_true, Bool.and_eq_true] at mine
        obtain ⟨⟨⟨hD, hc⟩, h1⟩, _⟩ := mine
        have hk' := (done_node wf hk (view_seen nk (view_self here))).mp hD
        have hs : ((possibleIn t n.1).filter fun i => at? t.steps i (·.isForGood)).contains m.1 = false := by
          rw [← Bool.not_eq_true]; intro h; exact notStop hk' hk (by simpa using h)
        have he : ((removals t.steps (possibleIn t n.1) m.1).map (·.filter fun k => !isUnsaid t m.1 k n.1)).contains [] = false := by
          rw [← Bool.not_eq_true]; intro h
          have : (removals t.steps (possibleIn t n.1) m.1).any (·.all (doneFrom t count done m.2)) = true := by
            rw [← ways (view_self here), List.any_eq_true]
            exact ⟨[], by simpa using h, rfl⟩
          rw [this] at h1; cases h1
        refine ⟨_, List.mem_filterMap.mpr ⟨m.1, List.mem_reverse.mpr (possible_out wf hd cs hfn hk hk' hc),
          by rw [hs, he]; rfl⟩, ?_⟩
        rw [Bool.and_eq_true, List.all_eq_true]
        refine ⟨beq_self_eq_true _, fun a ha => ?_⟩
        have h := h a ha
        rw [Bool.and_eq_true, Bool.and_eq_true, Bool.and_eq_true] at h
        unfold Reversal.holds
        simp only [knows, ways ha]
        rw [Bool.and_eq_true, Bool.and_eq_true, Bool.or_eq_true]
        exact ⟨⟨.inr h.1.1.1, h.1.2⟩, h.2⟩
    have line := List.filter_congr line
    unfold views at line
    rw [line, List.filter_filter, List.filter_filter]
    simp only [Bool.and_comm]

/-! ## No item stays behind -/

/-- When whatever uses up a change gives it back, and so on, it is undone. -/
theorem comes_back {t : Plan} {count : Nat → Nat} (wf : WfPlan t) {done : List Nat} {fails T : Nat → Bool}
    {sure : Nat → Bool} (never : ∀ {k : Nat} {n : Node}, (nodes t count)[k]? = some n → sure n.1 = true → fails k = false)
    (follows : Follows (writtenOut t count) done fails T) (hn : ∀ k ∈ done, at? (writtenOut t count) k (·.isForGood) = false) :
    ∀ d k n, t.length ≤ d + n.1 → (nodes t count)[k]? = some n → k ∈ done → at? t.steps n.1 (·.changes) = true →
      comesBack t.steps (fun _ => true) sure d n.1 = true → T k = true := by
  intro d
  induction d with
  | zero =>
    intro k n h hk
    have := (mem_nodes.mp (List.mem_of_getElem? hk)).1
    omega
  | succ d ih =>
    intro k n h hk hd hc hb
    obtain ⟨_, nk⟩ := nodeAt hk
    refine (follows k).mpr ⟨hd, by rw [at?_out nk changes_forItem]; exact hc, fun g hg hu => ?_⟩
    obtain ⟨m, hm⟩ : ∃ m, (nodes t count)[g]? = some m :=
      ⟨_, List.getElem?_eq_getElem (written_length (t := t) (count := count) ▸ (both?_lt hu).1)⟩
    obtain ⟨_, nm⟩ := nodeAt hm
    have ⟨h1, h2⟩ := (usesUp_out wf hm hk).mp hu
    have good : at? t.steps m.1 (·.isForGood) = false := by rw [← at?_out nm forGood_forItem]; exact hn g hg
    have := List.all_eq_true.mp hb m.1 (List.mem_range.mpr (both?_lt h1).1)
    simp only [h1, good, Bool.true_and, Bool.not_true, Bool.false_or, Bool.and_eq_true] at this
    refine ⟨(givesBack_out wf hm hk).mpr ⟨this.1.1, h2⟩, ih g m ?_ hm hg ?_ this.2, never hm this.1.2⟩
    · have := lt_of_usesUp wf.steps.toShape h1
      omega
    · obtain ⟨s, _, x, hs, _, hx, _⟩ := usesUp_iff.mp h1
      exact at?_iff.mpr ⟨s, hs, wf.steps.changes hs hx⟩

/-- The undo as a whole follows what `Follows` says. -/
theorem undone_follows {t : Plan} {count : Nat → Nat} {w : World} {ended : List Nat} {f : Nat} {fails : Nat → Bool}
    (ht : wellFormedPlan t = true) (hh : History (writtenOut t count) w ended)
    (hf : mayStart (writtenOut t count) w ended f = true) (hi : at? (writtenOut t count) f (·.instead == none) = true)
    {failing : Node → Bool} (same : ∀ {k : Nat} {m : Node}, (nodes t count)[k]? = some m → failing m = fails k)
    (hn : ∀ k ∈ succeeded (writtenOut t count) w ended, at? (writtenOut t count) k (·.isForGood) = false) :
    ∃ T, Follows (writtenOut t count) (succeeded (writtenOut t count) w ended) fails T ∧
      ∃ u, ending (writtenOut t count) (succeeded (writtenOut t count) w ended) fails = .undone u ∧
        ∀ {k : Nat} {n : Node}, (nodes t count)[k]? = some n → T k = true → fails k = false → k ∈ u.order := by
  have wf := wfPlan_of ht
  have cs := canStart hf (by
    obtain ⟨s, hs, h⟩ := at?_iff.mp hi
    unfold handsOver at?
    simp [hs, beq_iff_eq.mp h])
  have was := history_done hh
  have place := mem_inPlace (shape_out wf) hh
  generalize succeeded (writtenOut t count) w ended = done at cs was place hn ⊢
  have lf := written_length (t := t) (count := count) ▸ at?_lt (holds_of_runs (works_iff.mp cs.works).1)
  have follows := follows_out wf was cs (List.getElem?_eq_getElem lf) hn same
  refine ⟨_, follows, undo (writtenOut t count) done fails (writtenOut t count).length (inPlace (writtenOut t count) done) [], ?_, ?_⟩
  · unfold ending
    rw [ite_eq_right (by simpa using hn)]
  · intro k n hk hT hs
    rw [(undo_follows (shape_out wf) follows (writtenOut t count).length (inPlace (writtenOut t count) done) []
      (fun i _ => place_start (place i)) (nothing_back fun {j} h => by
        rw [show (writtenOut t count).length = (nodes t count).length from written_length]
        cases hj : (nodes t count)[j]? with
        | none => rw [hj] at h; cases h
        | some _ => exact (List.getElem?_eq_some_iff.mp hj).1)).1]
    refine List.mem_filter.mpr ⟨List.mem_reverse.mpr (List.mem_range.mpr (written_length ▸ (List.getElem?_eq_some_iff.mp hk).1)), ?_⟩
    rw [hT, hs]; rfl

/-- What a step used up is there again after the process failed: when undoing it cannot fail, and whatever uses up what it gave
gives that back, for sure too, and so on. So a specification that keeps to this for all that it was given leaves nothing of it
missing when it fails, and something else can be tried. -/
theorem failed_gives_back {t : Plan} {count : Nat → Nat} {w : World} {ended : List Nat} {f k : Nat} {n : Node}
    {fails : Nat → Bool} {failing : Node → Bool} {sure : Nat → Bool}
    (ht : wellFormedPlan t = true) (hh : History (writtenOut t count) w ended)
    (hf : mayStart (writtenOut t count) w ended f = true) (hi : at? (writtenOut t count) f (·.instead == none) = true)
    (same : ∀ {k : Nat} {m : Node}, (nodes t count)[k]? = some m → failing m = fails k)
    (never : ∀ {k : Nat} {n : Node}, (nodes t count)[k]? = some n → sure n.1 = true → fails k = false)
    (hk : (nodes t count)[k]? = some n) (hd : k ∈ succeeded (writtenOut t count) w ended) (hc : at? t.steps n.1 (·.changes) = true)
    (back : sure n.1 = true) (all : comesBack t.steps (fun _ => true) sure t.length n.1 = true)
    (hn : ∀ k ∈ succeeded (writtenOut t count) w ended, at? (writtenOut t count) k (·.isForGood) = false) :
    ∃ u, ending (writtenOut t count) (succeeded (writtenOut t count) w ended) fails = .undone u ∧ k ∈ u.order := by
  obtain ⟨T, follows, u, he, hu⟩ := undone_follows ht hh hf hi same hn
  exact ⟨u, he, hu hk (comes_back (wfPlan_of ht) never follows hn _ k n (by omega) hk hd hc all) (never hk back)⟩

/-- One change gave a whole list, and only steps in a `For each` used up items of it, in whatever number. Then the change is undone,
unless something was done that cannot be, or undoing something fails: so no item stays behind. -/
theorem no_item_stays_behind {t : Plan} {count : Nat → Nat} {w : World} {ended : List Nat} {f k : Nat} {n : Node}
    (ht : wellFormedPlan t = true) (whole : t.losesNoItem = true) (hh : History (writtenOut t count) w ended)
    (hf : mayStart (writtenOut t count) w ended f = true) (hi : at? (writtenOut t count) f (·.instead == none) = true)
    (hk : (nodes t count)[k]? = some n) (hd : k ∈ succeeded (writtenOut t count) w ended) (hc : at? t.steps n.1 (·.changes) = true)
    (outside : t.inLoop n.1 = false)
    (only : ∀ g ∈ succeeded (writtenOut t count) w ended, usesUp (writtenOut t count) g k = true →
      ∃ m, (nodes t count)[g]? = some m ∧ t.inLoop m.1 = true) :
    match ending (writtenOut t count) (succeeded (writtenOut t count) w ended) (fun _ => false) with
    | .undone u => k ∈ u.order
    | .recorded _ => True := by
  have wf := wfPlan_of ht
  by_cases hg : (succeeded (writtenOut t count) w ended).any (fun k => at? (writtenOut t count) k (·.isForGood)) = true
  · unfold ending
    rw [ite_eq_left hg]
    trivial
  · have hn : ∀ k ∈ succeeded (writtenOut t count) w ended, at? (writtenOut t count) k (·.isForGood) = false := by simpa using hg
    obtain ⟨T, follows, u, he, hu⟩ := undone_follows (fails := fun _ => false) (failing := fun _ => false) ht hh hf hi (fun _ => rfl) hn
    rw [he]
    refine hu hk ?_ rfl
    obtain ⟨_, nk⟩ := nodeAt hk
    refine (follows k).mpr ⟨hd, by rw [at?_out nk changes_forItem]; exact hc, fun g hg hu => ?_⟩
    obtain ⟨m, hm, inside⟩ := only g hg hu
    obtain ⟨_, nm⟩ := nodeAt hm
    have ⟨h1, h2⟩ := (usesUp_out wf hm hk).mp hu
    have notGood : ∀ {g : Nat} {m : Node}, g ∈ succeeded (writtenOut t count) w ended → (nodes t count)[g]? = some m → at? t.steps m.1 (·.isForGood) = false := by
      intro g m hg hm
      obtain ⟨_, nm⟩ := nodeAt hm
      rw [← at?_out nm forGood_forItem]; exact hn g hg
    have ⟨lm, ln⟩ := both?_lt h1
    rw [steps_length] at lm ln
    have := List.all_eq_true.mp (List.all_eq_true.mp whole n.1 (List.mem_range.mpr ln)) m.1 (List.mem_range.mpr lm)
    simp only [h1, outside, inside, hc, notGood hg hm, notGood hd hk, Bool.true_and, Bool.not_true, Bool.false_or, Bool.and_eq_true] at this
    refine ⟨(givesBack_out wf hm hk).mpr ⟨this.1, h2⟩, comes_back wf (sure := fun _ => true) (fun _ _ => rfl) follows hn _ g m (by omega) hm hg ?_ this.2, rfl⟩
    obtain ⟨s, _, x, hs, _, hx, _⟩ := usesUp_iff.mp h1
    exact at?_iff.mpr ⟨s, hs, wf.steps.changes hs hx⟩

end PS
