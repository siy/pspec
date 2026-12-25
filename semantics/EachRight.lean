import Right
import Each

/-!
# A reader is told what is done, also with `For each`

`plan_is_right`: for every well-formed plan, also with one `For each` in another, and lists of any length, what a reader takes from the
text, which names each step once, is what undoing does when the steps are written out for every item.

A step uses up only what belongs to its own item, so a change can be followed from one item alone, as `Right.lean` does it for a
flat process. That holds for each item, and the text says the same for all of them.
-/

namespace PS

/-! ## Lists from the start -/

section
variable [DecidableEq α]

theorem shared_take : ∀ {a b : List α} {d : Nat}, d ≤ shared a b → a.take d = b.take d
  | [], _, d, h => by simp [shared] at h; simp [h]
  | _ :: _, [], d, h => by simp [shared] at h; simp [h]
  | x :: a, y :: b, 0, _ => rfl
  | x :: a, y :: b, d + 1, h => by
    unfold shared at h
    split at h
    · rename_i e
      rw [e, List.take_succ_cons, List.take_succ_cons, shared_take (Nat.le_of_succ_le_succ h)]
    · omega

theorem le_shared : ∀ {a b : List α} {d : Nat}, d ≤ a.length → d ≤ b.length → a.take d = b.take d → d ≤ shared a b
  | _, _, 0, _, _, _ => Nat.zero_le _
  | [], _, d + 1, h, _, _ => by simp at h
  | _ :: _, [], d + 1, _, h, _ => by simp at h
  | x :: a, y :: b, d + 1, ha, hb, h => by
    rw [List.take_succ_cons, List.take_succ_cons, List.cons.injEq] at h
    unfold shared
    rw [ite_eq_left h.1]
    exact Nat.succ_le_succ (le_shared (Nat.le_of_succ_le_succ ha) (Nat.le_of_succ_le_succ hb) h.2)

theorem shared_le : ∀ {a b : List α}, shared a b ≤ a.length ∧ shared a b ≤ b.length
  | [], _ => by simp [shared]
  | _ :: _, [] => by simp [shared]
  | x :: a, y :: b => by
    unfold shared
    have := shared_le (a := a) (b := b)
    split <;> simp <;> omega

theorem shared_comm {a b : List α} : shared a b = shared b a :=
  Nat.le_antisymm (le_shared shared_le.2 shared_le.1 (shared_take (Nat.le_refl _)).symm)
    (le_shared shared_le.2 shared_le.1 (shared_take (Nat.le_refl _)).symm)

end

/-- One item is the other, or stands in it. -/
def Meets (a b : Items) : Prop := a <+: b ∨ b <+: a

theorem take_meets {a b : Items} (h : Meets a b) {d : Nat} (ha : d ≤ a.length) (hb : d ≤ b.length) : a.take d = b.take d := by
  rcases h with ⟨_, rfl⟩ | ⟨_, rfl⟩
  · exact (List.take_append_of_le_length ha).symm
  · exact List.take_append_of_le_length hb

theorem meets_of_prefix {a b c : Items} (ha : a <+: c) (hb : b <+: c) : Meets a b := List.prefix_or_prefix_of_prefix ha hb

/-! ## The items that there are -/

/-- An item of each list, and the lists have it. -/
def Fits : Count → List Nat → Items → Prop
  | _, [], [] => True
  | count, l :: lists, a :: items => (1 ≤ a ∧ a ≤ count [] l) ∧ Fits (count.within l a) lists items
  | _, _, _ => False

theorem fits_length : ∀ {count : Count} {lists : List Nat} {items : Items}, Fits count lists items → items.length = lists.length
  | _, [], [], _ => rfl
  | _, [], _ :: _, h => by simp [Fits] at h
  | _, _ :: _, [], h => by simp [Fits] at h
  | _, _ :: _, _ :: _, h => by simp [fits_length h.2]

theorem fits_take : ∀ {count : Count} {lists : List Nat} {items : Items} (d : Nat), Fits count lists items →
    Fits count (lists.take d) (items.take d)
  | _, _, _, 0, _ => by simp [Fits]
  | _, [], [], _ + 1, _ => by simp [Fits]
  | _, [], _ :: _, _, h => by simp [Fits] at h
  | _, _ :: _, [], _, h => by simp [Fits] at h
  | _, _ :: _, _ :: _, d + 1, h => ⟨h.1, fits_take d h.2⟩

theorem mem_itemsFor : ∀ {count : Count} {lists : List Nat} {items : Items}, items ∈ itemsFor count lists ↔ Fits count lists items
  | _, [], [] => by simp [itemsFor, Fits]
  | _, [], _ :: _ => by simp [itemsFor, Fits]
  | count, l :: lists, [] => by simp [itemsFor, Fits]
  | count, l :: lists, a :: items => by
    simp only [itemsFor, Fits, List.mem_flatMap, List.mem_range, List.mem_map, List.cons.injEq]
    constructor
    · rintro ⟨b, hb, _, h, rfl, rfl⟩
      exact ⟨⟨by omega, by omega⟩, mem_itemsFor.mp h⟩
    · rintro ⟨⟨h1, h2⟩, h⟩
      have e : a - 1 + 1 = a := by omega
      exact ⟨a - 1, by omega, items, mem_itemsFor.mpr (by rw [e]; exact h), e, rfl⟩

theorem itemsFor_nodup : ∀ {count : Count} {lists : List Nat}, (itemsFor count lists).Nodup
  | _, [] => by simp [itemsFor]
  | count, l :: lists => by
    unfold itemsFor List.Nodup
    rw [List.pairwise_flatMap]
    constructor
    · intro a _
      rw [List.pairwise_map]
      exact itemsFor_nodup.imp fun h e => h (List.cons.inj e).2
    · refine List.pairwise_lt_range.imp ?_
      intro a b hab x hx y hy e
      obtain ⟨_, _, rfl⟩ := List.mem_map.mp hx
      obtain ⟨_, _, rfl⟩ := List.mem_map.mp hy
      have := (List.cons.inj e).1
      omega

theorem mem_allOf : ∀ {count : Count} {own lists : List Nat} {items : Items}, own <+: lists → Fits count own items →
    items ∈ allOf count lists
  | _, [], [], [], _, _ => by simp [allOf]
  | _, [], _ :: _, [], _, _ => by simp [allOf]
  | _, [], _, _ :: _, _, h => by simp [Fits] at h
  | _, _ :: _, _, [], _, h => by simp [Fits] at h
  | _, _ :: _, [], _ :: _, h, _ => by simp at h
  | count, k :: own, l :: lists, a :: items, hp, h => by
    obtain ⟨rfl, hq⟩ := List.cons_prefix_cons.mp hp
    simp only [allOf, List.mem_cons, List.mem_flatMap, List.mem_range, List.mem_map]
    have e : a - 1 + 1 = a := by have := h.1; omega
    exact .inr ⟨a - 1, by have := h.1; omega, items, by rw [e]; exact mem_allOf hq h.2, by rw [e]⟩

/-- Of the items of a list, those are meant that stand in the item of the step. -/
theorem mem_meantBy : ∀ {count : Count} {own lists : List Nat} {items b : Items}, own <+: lists → Fits count own items →
    (b ∈ meantBy count own items lists ↔ items <+: b ∧ b ∈ allOf count lists)
  | _, [], _, [], _, _, _ => by simp [meantBy]
  | _, [], _, _ :: _, _, _, h => by simp [Fits] at h
  | _, _ :: _, _, [], _, _, h => by simp [Fits] at h
  | _, _ :: _, [], _ :: _, _, h, _ => by simp at h
  | count, k :: own, l :: lists, a :: items, b, hp, h => by
    obtain ⟨rfl, hq⟩ := List.cons_prefix_cons.mp hp
    have e : a - 1 + 1 = a := by have := h.1; omega
    simp only [meantBy, ite_true, allOf, List.mem_cons, List.mem_flatMap, List.mem_range, List.mem_map]
    constructor
    · rintro ⟨c, hc, rfl⟩
      have ⟨h1, h2⟩ := (mem_meantBy hq h.2).mp hc
      exact ⟨List.cons_prefix_cons.mpr ⟨rfl, h1⟩, .inr ⟨a - 1, by have := h.1; omega, c, by rw [e]; exact h2, by rw [e]⟩⟩
    · rintro ⟨h1, rfl | ⟨c, hc, d, hd, rfl⟩⟩
      · simp at h1
      · obtain ⟨rfl, h3⟩ := List.cons_prefix_cons.mp h1
        exact ⟨d, (mem_meantBy hq h.2).mpr ⟨h3, hd⟩, rfl⟩

/-! ## The rules of a plan, one at a time -/

theorem steps_get {t : Plan} {i : Nat} {s : Step} : t.steps[i]? = some s ↔ ∃ q, t[i]? = some q ∧ q.step = s := by
  simp [Plan.steps]

theorem loops_of {t : Plan} {i : Nat} {q : Planned} (h : t[i]? = some q) : t.loops i = q.loops := by
  simp [Plan.loops, h]

theorem lists_of {t : Plan} {i : Nat} {q : Planned} (h : t[i]? = some q) : t.lists i = q.lists := by
  simp [Plan.lists, Planned.lists, loops_of h]

theorem lists_length {t : Plan} {i : Nat} : (t.lists i).length = t.depth i := by simp [Plan.lists, Plan.depth]

/-- Everything a step says about facts of an item is about its own. -/
structure Keeps (q : Planned) : Prop where
  gives : ∀ x ∈ q.step.gives, q.lists <+: x.lists
  replaces : ∀ x ∈ q.step.replaces, q.lists <+: x.lists
  ends : ∀ x ∈ q.step.ends, x.lists = q.lists
  fallback : ∀ x, q.step.fallback = some x → x.lists = q.lists ∧ x.items = []
  instead : ∀ x, q.step.instead = some x → x.lists = q.lists ∧ x.items = []
  condition : ∀ c ∈ q.step.conditions, c.fact.lists <+: q.lists ∧ c.fact.items = []
  plain : ∀ x, x ∈ q.step.uses ∨ x ∈ q.step.gives ∨ x ∈ q.step.replaces ∨ x ∈ q.step.restores ∨ x ∈ q.step.ends ∨
    x ∈ q.step.waits → x.items = []

theorem keeps_of {q : Planned} (h : q.keepsToItsItem = true) : Keeps q := by
  unfold Planned.keepsToItsItem at h
  simp only [Bool.and_eq_true, List.all_eq_true, beq_iff_eq, List.isPrefixOf_iff_prefix, List.mem_append,
    Option.mem_toList, List.mem_map] at h
  obtain ⟨⟨⟨h1, h2⟩, h3⟩, h4⟩ := h
  exact {
    gives := fun x hx => h1 x (.inl hx)
    replaces := fun x hx => h1 x (.inr hx)
    ends := fun x hx => h2 x (.inl (.inl hx))
    fallback := fun x hx => ⟨h2 x (.inl (.inr hx)), h4 x (.inl (.inl (.inr hx)))⟩
    instead := fun x hx => ⟨h2 x (.inr hx), h4 x (.inl (.inr hx))⟩
    condition := fun c hc => ⟨h3 c hc, h4 _ (.inr ⟨c, hc, rfl⟩)⟩
    plain := fun x hx => h4 x (by
      rcases hx with h | h | h | h | h | h <;> simp [h]) }

structure WfPlan (t : Plan) : Prop where
  stays : ∀ {i j}, usesUp t.steps j i = true → t.depth j < t.depth i → t.goesNoDeeper t.length j = true
  steps : Wf t.steps
  keeps : ∀ {i : Nat} {q : Planned}, t[i]? = some q → Keeps q
  tries : ∀ {i j}, tries t.steps i j = true → t.loops i = t.loops j
  feeds : ∀ {i j}, feeds t.steps i j = true → i < j
  waits : ∀ {i j}, before t.steps i j = true → both? t.steps i j (fun r s => meet r.ends s.waits) = true
  between : ∀ {i j k}, i < k → k < j → j < t.length → t.sharedBy i j ≤ t.sharedBy i k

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
  constructor
  · intro i j hu hd
    have ⟨lj, li⟩ := both?_lt hu
    have := List.all_eq_true.mp (List.all_eq_true.mp h0 i (List.mem_range.mpr (len ▸ li))) j (List.mem_range.mpr (len ▸ lj))
    simpa [hu, Nat.not_le.mpr hd] using this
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
    have ⟨hi, hj⟩ := before_lt_length _ i j h
    have := pair (len ▸ hi) (len ▸ hj)
    simp only [Bool.and_eq_true, h, Bool.not_true, Bool.false_or] at this
    exact this.1.2
  · intro i j k hik hkj hj
    have := List.all_eq_true.mp (Bool.and_eq_true _ _ ▸ pair (by omega : i < t.length) hj).2 k (List.mem_range.mpr (by omega))
    simpa [hik, hkj] using this

theorem lt_of_before {t : Plan} (wf : WfPlan t) : ∀ n i j, before.go t.steps n i j = true → i < j := by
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

/-! ## The list of nodes -/

/-- The step is there for this item. -/
def Valid (t : Plan) (count : Count) (n : Node) : Prop := n.1 < t.length ∧ Fits count (t.lists n.1) n.2

section
variable {t : Plan} {count : Count}

theorem nodes_perm : (nodes t count).Perm ((List.range t.length).flatMap fun i => (itemsFor count (t.lists i)).map (i, ·)) :=
  List.mergeSort_perm _ _

theorem mem_nodes {n : Node} : n ∈ nodes t count ↔ Valid t count n := by
  rw [nodes_perm.mem_iff, List.mem_flatMap]
  unfold Valid
  constructor
  · rintro ⟨i, hi, h⟩
    obtain ⟨a, ha, rfl⟩ := List.mem_map.mp h
    exact ⟨List.mem_range.mp hi, mem_itemsFor.mp ha⟩
  · rintro ⟨hn, h⟩
    exact ⟨n.1, List.mem_range.mpr hn, List.mem_map.mpr ⟨n.2, mem_itemsFor.mpr h, rfl⟩⟩

theorem nodes_nodup : (nodes t count).Nodup := by
  rw [nodes_perm.nodup_iff]
  unfold List.Nodup
  rw [List.pairwise_flatMap]
  constructor
  · intro i _
    rw [List.pairwise_map]
    exact itemsFor_nodup.imp fun h e => h (congrArg Prod.snd e)
  · refine List.pairwise_lt_range.imp ?_
    intro i j hij x hx y hy e
    obtain ⟨_, _, rfl⟩ := List.mem_map.mp hx
    obtain ⟨_, _, rfl⟩ := List.mem_map.mp hy
    have := congrArg Prod.fst e
    simp only at this; omega

/-- From the start on, all stand in the same `For each`. -/
theorem start_spec (i d : Nat) : t.start i d ≤ i ∧ (d < t.depth i → d < t.sharedBy (t.start i d) i) ∧ ∀ k, k < t.start i d → ¬d < t.sharedBy k i := by
  unfold Plan.start
  cases h : (List.range i).find? fun j => d < t.sharedBy j i with
  | none =>
    refine ⟨Nat.le_refl _, fun h => ?_, fun k hk => ?_⟩
    · exact le_shared h h rfl
    · have := List.find?_eq_none.mp h k (List.mem_range.mpr hk)
      simpa using this
  | some j =>
    obtain ⟨hj, hi, hf⟩ := List.find?_range_eq_some.mp h
    refine ⟨Nat.le_of_lt (List.mem_range.mp hi), fun _ => by simpa using hj, fun k hk => by simpa using hf k hk⟩

theorem sharedBy_trans {i j k d : Nat} (h1 : d < t.sharedBy i j) (h2 : d < t.sharedBy j k) : d < t.sharedBy i k := by
  have l1 := shared_le (a := t.loops i) (b := t.loops j)
  have l2 := shared_le (a := t.loops j) (b := t.loops k)
  exact le_shared (by unfold Plan.sharedBy at h1; omega) (by unfold Plan.sharedBy at h2; omega) ((shared_take h1).trans (shared_take h2))

theorem sharedBy_comm {i j : Nat} : t.sharedBy i j = t.sharedBy j i := shared_comm

theorem start_same {i j d : Nat} (h : d < t.sharedBy i j) : t.start i d = t.start j d := by
  have li := shared_le (a := t.loops i) (b := t.loops j)
  have ⟨_, a1, a2⟩ := start_spec (t := t) i d
  have ⟨_, b1, b2⟩ := start_spec (t := t) j d
  have a1 := a1 (by unfold Plan.sharedBy at h; unfold Plan.depth; omega)
  have b1 := b1 (by unfold Plan.sharedBy at h; unfold Plan.depth; omega)
  rcases Nat.lt_trichotomy (t.start i d) (t.start j d) with l | l | l
  · exact absurd (sharedBy_trans a1 h) (b2 _ l)
  · exact l
  · exact absurd (sharedBy_trans b1 (sharedBy_comm ▸ h)) (a2 _ l)

/-- What stands later and not in the same `For each` stands behind the whole of it. -/
theorem lt_start (wf : WfPlan t) {i j d : Nat} (hij : i < j) (hj : j < t.length) (hd : ¬d < t.sharedBy i j) (hl : d < t.depth j) :
    i < t.start j d := by
  have ⟨le, h1, _⟩ := start_spec (t := t) j d
  have h1 := h1 hl
  rcases Nat.lt_trichotomy i (t.start j d) with l | l | l
  · exact l
  · exact absurd (l ▸ h1) hd
  · exact absurd (sharedBy_trans (sharedBy_comm ▸ Nat.lt_of_lt_of_le h1 (wf.between l hij hj)) h1) hd

theorem place_lt (wf : WfPlan t) {i j : Nat} (hij : i < j) (hj : j < t.length) : ∀ (a b : Items) (d : Nat), a.length + d = t.depth i →
    b.length + d = t.depth j → d ≤ t.sharedBy i j → a.take (t.sharedBy i j - d) = b.take (t.sharedBy i j - d) →
    t.place i d a < t.place j d b := by
  intro a
  induction a with
  | nil =>
    intro b d ha hb hd _
    have li := (shared_le (a := t.loops i) (b := t.loops j)).1
    cases b with
    | nil => exact List.cons_lt_cons_iff.mpr (.inl hij)
    | cons y b =>
      refine List.cons_lt_cons_iff.mpr (.inl (lt_start wf hij hj ?_ ?_))
      · unfold Plan.sharedBy; simp at ha; unfold Plan.depth at ha; omega
      · simp at hb; omega
  | cons x a ih =>
    intro b d ha hb hd he
    have lj := (shared_le (a := t.loops i) (b := t.loops j)).2
    have first := (start_spec (t := t) i d).1
    simp at ha
    by_cases h : d < t.sharedBy i j
    · cases b with
      | nil => simp at hb; unfold Plan.sharedBy at h; unfold Plan.depth at hb; omega
      | cons y b =>
        simp at hb
        obtain ⟨r, hr⟩ : ∃ r, t.sharedBy i j - d = r + 1 := ⟨t.sharedBy i j - d - 1, by omega⟩
        rw [hr, List.take_succ_cons, List.take_succ_cons, List.cons.injEq] at he
        refine List.cons_lt_cons_iff.mpr (.inr ⟨start_same h, List.cons_lt_cons_iff.mpr (.inr ⟨he.1, ?_⟩)⟩)
        exact ih b (d + 1) (by omega) (by omega) h (by rw [show t.sharedBy i j - (d + 1) = r by omega]; exact he.2)
    · cases b with
      | nil => exact List.cons_lt_cons_iff.mpr (.inl (by omega))
      | cons y b =>
        simp at hb
        exact List.cons_lt_cons_iff.mpr (.inl (Nat.lt_of_le_of_lt first (lt_start wf hij hj h (by omega))))

theorem nodes_ordered : (nodes t count).Pairwise fun m n => t.place m.1 0 m.2 ≤ t.place n.1 0 n.2 := by
  refine (List.pairwise_mergeSort (fun a b c h1 h2 => ?_) (fun a b => ?_) _).imp of_decide_eq_true
  · exact decide_eq_true (List.le_trans (of_decide_eq_true h1) (of_decide_eq_true h2))
  · rw [Bool.or_eq_true, decide_eq_true_eq, decide_eq_true_eq]
    exact List.le_total _ _

theorem node_unique {h k : Nat} {n : Node} (hh : (nodes t count)[h]? = some n) (hk : (nodes t count)[k]? = some n) : h = k := by
  have ord := List.pairwise_iff_getElem.mp (nodes_nodup (t := t) (count := count))
  obtain ⟨lh, eh⟩ := List.getElem?_eq_some_iff.mp hh
  obtain ⟨lk, ek⟩ := List.getElem?_eq_some_iff.mp hk
  rcases Nat.lt_trichotomy h k with h' | h' | h'
  · exact absurd (eh.trans ek.symm) (ord h k lh lk h')
  · exact h'
  · exact absurd (ek.trans eh.symm) (ord k h lk lh h')

theorem node_lt (wf : WfPlan t) {h k : Nat} {m n : Node} (hh : (nodes t count)[h]? = some m)
    (hk : (nodes t count)[k]? = some n) (hlt : m.1 < n.1) (same : m.2.take (t.sharedBy m.1 n.1) = n.2.take (t.sharedBy m.1 n.1)) : h < k := by
  have ord := List.pairwise_iff_getElem.mp (nodes_ordered (t := t) (count := count))
  have ⟨_, vm⟩ := mem_nodes.mp (List.mem_of_getElem? hh)
  have ⟨ln, vn⟩ := mem_nodes.mp (List.mem_of_getElem? hk)
  have lt := place_lt wf hlt ln m.2 n.2 0 (by rw [fits_length vm, lists_length]; rfl) (by rw [fits_length vn, lists_length]; rfl)
    (Nat.zero_le _) same
  obtain ⟨lh, eh⟩ := List.getElem?_eq_some_iff.mp hh
  obtain ⟨lk, ek⟩ := List.getElem?_eq_some_iff.mp hk
  rcases Nat.lt_trichotomy h k with h' | h' | h'
  · exact h'
  · subst h'; rw [eh] at ek; subst ek; omega
  · have := ord k h lk lh h'
    rw [eh, ek] at this
    exact absurd lt (List.not_lt.mpr this)

/-- A step of the written-out process, and what it was made from. -/
theorem written_get {k : Nat} {s : Step} : (writtenOut t count)[k]? = some s ↔
    ∃ n q, (nodes t count)[k]? = some n ∧ t[n.1]? = some q ∧ s = q.forItem t count n.2 := by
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

theorem fact_eq {x y : Fact} (n : x.name = y.name) (l : x.lists = y.lists) (i : x.items = y.items) : x = y := by
  cases x; cases y; simp_all

/-- Two facts of the plan that mean the same for some items are the same, and so are the items. -/
theorem ofItem_inj {a b : Items} {x y : Fact} (hx : x.items = []) (hy : y.items = []) (h : ofItem a x = ofItem b y) :
    x = y ∧ a.take x.lists.length = b.take x.lists.length := by
  have h1 : x.name = y.name := by have := congrArg Fact.name h; exact this
  have h2 : x.lists = y.lists := by have := congrArg Fact.lists h; exact this
  have h3 : a.take x.lists.length = b.take y.lists.length := by have := congrArg Fact.items h; exact this
  exact ⟨fact_eq h1 h2 (hx.trans hy.symm), by rw [h3, h2]⟩

/-- For which items a fact is meant. -/
theorem mem_meant {count : Count} {own : List Nat} {a b : Items} {x y : Fact} (hx : x.items = []) (hy : y.items = []) :
    { x with items := b } ∈ meant count own a y ↔ x = y ∧ b ∈ meantBy count own a y.lists := by
  unfold meant
  rw [List.mem_map]
  constructor
  · rintro ⟨c, hc, h⟩
    have h1 : y.name = x.name := by have := congrArg Fact.name h; exact this
    have h2 : y.lists = x.lists := by have := congrArg Fact.lists h; exact this
    have h3 : c = b := by have := congrArg Fact.items h; exact this
    exact ⟨fact_eq h1.symm h2.symm (hx.trans hy.symm), h3 ▸ hc⟩
  · rintro ⟨rfl, h⟩
    exact ⟨b, h, rfl⟩

/-- What a fact means for some item is a fact of some item. -/
theorem meant_form {count : Count} {own : List Nat} {a : Items} {x y : Fact} (h : x ∈ meant count own a y) :
    ∃ b, x = { y with items := b } := by
  obtain ⟨b, _, h⟩ := List.mem_map.mp h
  exact ⟨b, h.symm⟩

section
variable {t : Plan} {count : Count} {q r : Planned} {a b : Items}

/-- Two steps exclude each other for the items that concern each other when they do so in the plan. -/
theorem excludes_out (kq : Keeps q) (kr : Keeps r) (ha : a.length = q.lists.length) (hb : b.length = r.lists.length) (h : Meets a b) :
    (r.forItem t count b).excludes (q.forItem t count a) = r.step.excludes q.step := by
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
    have hq := (kq.condition c hc).1.length_le
    have hr := (kr.condition d hd).1.length_le
    show ofItem _ d.fact = ofItem _ c.fact
    rw [same] at hr ⊢
    unfold ofItem
    rw [take_meets h (by omega) (by omega)]

theorem changes_forItem : (q.forItem t count a).changes = q.step.changes := by
  unfold Planned.forItem Step.changes
  cases q.step.effect <;> rfl

theorem forGood_forItem : (q.forItem t count a).isForGood = q.step.isForGood := by
  unfold Planned.forItem Step.isForGood
  cases q.step.effect <;> rfl

theorem restores_forItem : (q.forItem t count a).restores = q.step.restores.flatMap (meant count q.lists a) := by
  unfold Planned.forItem Step.restores
  cases q.step.effect <;> rfl

/-- What a step uses up or gives back, met with what another one gives. -/
theorem meet_out {ys zs : List Fact} (hy : ∀ y ∈ ys, y.items = [] ∧ q.lists <+: y.lists) (hz : ∀ z ∈ zs, z.items = [] ∧ r.lists <+: z.lists)
    (ha : Fits count q.lists a) (hb : Fits count r.lists b) :
    meet (ys.flatMap (meant count q.lists a)) (zs.flatMap (meant count r.lists b)) = true ↔ meet ys zs = true ∧ Meets a b := by
  rw [meet_iff, meet_iff]
  constructor
  · rintro ⟨x, h1, h2⟩
    obtain ⟨y, my, h1⟩ := List.mem_flatMap.mp h1
    obtain ⟨z, mz, h2⟩ := List.mem_flatMap.mp h2
    obtain ⟨c, rfl⟩ := meant_form h2
    obtain ⟨e, h1⟩ := (mem_meant (hz z mz).1 (hy y my).1).mp h1
    obtain ⟨_, h2⟩ := (mem_meant (hz z mz).1 (hz z mz).1).mp h2
    subst e
    exact ⟨⟨z, my, mz⟩, meets_of_prefix ((mem_meantBy (hy z my).2 ha).mp h1).1 ((mem_meantBy (hz z mz).2 hb).mp h2).1⟩
  · rintro ⟨⟨x, my, mz⟩, h⟩
    have ⟨xi, hq⟩ := hy x my
    have hr := (hz x mz).2
    have here : ∀ c, a <+: c → b <+: c → c ∈ allOf count x.lists →
        ∃ x, x ∈ ys.flatMap (meant count q.lists a) ∧ x ∈ zs.flatMap (meant count r.lists b) := fun c h1 h2 h3 =>
      ⟨{ x with items := c }, List.mem_flatMap.mpr ⟨x, my, (mem_meant xi xi).mpr ⟨rfl, (mem_meantBy hq ha).mpr ⟨h1, h3⟩⟩⟩,
        List.mem_flatMap.mpr ⟨x, mz, (mem_meant xi xi).mpr ⟨rfl, (mem_meantBy hr hb).mpr ⟨h2, h3⟩⟩⟩⟩
    rcases h with h | h
    · exact here b h (List.prefix_refl _) (mem_allOf hr hb)
    · exact here a (List.prefix_refl _) h (mem_allOf hq ha)

end

section
variable {t : Plan} {count : Count} {h k : Nat} {m n : Node}

/-- A node, with its step. -/
structure NodeAt (t : Plan) (count : Count) (k : Nat) (n : Node) (q : Planned) : Prop where
  node : (nodes t count)[k]? = some n
  step : t[n.1]? = some q
  out : (writtenOut t count)[k]? = some (q.forItem t count n.2)
  valid : Valid t count n

theorem nodeAt (hk : (nodes t count)[k]? = some n) : ∃ q, NodeAt t count k n q := by
  have hv := mem_nodes.mp (List.mem_of_getElem? hk)
  have hq := List.getElem?_eq_getElem hv.1
  exact ⟨_, hk, hq, written_get.mpr ⟨n, _, hk, hq, rfl⟩, hv⟩

theorem NodeAt.fits {q : Planned} (nk : NodeAt t count k n q) : Fits count q.lists n.2 := lists_of nk.step ▸ nk.valid.2

theorem NodeAt.length {q : Planned} (nk : NodeAt t count k n q) : n.2.length = q.lists.length := fits_length nk.fits

theorem NodeAt.depth {q : Planned} (nk : NodeAt t count k n q) : n.2.length = t.depth n.1 :=
  (fits_length nk.valid.2).trans lists_length

theorem NodeAt.inPlan {q : Planned} (nk : NodeAt t count k n q) : t.steps[n.1]? = some q.step := steps_get.mpr ⟨q, nk.step, rfl⟩

theorem at?_out {q : Planned} (nk : NodeAt t count k n q) {f : Step → Bool} (hf : f (q.forItem t count n.2) = f q.step) :
    at? (writtenOut t count) k f = at? t.steps n.1 f := by
  unfold at?
  rw [nk.out, nk.inPlan]
  exact hf

theorem both?_out {q r : Planned} (nh : NodeAt t count h m q) (nk : NodeAt t count k n r) {f : Step → Step → Bool} :
    (both? (writtenOut t count) h k f = true ↔ f (q.forItem t count m.2) (r.forItem t count n.2) = true) ∧
      (both? t.steps m.1 n.1 f = true ↔ f q.step r.step = true) := by
  unfold both?
  rw [nh.out, nk.out, nh.inPlan, nk.inPlan]
  simp

theorem gives_plain {q : Planned} (kq : Keeps q) : ∀ z ∈ q.step.gives, z.items = [] ∧ q.lists <+: z.lists :=
  fun z hz => ⟨kq.plain z (.inr (.inl hz)), kq.gives z hz⟩

/-- A step uses up what is of its own item, or of one that this stands in, or that stands in this. -/
theorem usesUp_out (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n) :
    usesUp (writtenOut t count) h k = true ↔ usesUp t.steps m.1 n.1 = true ∧ Meets m.2 n.2 := by
  obtain ⟨q, nh⟩ := nodeAt hh
  obtain ⟨r, nk⟩ := nodeAt hk
  have kq := wf.keeps nh.step
  have kr := wf.keeps nk.step
  unfold usesUp
  rw [(both?_out nh nk).1, (both?_out nh nk).2, Bool.and_eq_true, Bool.and_eq_true]
  have met : meet (q.forItem t count m.2).replaces (r.forItem t count n.2).gives = true ↔ _ :=
    meet_out (fun y hy => ⟨kq.plain y (.inr (.inr (.inl hy))), kq.replaces y hy⟩) (gives_plain kr) nh.fits nk.fits
  rw [met]
  constructor
  · rintro ⟨⟨h1, h2⟩, h3⟩
    exact ⟨⟨h1, by rwa [excludes_out kq kr nh.length nk.length h2] at h3⟩, h2⟩
  · rintro ⟨⟨h1, h3⟩, h2⟩
    exact ⟨⟨h1, h2⟩, by rwa [excludes_out kq kr nh.length nk.length h2]⟩

theorem givesBack_out (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n) :
    givesBack (writtenOut t count) h k = true ↔ givesBack t.steps m.1 n.1 = true ∧ Meets m.2 n.2 := by
  have used := usesUp_out wf hh hk
  obtain ⟨q, nh⟩ := nodeAt hh
  obtain ⟨r, nk⟩ := nodeAt hk
  have kq := wf.keeps nh.step
  unfold givesBack
  rw [Bool.and_eq_true, Bool.and_eq_true, used, (both?_out nh nk).1, (both?_out nh nk).2, restores_forItem]
  have met := meet_out (count := count) (q := q) (r := r) (a := m.2) (b := n.2)
    (fun y hy => ⟨kq.plain y (.inr (.inr (.inr (.inl hy)))), kq.replaces y (wf.steps.restores nh.inPlan hy)⟩)
    (gives_plain (wf.keeps nk.step)) nh.fits nk.fits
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
        refine ⟨e, ?_⟩
        have h1 : m.2.length ≤ x.lists.length := by rw [xl, nh.length]; exact Nat.le_refl _
        have h2 : n.2.length ≤ x.lists.length := by rw [e, yl, nk.length]; exact Nat.le_refl _
        rwa [List.take_of_length_le h1, List.take_of_length_le h2] at i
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
    obtain ⟨_, rfl⟩ := meant_form h2
    obtain ⟨y', hy', h3⟩ := List.mem_flatMap.mp h3
    obtain ⟨z', hz', h4⟩ := List.mem_flatMap.mp h4
    obtain ⟨_, rfl⟩ := meant_form h4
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
    obtain ⟨m, _, hm, _, _⟩ := written_get.mp hs
    obtain ⟨n, _, hn, _, _⟩ := written_get.mp hs'
    obtain ⟨q, nh⟩ := nodeAt hm
    obtain ⟨r, nk⟩ := nodeAt hn
    cases nh.out.symm.trans hs
    cases nk.out.symm.trans hs'
    have kq := wf.keeps nh.step
    have kr := wf.keeps nk.step
    obtain ⟨z, hz, hx⟩ := List.mem_flatMap.mp hx
    obtain ⟨y, hy, hx'⟩ := List.mem_flatMap.mp hx'
    have ⟨zi, zl⟩ := gives_plain kq z hz
    obtain ⟨c, rfl⟩ := meant_form hx
    have i₀ := ((mem_meant zi zi).mp hx).2
    obtain ⟨rfl, i⟩ := (mem_meant zi (kr.plain y (.inr (.inr (.inl hy))))).mp hx'
    have met : Meets m.2 n.2 := meets_of_prefix ((mem_meantBy zl nh.fits).mp i₀).1 ((mem_meantBy (kr.replaces z hy) nk.fits).mp i).1
    rw [excludes_out kr kq nk.length nh.length met.symm] at hn'
    refine node_lt wf hm hn (wf.steps.order nh.inPlan nk.inPlan hz hy hn') (take_meets met ?_ ?_)
    · rw [nh.depth]; exact shared_le.1
    · rw [nk.depth]; exact shared_le.2

/-- Who waits for a step waits for it for every item, or for its own in a `For each` that both stand in. -/
theorem before_out (wf : WfPlan t) (hh : (nodes t count)[h]? = some m) (hk : (nodes t count)[k]? = some n)
    (hb : before t.steps m.1 n.1 = true) (same : m.2.take (t.sharedBy m.1 n.1) = n.2.take (t.sharedBy m.1 n.1)) :
    before (writtenOut t count) h k = true := by
  obtain ⟨q, nh⟩ := nodeAt hh
  obtain ⟨r, nk⟩ := nodeAt hk
  have kq := wf.keeps nh.step
  have hlt := lt_of_before wf _ _ _ hb
  obtain ⟨x, he, hw⟩ := meet_iff.mp ((both?_out nh nk).2.mp (wf.waits hb))
  have xi := kq.plain x (.inr (.inr (.inr (.inr (.inl he)))))
  have xl := kq.ends x he
  apply before_of_feeds
  unfold feeds
  rw [Bool.and_eq_true, Bool.or_eq_true]
  refine ⟨?_, .inl ((both?_out nh nk).1.mpr ?_)⟩
  · rw [bne_iff_ne]; rintro rfl
    rw [hh] at hk; cases hk
    omega
  · rw [Bool.or_eq_true]
    have loops : t.sharedBy m.1 n.1 = shared q.loops r.loops := by unfold Plan.sharedBy; rw [loops_of nh.step, loops_of nk.step]
    have lists : r.lists.take (shared q.loops r.loops) = q.lists.take (shared q.loops r.loops) := by
      unfold Planned.lists
      rw [← List.map_take, ← List.map_take, shared_take (Nat.le_refl _)]
    rw [loops] at same
    refine .inr (meet_iff.mpr ⟨ofItem m.2 x, List.mem_map.mpr ⟨x, he, rfl⟩, List.mem_flatMap.mpr ⟨x, hw, ?_⟩⟩)
    refine List.mem_flatMap.mpr ⟨q, List.mem_filter.mpr ⟨List.mem_of_getElem? nh.step, by simpa using he⟩, ?_⟩
    refine (mem_meant xi xi).mpr ⟨rfl, ?_⟩
    rw [xl, ← nh.length, List.take_length, lists, ← same]
    exact (mem_meantBy (List.take_prefix _ _) (fits_take _ nh.fits)).mpr ⟨List.take_prefix _ _, mem_allOf (List.prefix_refl _) nh.fits⟩

theorem index_of {n : Node} (h : Valid t count n) : ∃ k : Nat, (nodes t count)[k]? = some n :=
  List.getElem?_of_mem (mem_nodes.mpr h)

end

/-! ## Seen from one item -/

section
variable {t : Plan} {count : Count} {w : World} {ended done : List Nat} {f : Nat} {m n : Node}

/-- The step is there, seen from an item, and has the property in the written-out process. -/
def Seen (t : Plan) (count : Count) (a : Items) (such : Nat → Prop) (i : Nat) : Prop :=
  ∃ k : Nat, (nodes t count)[k]? = some (seenFrom t a i) ∧ such k

theorem seen_same_loops {i j : Nat} {a : Items} (h : t.loops i = t.loops j) : (seenFrom t a i).2 = (seenFrom t a j).2 := by
  unfold seenFrom Plan.depth
  rw [h]

/-- The steps seen from one item run as those of a flat process do. -/
theorem running_seen (wf : WfPlan t) (a : Items) :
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
    rwa [excludes_out (wf.keeps nk.step) (wf.keeps nh.step) nk.length nh.length (meets_of_prefix (List.take_prefix _ a) (List.take_prefix _ a))]
  · rintro i j ht ⟨k, hk, rk⟩
    have hl := wf.tries ht
    have vk := mem_nodes.mp (List.mem_of_getElem? hk)
    have li := (both?_lt ht).1
    rw [steps_length] at li
    have items := seen_same_loops (a := a) hl
    obtain ⟨h, hh⟩ := index_of (t := t) (count := count) (n := seenFrom t a i) ⟨li, by
      have := vk.2
      rw [← items] at this
      simpa only [seenFrom, Plan.lists, hl] using this⟩
    obtain ⟨g, lg, tg, og, rg⟩ := trier ((tries_out wf hh hk).mpr ⟨ht, items⟩) rk
    rw [written_length] at lg
    obtain ⟨tm, im⟩ := (tries_out wf (List.getElem?_eq_getElem lg) hk).mp tg
    have hm : (nodes t count)[g]? = some (seenFrom t a (nodes t count)[g].1) := by
      rw [List.getElem?_eq_getElem lg]
      congr 1
      exact Prod.ext rfl (im.trans (seen_same_loops (wf.tries tm)).symm)
    exact ⟨_, tm, ⟨g, hm, og⟩, ⟨g, hm, rg⟩⟩

/-- What is done, seen from item `a`. -/
def doneFrom (t : Plan) (count : Count) (done : List Nat) (a : Items) (i : Nat) : Bool :=
  done.any fun k => (nodes t count)[k]? == some (seenFrom t a i)

theorem doneFrom_iff {a : Items} {i : Nat} : doneFrom t count done a i = true ↔
    ∃ k, k ∈ done ∧ (nodes t count)[k]? = some (seenFrom t a i) := by
  simp [doneFrom]

theorem done_node {k : Nat} {a : Items} (hk : (nodes t count)[k]? = some n) (e : n = seenFrom t a n.1) :
    doneFrom t count done a n.1 = true ↔ k ∈ done := by
  rw [doneFrom_iff]
  constructor
  · rintro ⟨h, hd, hh⟩
    rw [← e] at hh
    exact node_unique hh hk ▸ hd
  · exact fun h => ⟨k, h, by rw [hk, ← e]⟩

theorem seen_whole {a : Items} (h : a.length ≤ t.depth n.1) (e : n.2 = a) : n = seenFrom t a n.1 :=
  Prod.ext rfl (by rw [e]; exact (List.take_of_length_le h).symm)

theorem replaced_loops (wf : WfPlan t) {i : Nat} : ∀ d j, isReplacedBy.go t.steps i d j = true → t.loops i = t.loops j := by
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
  by_cases same : 0 < t.sharedBy m.1 n.1
  · simp [same]
  · rw [Bool.or_eq_true]
    refine .inr ?_
    have none : t.sharedBy m.1 n.1 = 0 := by omega
    have alone : t.loops m.1 = t.loops n.1 → m.2 = [] ∧ n.2 = [] := by
      intro e
      have h0 : t.depth n.1 = 0 := by
        have := le_shared (a := t.loops m.1) (b := t.loops n.1) (d := t.depth n.1) (by rw [e]; exact Nat.le_refl _) (Nat.le_refl _) (by rw [e])
        unfold Plan.sharedBy at none; omega
      have h1 : t.depth m.1 = 0 := by unfold Plan.depth at h0 ⊢; rw [e]; exact h0
      exact ⟨List.eq_nil_of_length_eq_zero (nk.depth.trans h1), List.eq_nil_of_length_eq_zero (nf.depth.trans h0)⟩
    have ne : m.1 ≠ n.1 := by
      intro e
      have ⟨h1, h2⟩ := alone (by rw [e])
      have : m = n := Prod.ext e (h1.trans h2.symm)
      subst this
      exact cs.new (node_unique hk hf ▸ hm)
    have h1 : before t.steps n.1 m.1 = false := by
      rw [← Bool.not_eq_true]; intro h
      exact cs.new (hd.waits k hm (before_out wf hf hk h (by rw [sharedBy_comm, none]; rfl)) cs.works)
    have h2 : isReplacedBy t.steps m.1 n.1 = false := by
      rw [← Bool.not_eq_true]; intro h
      have ⟨e1, e2⟩ := alone (replaced_loops wf _ _ h)
      have em : m = seenFrom t [] m.1 := seen_whole (Nat.zero_le _) e1
      have en : n = seenFrom t [] n.1 := seen_whole (Nat.zero_le _) e2
      have := not_replaced wf.steps (running_seen (count := count) (w := w) wf []) (i := m.1) (f := n.1)
        ⟨k, em ▸ hk, rk⟩ (by
          rintro ⟨h, hh, oh⟩
          rw [← em] at hh
          rw [node_unique hh hk, ok] at oh; cases oh) ⟨f, en ▸ hf, rf⟩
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
      have hs := List.isEmpty_iff.mp (List.all_eq_true.mp hs c hc)
      show ofItem _ c.fact = ofItem _ d.fact
      rw [← same]
      simp [ofItem, hs]
    simp [ne, h1, h2, h3]

theorem view_out (wf : WfPlan t) (hd : Done (writtenOut t count) w done) (cs : CanStart (writtenOut t count) w done f)
    (hf : (nodes t count)[f]? = some n) (hn : ∀ k ∈ done, at? (writtenOut t count) k (·.isForGood) = false) (a : Items) :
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

/-- As long as only steps that stand no deeper use up a change, it does not matter from which item one looks further in. -/
theorem no_deeper_same (wf : WfPlan t) {among : List Nat} {fails : Node → Bool} {a b : Items}
    (va : View t.steps among (doneFrom t count done a)) (vb : View t.steps among (doneFrom t count done b)) :
    ∀ d i, t.length ≤ d + i → a.take (t.depth i) = b.take (t.depth i) → t.goesNoDeeper d i = true →
      (expected t.steps among (doneFrom t count done a) (fun k => fails (seenFrom t a k)) i = true ↔
        expected t.steps among (doneFrom t count done b) (fun k => fails (seenFrom t b k)) i = true) := by
  have seen : ∀ {j}, a.take (t.depth j) = b.take (t.depth j) → seenFrom t a j = seenFrom t b j := fun h => by unfold seenFrom; rw [h]
  have same : ∀ {j}, a.take (t.depth j) = b.take (t.depth j) → doneFrom t count done a j = doneFrom t count done b j :=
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
      simp only [hu, Bool.not_true, Bool.false_or, Bool.and_eq_true, decide_eq_true_eq] at hs
      have := lt_of_usesUp wf.steps.toShape hu
      have hk : a.take (t.depth k) = b.take (t.depth k) := by
        have := congrArg (List.take (t.depth k)) ho
        rwa [List.take_take, List.take_take, Nat.min_eq_left hs.1] at this
      rw [same hk, ih k (by omega) hk hs.2, seen hk]
    · simp [hu]

/-- What the reader expects of a node: whatever the items further in. -/
def expectedAt (t : Plan) (count : Count) (among done : List Nat) (fails : Node → Bool) (n : Node) : Bool :=
  (views (itemsOf t count) n).all fun a => expected t.steps among (doneFrom t count done a) (fun k => fails (seenFrom t a k)) n.1

theorem mem_views {a : Items} : a ∈ views (itemsOf t count) n ↔ (a = [] ∨ ∃ m ∈ nodes t count, m.2 = a) ∧ n.2 <+: a := by
  simp only [views, itemsOf, List.mem_filter, List.mem_eraseDups, List.mem_cons, List.mem_map, List.isPrefixOf_iff_prefix]

theorem view_self (hn : n ∈ nodes t count) : n.2 ∈ views (itemsOf t count) n :=
  mem_views.mpr ⟨.inr ⟨n, hn, rfl⟩, List.prefix_refl _⟩

/-- From each of them, the step is the node itself. -/
theorem view_seen {q : Planned} {k : Nat} {a : Items} (nk : NodeAt t count k n q) (ha : a ∈ views (itemsOf t count) n) : n = seenFrom t a n.1 :=
  Prod.ext rfl (by unfold seenFrom; rw [← nk.depth]; exact List.prefix_iff_eq_take.mp (mem_views.mp ha).2)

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
    have self : ∀ {a}, a ∈ views (itemsOf t count) m → m = seenFrom t a m.1 := fun h => view_seen nk h
    simp only [Option.any_some]
    unfold expectedAt
    rw [List.all_eq_true]
    rw [at?_out nk changes_forItem]
    refine Iff.trans (forall_congr' fun a => forall_congr' fun _ => expected_follows wf.steps.toShape (view a) m.1) ?_
    constructor
    · intro h
      have mine := h m.2 (view_self here)
      refine ⟨(done_node hk (self (view_self here))).mp mine.1, mine.2.1, ?_⟩
      intro j hj hu
      have hj' := List.getElem?_eq_getElem (lt j hj)
      generalize (nodes t count)[j]'(lt j hj) = g at hj'
      have ⟨h1, h2⟩ := (usesUp_out wf hj' hk).mp hu
      obtain ⟨_, ng⟩ := nodeAt hj'
      have there := List.mem_of_getElem? hj'
      have from_ : ∀ {a}, a ∈ views (itemsOf t count) m → a ∈ views (itemsOf t count) g → _ := fun {a} ha hb =>
        (h a ha).2.2 g.1 ((done_node hj' (view_seen ng hb)).mpr hj) h1
      -- an item from which one sees both; and what is expected of `g` from there holds from any item in `g`
      have ⟨hb, he, hx⟩ : givesBack t.steps g.1 m.1 = true ∧ expectedAt t count (possibleIn t n.1) done failing g = true ∧ failing g = false := by
        by_cases deeper : m.2 <+: g.2
        · have all : ∀ {a}, a ∈ views (itemsOf t count) g → a ∈ views (itemsOf t count) m := fun ha =>
            mem_views.mpr ⟨(mem_views.mp ha).1, deeper.trans (mem_views.mp ha).2⟩
          have own := view_self there
          have ⟨hb, _, hx⟩ := from_ (all own) own
          refine ⟨hb, List.all_eq_true.mpr fun a ha => (from_ (all ha) ha).2.1, ?_⟩
          have := view_seen ng own
          rw [this]; exact hx
        · have further : g.2 <+: m.2 := h2.resolve_right deeper
          have here' : m.2 ∈ views (itemsOf t count) g := mem_views.mpr ⟨.inr ⟨m, here, rfl⟩, further⟩
          have ⟨hb, he, hx⟩ := from_ (view_self here) here'
          refine ⟨hb, List.all_eq_true.mpr fun a ha => ?_, by have := view_seen ng here'; rw [this]; exact hx⟩
          have shorter : t.depth g.1 < t.depth m.1 := by
            rw [← nk.depth, ← ng.depth]
            refine Nat.lt_of_le_of_ne further.length_le fun e => deeper ?_
            rw [further.eq_of_length e]
            exact List.prefix_refl _
          refine (no_deeper_same wf (view a) (view m.2) t.length g.1 (by omega) ?_ (wf.stays h1 shorter)).mpr he
          exact (congrArg Prod.snd (view_seen ng ha)).symm.trans (congrArg Prod.snd (view_seen ng here'))
      exact ⟨(givesBack_out wf hj' hk).mpr ⟨hb, h2⟩, by rw [hj', Option.any_some]; exact he, by rw [← same hj']; exact hx⟩
    · intro h a ha
      refine ⟨(done_node hk (self ha)).mpr h.1, h.2.1, ?_⟩
      intro j hj hu
      obtain ⟨g, hg, hh⟩ := doneFrom_iff.mp hj
      have ⟨known, own⟩ := mem_views.mp ha
      have ⟨hb, he, hx⟩ := h.2.2 g hg ((usesUp_out wf hh hk).mpr ⟨hu, meets_of_prefix (List.take_prefix _ a) own⟩)
      rw [hh, Option.any_some] at he
      exact ⟨((givesBack_out wf hh hk).mp hb).1, List.all_eq_true.mp he a (mem_views.mpr ⟨known, List.take_prefix _ a⟩),
        by rw [same hh]; exact hx⟩

/-! ## What is certain -/

theorem doneBy_out (wf : WfPlan t) {q r : Planned} {h : Nat} (nh : NodeAt t count h m q) (nf : NodeAt t count f n r)
    (hw : both? t.steps m.1 n.1 Step.runsWith = true) (hb : before (writtenOut t count) h f = true)
    (hs : isShared q.step = true ∨ m.2 <+: n.2) : isDoneBy (writtenOut t count) h f = true := by
  unfold isDoneBy
  rw [Bool.and_eq_true]
  refine ⟨hb, (both?_out nh nf).1.mpr ?_⟩
  have hw := (both?_out nh nf).2.mp hw
  unfold Step.runsWith at hw ⊢
  simp only [Bool.and_eq_true, List.all_eq_true, List.contains_iff_mem, beq_iff_eq] at hw ⊢
  refine ⟨⟨by simp [Planned.forItem, hw.1.1], by simp [Planned.forItem, hw.1.2]⟩, fun x hx => ?_⟩
  obtain ⟨c, hc, rfl⟩ := List.mem_map.mp hx
  refine List.mem_map.mpr ⟨c, hw.2 c hc, ?_⟩
  have short := ((wf.keeps nh.step).condition c hc).1.length_le
  rcases hs with hs | hs
  · have hs := List.isEmpty_iff.mp (List.all_eq_true.mp hs c hc)
    simp [ofItem, hs]
  · unfold ofItem
    rw [take_meets (.inr hs) (by have := hs.length_le; have := nh.length; omega) (by rw [nh.length]; exact short)]

theorem done_for_all (wf : WfPlan t) (cs : CanStart (writtenOut t count) w done f) (hf : (nodes t count)[f]? = some n)
    (hc : isDoneForAll t m.1 n.1 = true) {k : Nat} (hk : (nodes t count)[k]? = some m) : k ∈ done := by
  obtain ⟨q, nk⟩ := nodeAt hk
  obtain ⟨r, nf⟩ := nodeAt hf
  unfold isDoneForAll isDoneBy at hc
  simp only [Bool.and_eq_true, Bool.not_eq_true'] at hc
  obtain ⟨_, e, hs⟩ := at?_iff.mp hc.2
  rw [nk.inPlan] at e; cases e
  have none : t.sharedBy m.1 n.1 = 0 := by
    have := hc.1.2
    simp only [Plan.together, Bool.or_eq_false_iff, decide_eq_false_iff_not] at this
    omega
  exact isDone_of_isDoneBy cs (doneBy_out wf nk nf hc.1.1.2 (before_out wf hk hf hc.1.1.1 (by rw [none]; rfl)) (.inl hs))

theorem done_for_sure (wf : WfPlan t) (cs : CanStart (writtenOut t count) w done f) (hf : (nodes t count)[f]? = some n) {i : Nat}
    (hc : isDoneForSure t i n.1 = true) : ∃ k a, k ∈ done ∧ (nodes t count)[k]? = some (i, a) := by
  obtain ⟨r, nf⟩ := nodeAt hf
  unfold isDoneForSure isDoneBy at hc
  simp only [Bool.and_eq_true, List.isPrefixOf_iff_prefix] at hc
  obtain ⟨⟨hb, hw⟩, hl⟩ := hc
  have li := (both?_lt hw).1
  rw [steps_length] at li
  have lists : t.lists i = (t.lists n.1).take (t.depth i) := by
    unfold Plan.lists Plan.depth
    rw [← List.map_take, ← List.prefix_iff_eq_take.mp hl]
  obtain ⟨k, hk⟩ := index_of (t := t) (count := count) (n := (i, n.2.take (t.depth i))) ⟨li, by
    show Fits count (t.lists i) _
    rw [lists]; exact fits_take _ nf.valid.2⟩
  obtain ⟨q, nk⟩ := nodeAt hk
  have own : n.2.take (t.depth i) <+: n.2 := List.take_prefix _ _
  exact ⟨k, _, isDone_of_isDoneBy cs (doneBy_out wf nk nf hw (before_out wf hk hf hb
    (take_meets (.inl own) (by rw [nk.depth]; exact shared_le.1) (by rw [nf.depth]; exact shared_le.2))) (.inr own)), hk⟩

end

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
    show ((nodes t count)[k]?).getD (0, []) = n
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
            r.step == m.1 && (views (itemsOf t count) m).all (r.holds t (done.map node) failing ·)) =
        expectedAt t count (possibleIn t n.1) done failing m := by
      intro m hm
      have here := List.mem_reverse.mp hm
      obtain ⟨k, hk⟩ := List.getElem?_of_mem here
      obtain ⟨q, nk⟩ := nodeAt hk
      have sure : ∀ {a j}, a ∈ views (itemsOf t count) m → j < t.length → isDoneForAll t j n.1 = true → t.lists j <+: t.lists m.1 →
          doneFrom t count done a j = true := by
        intro a j ha hj h hl
        obtain ⟨g, hg⟩ := index_of (t := t) (count := count) (n := seenFrom t a j) ⟨hj, by
          show Fits count (t.lists j) (a.take (t.depth j))
          have shorter := hl.length_le
          rw [lists_length, lists_length, ← nk.depth] at shorter
          have own := (mem_views.mp ha).2
          rw [take_meets (.inr own) (Nat.le_trans shorter own.length_le) shorter, List.prefix_iff_eq_take.mp hl, lists_length]
          exact fits_take _ nk.valid.2⟩
        exact doneFrom_iff.mpr ⟨g, done_for_all wf cs hfn h hg, hg⟩
      -- leaving out what is certainly done changes nothing
      have ways : ∀ {a}, a ∈ views (itemsOf t count) m →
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
            rw [Bool.and_eq_true, List.isPrefixOf_iff_prefix] at hb
            exact sure ha (steps_length t ▸ on_way _ _ way hw j hj) hb.1 hb.2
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
          have hD : doneFrom t count done a m.1 = true := h.1.1.elim (fun h => sure ha nk.valid.1 h (List.prefix_refl _)) id
          rw [Bool.and_eq_true, Bool.and_eq_true, Bool.and_eq_true]
          exact ⟨⟨⟨hD, hc.1⟩, h.1.2⟩, h.2⟩
      · intro h
        have mine := h m.2 (view_self here)
        rw [Bool.and_eq_true, Bool.and_eq_true, Bool.and_eq_true] at mine
        obtain ⟨⟨⟨hD, hc⟩, h1⟩, _⟩ := mine
        have hk' := (done_node hk (view_seen nk (view_self here))).mp hD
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
    rw [line, List.filter_filter, List.filter_filter]
    simp only [Bool.and_comm]

/-! ## No item stays behind -/

/-- When whatever uses up a change gives it back, and so on, it is undone. -/
theorem comes_back {t : Plan} {count : Count} (wf : WfPlan t) {done : List Nat} {fails T : Nat → Bool}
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
theorem undone_follows {t : Plan} {count : Count} {w : World} {ended : List Nat} {f : Nat} {fails : Nat → Bool}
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
theorem failed_gives_back {t : Plan} {count : Count} {w : World} {ended : List Nat} {f k : Nat} {n : Node}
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

/-- One change gave a whole list, and only steps in a `For each` further in used up items of it, in whatever number. Then the change is undone,
unless something was done that cannot be, or undoing something fails: so no item stays behind. -/
theorem no_item_stays_behind {t : Plan} {count : Count} {w : World} {ended : List Nat} {f k : Nat} {n : Node}
    (ht : wellFormedPlan t = true) (whole : t.losesNoItem = true) (hh : History (writtenOut t count) w ended)
    (hf : mayStart (writtenOut t count) w ended f = true) (hi : at? (writtenOut t count) f (·.instead == none) = true)
    (hk : (nodes t count)[k]? = some n) (hd : k ∈ succeeded (writtenOut t count) w ended) (hc : at? t.steps n.1 (·.changes) = true)
    (only : ∀ g ∈ succeeded (writtenOut t count) w ended, usesUp (writtenOut t count) g k = true →
      ∃ m, (nodes t count)[g]? = some m ∧ t.depth n.1 < t.depth m.1) :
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
    simp only [h1, decide_eq_false (Nat.not_le.mpr inside), hc, notGood hg hm, notGood hd hk, Bool.true_and, Bool.not_true, Bool.false_or, Bool.and_eq_true] at this
    refine ⟨(givesBack_out wf hm hk).mpr ⟨this.1, h2⟩, comes_back wf (sure := fun _ => true) (fun _ _ => rfl) follows hn _ g m (by omega) hm hg ?_ this.2, rfl⟩
    obtain ⟨s, _, x, hs, _, hx, _⟩ := usesUp_iff.mp h1
    exact at?_iff.mpr ⟨s, hs, wf.steps.changes hs hx⟩

end PS
