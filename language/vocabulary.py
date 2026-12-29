"""Generates the vocabulary parts of pspec.peg from vocabulary.tsv and checks every other copy against it.

python3 vocabulary.py          rewrite the generated regions, then check
python3 vocabulary.py --check  change nothing; exit 1 if a region is stale or a copy disagrees
"""
import pathlib, re, sys

HERE = pathlib.Path(__file__).resolve().parent
GRAMMAR, NOTE = HERE / "pspec.peg", HERE / "language.md"
PROSE = HERE / "corpus/prose-hazards.ps.md"
# Rule name in the grammar -> section row(s) of language.md that must show its keys.
NOTE_ROW = {"TriggerKey": "Trigger", "InputFact": "Input", "OnInvalidKey": "On invalid input", "OutputFact": "Output",
            "RuleKey": "Rules", "ContractKey": "Contract", "LeafKey": "Contract", "TransactionOf": "Contract",
            "TransactionInverse": "Contract", "GuarKey": "Adapter guarantees", "InvKey": "Invariants",
            "StepKey": "Steps", "UndoKey": "Undo", "OfferKey": "Offers", "DriverKey": "Change drivers"}


def read():
    rows = {k: [] for k in ("frontmatter", "kind", "section", "heading", "key", "form", "place", "word", "operator", "refused")}
    width = {"frontmatter": 2, "kind": 2, "section": 1, "heading": 2, "key": 3, "form": 3, "place": 5, "word": 1, "operator": 2,
             "refused": 2}
    for n, line in enumerate((HERE / "vocabulary.tsv").read_text().splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        kind, *cells = line.split("\t")
        if kind not in rows or len(cells) != width[kind]:
            sys.exit(f"vocabulary.tsv:{n}: not a row: {line!r}")
        rows[kind].append(tuple(cells))
    rows["word"] = [w for (line,) in rows["word"] for w in line.split()]
    for kind, items in rows.items():
        seen = [i[:2] if kind in ("key", "place") else i[0] if isinstance(i, tuple) else i for i in items]
        for i in set(seen):
            if seen.count(i) > 1:
                sys.exit(f"vocabulary.tsv: {kind} {i} is listed twice")
    return rows


def token(prefix, text):
    return prefix + "".join(w[0].upper() + w[1:] for w in text.split())


def choice(name, items):
    out, line = [], f"{name:<12} <- "
    for i, item in enumerate(items):
        piece = item if i == 0 else " / " + item
        if len(line) + len(piece) > 118:
            out.append(line)
            line, piece = " " * 14, "/ " + item
        line += piece
    return out + [line]


def line_start(name, text):
    return f"{name:<20} <- < '\\n' ([ \\t]* '\\n')* '{text}' >"


def regions(v):
    groups = {}
    for rule, key, value in v["key"]:
        groups.setdefault(rule, []).append((token("K", key), value))
    keys = []
    for rule, items in groups.items():
        keys += choice(rule, [("(" if i == 0 else "") + f"{k} {val}" + (") Para*" if i == len(items) - 1 else "")
                              for i, (k, val) in enumerate(items)])
    # A field may be called like a key of one word; only `fact` means itself wherever fields stand.
    keys += choice("FieldName", ["Item0 Name Colon"] + [token("K", k) for k in dict.fromkeys(k for _, k, _ in v["key"])
                                                       if " " not in k and k != "fact"])
    starts = [line_start(t, text.replace("_", " ")) for t, text in v["heading"]]
    starts += [line_start(token("Sec", s), "## " + s) for (s,) in v["section"]]
    starts += [line_start(token("K", k), f"- {k}:") for k in dict.fromkeys(k for _, k, _ in v["key"])]
    return {
        "keys": keys,
        "choices": choice("Kw", [token("Kw", w) for w in v["word"]]) + choice("Op", [t for t, _ in v["operator"]]),
        "line starts": starts,
        "words": [f"{token('Kw', w)} <- '{w}'" for w in v["word"]],
        "operators": [f"{t:<12} <- '{text}'" for t, text in v["operator"]],
    }


def splice(text, name, lines):
    begin, end = f"# vocabulary: {name}\n", f"# end: {name}\n"
    if text.count(begin) != 1 or text.count(end) != 1:
        sys.exit(f"{GRAMMAR.name}: region '{name}' must appear exactly once")
    head, rest = text.split(begin)
    return head + begin + "\n".join(lines) + "\n" + end + rest.split(end)[1]


def rules(text):
    out, name = {}, None
    for line in text.splitlines():
        if line.startswith(("#", "%")) or not line.strip():
            continue
        m = re.match(r"(\w+)\s*<-\s*(.*)", line)
        if m:
            name = m[1]
            if name in out:
                sys.exit(f"{GRAMMAR.name}: rule {name} is defined twice")
            out[name] = m[2]
        else:
            out[name] += " " + line.strip()
    return out


def names(body):
    return set(re.findall(r"[A-Z]\w*", re.sub(r"'(?:\\.|[^'\\])*'|\[(?:\\.|[^\]\\])*\]", " ", body)))


def check(v, grammar):
    bad = []
    defined = rules(grammar)
    used = set().union(*(names(b) for b in defined.values()))
    # Words are always reachable through Kw, so for them "used" means used by a rule other than the token lists.
    lists = {"Kw", "Op", "InlineTok", "CellTok", "ProseTok", "AnyTok"}
    beyond_lists = set().union(*(names(b) for n, b in defined.items() if n not in lists))
    for n in sorted(used - set(defined)):
        bad.append(f"grammar uses {n}, which nothing defines")
    vocabulary = {token("Sec", s) for (s,) in v["section"]} | {token("K", k) for _, k, _ in v["key"]} \
        | {t for t, _ in v["heading"]} | {token("Kw", w) for w in v["word"]} | {r for r, _, _ in v["key"]}
    for n in sorted(vocabulary - beyond_lists):
        bad.append(f"{n} is in the vocabulary and no grammar rule uses it")
    forms, values = {f for f, _, _ in v["form"]}, {val for _, _, val in v["key"]}
    for value in sorted(forms ^ values):
        bad.append(f"vocabulary.tsv: the value {value} has a key and no form, or a form and no key")
    placed = {rule for _, _, listed, _, _ in v["place"] for rule in listed.split()} - {"-"}
    for rule in sorted(placed ^ {rule for rule, _, _ in v["key"]}):
        bad.append(f"vocabulary.tsv: the keys of {rule} have no place, or a place names keys that do not exist")
    for s in sorted({s for s, *_ in v["place"]} - {"-"} ^ {s for (s,) in v["section"]}):
        bad.append(f"vocabulary.tsv: the section {s} has no place, or a place names a section that does not exist")
    # A token missing from the prose list ends commentary silently.
    tokens = grammar.split("# ---- in-line tokens\n")[1]
    reach, todo = set(), ["AnyTok"]
    while todo:
        n = todo.pop()
        if n not in reach:
            reach.add(n)
            todo += names(defined[n])
    for n in rules(tokens):
        if n not in reach:
            bad.append(f"token {n} is missing from the prose token lists")
    prose = PROSE.read_text()
    listed = re.search(r"every keyword: (.*?), and every operator (.*)", prose)
    for w in v["word"]:
        if w not in listed[1].split():
            bad.append(f"{PROSE.name} does not try the word '{w}'")
    for _, text in v["operator"]:
        if text not in listed[2].split():
            bad.append(f"{PROSE.name} does not try the operator '{text}'")
    note = NOTE.read_text()
    table = {c[1].strip(): c[2] + c[3] for c in (re.split(r"(?<!\\)\|", l) for l in note.splitlines()) if len(c) == 5}
    for (s,) in v["section"]:
        if s not in table and f"`## {s}`" not in note:
            bad.append(f"language.md does not list the section '{s}'")
    for rule, key, _ in v["key"]:
        where = table.get(NOTE_ROW[rule], "") if rule in NOTE_ROW else note
        if not re.search(rf"(`|- ){re.escape(key)}(`|:)", where):
            bad.append(f"language.md does not show the key '{key}' ({rule})")
    for kind, section in v["kind"]:
        if f"| `{kind}` |" not in note:
            bad.append(f"language.md does not list the kind '{kind}'")
        if section != "-" and (section,) not in v["section"]:
            bad.append(f"vocabulary.tsv: the kind {kind} names the section {section}, which does not exist")
    for key, _ in v["frontmatter"]:
        if f"`{key}`" not in note:
            bad.append(f"language.md does not list the frontmatter key '{key}'")
    known = {}
    for rule, key, _ in v["key"]:
        known.setdefault(NOTE_ROW.get(rule), set()).add(key)
    for section in filter(None, known):
        for key in re.findall(r"`(?:- )?([a-z][a-z ]*)(?=:|`)", re.sub(r"\([^)]*\)", "", table.get(section, ""))):
            if key not in known[section] and key not in v["word"] and key not in ("field", "expr"):
                bad.append(f"language.md shows '{key}' under {section}, which is not in the vocabulary")
    return bad


def main():
    v = read()
    old = new = GRAMMAR.read_text()
    for name, lines in regions(v).items():
        new = splice(new, name, lines)
    bad = []
    if new != old:
        if "--check" in sys.argv:
            bad.append(f"{GRAMMAR.name} is stale; run python3 vocabulary.py")
        else:
            GRAMMAR.write_text(new)
            print(f"{GRAMMAR.name} rewritten")
    bad += check(v, new)
    print("\n".join(bad) if bad else "vocabulary: every copy agrees")
    sys.exit(1 if bad else 0)


main()
