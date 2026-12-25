import EachRight
import Transactions

/-!
# Transactions in a `For each`

The calls of a transaction all stand in the same `For each`, or all outside. There is one transaction for each item then: a commit
behind the last call, in the same `For each`. So a plan with transactions is a plan like any other.

In a plan `waits` means all items. The commit waits only for the calls for its own item, so each call gives a fact that says it is
done, and the commit uses them all.
-/

namespace PS

structure PlannedCall where
  call : Called
  loop : Option Loop := none
deriving Repr

abbrev PlannedCalls := List PlannedCall

namespace PlannedCalls

def calls (p : PlannedCalls) : Calls := p.map (·.call)

/-- That the call at `i` is done, for the item. -/
def callDone (name : String) (loop : Option Loop) (i : Nat) : Fact := { name := s!"{name}/{i}", list := loop.map (·.list) }

def pending (p : PlannedCalls) (name : String) (i : Nat) (c : PlannedCall) : Planned :=
  let s := p.calls.pending name c.call.step
  { loop := c.loop, step := { s with gives := callDone name c.loop i :: s.gives } }

def commit (p : PlannedCalls) (name : String) (loop : Option Loop) : Planned :=
  let s := p.calls.commit name
  let all := (List.range p.length).filter fun i => (p[i]?).any (·.call.within == some name)
  { loop, step := { s with uses := s.uses ++ all.map (callDone name loop) } }

/-- The plan with a commit behind the last call of each transaction. `through` is that of `withWaits`. -/
def committed (p : PlannedCalls) (through : List (Nat × Fact) := []) : Plan :=
  withWaits (through := through) <| p.zipIdx.flatMap fun (c, i) => match c.call.within with
    | none => [{ step := c.call.step, loop := c.loop }]
    | some name => p.pending name i c ::
        if (p.drop (i + 1)).any (·.call.within == some name) then [] else [p.commit name c.loop]

/-- As `Calls.wellFormed`; and the calls of a transaction all stand in the same `For each`, or all outside. -/
def wellFormed (p : PlannedCalls) (through : List (Nat × Fact) := []) : Bool :=
  wellFormedPlan (p.committed through) && p.calls.usedUpInside && p.calls.usedUpOnce && p.all fun c => c.call.within.all fun name =>
    c.call.step.changes && !c.call.step.isForGood && c.call.step.fallback == none && c.call.step.instead == none
      && c.call.step.conditions == (p.calls.commit name).conditions
      && p.all fun d => d.call.within != some name || d.loop == c.loop

def accepted (p : PlannedCalls) (through : List (Nat × Fact) := []) : Bool :=
  p.wellFormed through && (p.committed through).losesNoItem

end PlannedCalls

/-- The reader is told what is done, for lists of any length, also with transactions in a `For each`. -/
theorem each_transactions_are_right {p : PlannedCalls} {through : List (Nat × Fact)} (hp : p.wellFormed through = true) :
    (p.committed through).IsRight := by
  unfold PlannedCalls.wellFormed at hp
  simp only [Bool.and_eq_true] at hp
  exact plan_is_right _ hp.1.1.1

/-- In a `For each`, a step comes after every step that gives it something for the same item. So a commit comes after each call for
its item; and as long as one of them that runs has not ended, nothing of the transaction for this item is undone, and nobody is
told of it. -/
theorem half_for_an_item_is_nothing {t : Plan} {count : Nat → Nat} {w : World} {ended : List Nat} {m c i j a : Nat}
    (ht : wellFormedPlan t = true) (hh : History (writtenOut t count) w ended) (hm : (nodes t count)[m]? = some (i, a))
    (hc : (nodes t count)[c]? = some (j, a)) (inside : t.inLoop i = true) (same : t.loop i = t.loop j)
    (fed : feeds t.steps i j = true) (runs : PS.runs (writtenOut t count) w m = true) (h : m ∉ ended) (fails : Nat → Bool) :
    match ending (writtenOut t count) (succeeded (writtenOut t count) w ended) fails with
    | .undone u => c ∉ u.order ∧ c ∉ u.failed
    | .recorded all => c ∉ all := by
  have first := feeds_same (wfPlan_of ht) hm hc inside same rfl fed
  exact not_told fails fun hd => h (before_ended hh (before_of_feeds first) (at?_lt (holds_of_runs runs)) runs (List.mem_filter.mp hd).1)

end PS
