import Try

/-! The comparison of `Try.lean`, for processes that are neither in a `For each` nor in a transaction. -/

open PS

def main (args : List String) : IO UInt32 := do
  let processes := (args.head?.bind String.toNat?).getD 10000
  let first := (args[1]?.bind String.toNat?).getD 0
  for (name, make) in [("likely", Try.process), ("wild", Try.wild)] do
    let (count, right) ← Try.run make derive first processes
    if !right then return 1
    IO.println s!"{processes} {name} processes, {count} failures: the reader is always told what is done"
  for p in [Try.takePlace, Try.giveBack, Try.sendOrPost] do
    if !wellFormed p || (Try.check derive p).2.isSome then
      IO.println s!"wrong for {repr p}"
      return 1
  for (name, wrong, p) in [("names one step of two", Try.deriveWrongly, Try.takePlace),
      ("forgets what stays gone", Try.deriveForgetful, Try.giveBack),
      ("does not say by which way", Try.deriveWithoutTheWay, Try.giveBack),
      ("forgets that a fallback may have run", Try.deriveTooSure, Try.sendOrPost)] do
    if (Try.check wrong p).2.isNone then
      IO.println s!"a derivation that {name} was not found out"
      return 1
  IO.println "four wrong derivations were found out, as they must be"
  return 0
