"""gate.py: the lead's checks after a round of helpers, as one command (2026-11-09, for the second pass).

    gate.py snapshot               before the helpers start (the checkout clean): records the state in build/gate/
    gate.py batch NNN              a batch's functions as they are now (a helper's list; ones that match are skipped)
    gate.py self SRC [SRC ...]     a helper's own check of its files (quick, safe while others work)
    gate.py check                  after they finish: everything below; exit 0 when nothing failed
    gate.py check --commit         then commits what passed (headers, then one commit per improved function, then
                                   the results), each with the helper's model named; push is left to the caller
    gate.py check --commit --lead MESSAGE
                                   the lead's own change (a header and its users, docs): all of it as one commit
    gate.py swap SRC [SRC ...]     swap_check.py --reaching over replay-checked files whose code changed; a SAME is
                                   recorded, and `check` then accepts that file's change (until it or a header changes)
    gate.py restore-unfinished     puts back the src files of batches whose helper wrote no results (cut off), kept
                                   in build/gate/unfinished/
    gate.py propose NNN [--why TEXT]
                                   merges batch NNN's header proposal into include/ (build/pass2/NNN/proposal/
                                   include/*.h, whole headers; proposal/src/*.c, the files that match with them, over
                                   src/) and sets every verdict that changed (`scripts/verdict.py`); then `check`, and
                                   `check --commit --lead`

After a `check --commit` the snapshot is taken again from the check itself (no second run), when the tree is clean.
`check --commit` reuses the last `check`'s result when nothing changed since (the tree's fingerprint).

What `check` fails on (everything the round's README sections had the lead check by hand):
- a changed path outside src/*.c, include/*.h and research/matching-run/pass2/ (or a deleted or new src file); with
  --lead, Markdown files (README.md, HANDOFF.md, research/**.md) too;
- a replay-checked file (no `match_check.py` in it) whose built code changed (`linkhash.py`), unless `gate.py swap`
  found it SAME as it is now; or any BROKEN file;
- a file that matched and doesn't now, or a changed file further off than before (WORSE);
- a first line that says MATCH or NO MATCH wrongly, or, in a changed file, gives the wrong count or leaves the
  verdict's parenthesis open;
- a changed src file in a batch with no results file (its helper didn't finish: `restore-unfinished`), but not with
  --lead;
- a new two-name address or two-prototype function (`names_check.py`);
- added lines with Ghidra's FUN_/DAT_ names, "+r" in inline asm, or a declaration (extern or a prototype) in a .c
  file (one definition, in include/);
- new files at the filesystem root;
- HEAD moved since the snapshot by anything but Markdown. A change in the port's checkout is only warned of.
"""
import datetime
import glob
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
SNAP = os.path.join(REPO, "build", "gate")
PASS2 = os.path.join("research", "matching-run", "pass2")
PORT = os.environ.get("RLH_PORT") or os.path.normpath(os.path.join(REPO, "..", "run_like_hell_bevy"))
os.chdir(REPO)
sys.path.insert(0, os.path.join(REPO, "scripts"))
import verdict as verdict_tool   # noqa: E402  (scripts/verdict.py: the verdict's parser)

VERDICT = re.compile(r"^(src/\S+\.c): (\w+): (MATCH|NO MATCH|WRONG ADDRESS|BROKEN)(?: \((\d+) word)?")
BANNED = [(re.compile(r"\b(FUN|DAT|LAB|PTR)_[0-9a-fA-F]{5,}"), "a Ghidra name (FUN_/DAT_...): name the thing"),
          (re.compile(r'"\+r"'), '"+r" in inline asm (the brief: a separate "=&r" output)')]
DECL = re.compile(r"^(extern\b|(?!static\b|typedef\b|return\b|OWN\()[A-Za-z_][\w \t\*]*\b\w+\s*\([^;{]*\)\s*;)")
COAUTHOR = "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>"


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def verdict_files():
    return sorted(os.path.join("src", f) for f in os.listdir("src")
                  if f.endswith(".c") and "match_check.py" in open(os.path.join("src", f), errors="replace").read())


def match_all(files):
    """{(file, name): (verdict, words differ or None)} from match_check.py over files."""
    out = {}
    if not files:
        return out
    r = run([sys.executable, "scripts/match_check.py", "-j", "20"] + files)
    for line in r.stdout.splitlines() + r.stderr.splitlines():
        m = VERDICT.match(line)
        if m:
            f, n, v, w = m.groups()
            out[f + " " + n] = (v, int(w) if w and v == "NO MATCH" else None)   # MATCH's number is its length
        elif line.startswith("src/") and ": BROKEN" in line:
            out[line.split(":")[0] + " ?"] = ("BROKEN", None)
    if not out:   # no result at all: match_check itself failed (e.g. RLH_DATA not set)
        sys.exit("gate.py: match_check.py gave no results: " + (r.stderr or r.stdout).strip()[-300:])
    return out


def linkhash(path):
    run([sys.executable, "scripts/linkhash.py", path])
    return read_hashes(path)


def read_hashes(path):
    h = {}
    for line in open(path):
        f, rest = line.rstrip("\n").split(" ", 1)
        h[f] = rest
    return h


def root_files():
    return sorted(os.listdir("/"))


def port_state():
    if not os.path.isdir(PORT):
        return ""
    return run(["git", "-C", PORT, "rev-parse", "HEAD"]).stdout + run(["git", "-C", PORT, "status", "--porcelain"]).stdout


def head():
    return run(["git", "rev-parse", "HEAD"]).stdout.strip()


def first_line_claim(path):
    line = open(path, errors="replace").readline()
    if "match_check.py: MATCH" in line:
        return "MATCH", None
    m = re.search(r"NO MATCH, (\d+) word(?:s|\(s\))? differ", line)
    if m:
        return "NO MATCH", int(m.group(1))
    if "NO MATCH" in line:
        return "NO MATCH", None
    return "?", None


def unclosed(path):
    at = verdict_tool.find(open(path, errors="replace").read())
    return at is not None and at[1] is None


def clean():
    return not run(["git", "status", "--porcelain", "--", "src", "include", "research"]).stdout.strip()


def write_state(hd, match, names, hashes_from):
    os.makedirs(SNAP, exist_ok=True)
    if os.path.abspath(hashes_from) != os.path.abspath(os.path.join(SNAP, "linkhash.txt")):
        shutil.copyfile(hashes_from, os.path.join(SNAP, "linkhash.txt"))
    state = {"head": hd, "match": match, "names": names, "root": root_files(), "port": port_state()}
    json.dump(state, open(os.path.join(SNAP, "state.json"), "w"), indent=0)
    return state


def snapshot():
    if not clean():
        sys.exit("gate.py snapshot: commit or put away the changes first (git status)")
    os.makedirs(SNAP, exist_ok=True)
    print("linkhash (a few minutes)...", flush=True)
    h = linkhash(os.path.join(SNAP, "linkhash.txt"))
    print("match_check over every verdict file...", flush=True)
    m = match_all(verdict_files())
    names = run([sys.executable, os.path.join(HERE, "names_check.py")]).stdout
    state = write_state(head(), m, names, os.path.join(SNAP, "linkhash.txt"))
    broken = [f for f, v in h.items() if v.startswith("BROKEN")]
    print(f"snapshot at {state['head'][:7]}: {len(h)} files hashed ({len(broken)} broken), "
          f"{sum(v[0] == 'MATCH' for v in m.values())} of {len(m)} match")


def changed_paths():
    """[(status, path)] from git status, untracked included."""
    out = []
    for line in run(["git", "status", "--porcelain", "--untracked-files=all"]).stdout.splitlines():
        st, path = line[:2], line[3:]
        if " -> " in path:
            path = path.split(" -> ")[1]
        out.append((st.strip(), path))
    return out


def fingerprint():
    """The tree as the check sees it: HEAD, what git says changed, and the changed and new files' contents."""
    h = hashlib.sha256()
    h.update(head().encode())
    for st, p in changed_paths():
        if p.startswith("build/"):
            continue
        h.update(f"{st} {p}\n".encode())
        if os.path.isfile(p):
            h.update(open(p, "rb").read())
    return h.hexdigest()


def added_lines(path, new):
    if new:
        return open(path, errors="replace").read().splitlines()
    d = run(["git", "diff", "-U0", "HEAD", "--", path]).stdout
    return [l[1:] for l in d.splitlines() if l.startswith("+") and not l.startswith("+++")]


def work_rows():
    """[(batch, name, file, words)] from pass2/work.tsv."""
    rows = []
    for line in open(os.path.join(PASS2, "work.tsv")):
        f = line.rstrip("\n").split("\t")
        if len(f) >= 4 and f[0].isdigit():
            rows.append((f[0], f[2], f[3], f[4] if len(f) > 4 else ""))
    return rows


def unfinished(src_changed):
    """{file: batch} for changed src files whose batch has no results file."""
    out = {}
    for b, _, f, _ in work_rows():
        if f in src_changed and not os.path.exists(os.path.join(PASS2, "results", f"{b}.md")):
            out[f] = b
    return out


def docs_path(p):
    return p.endswith(".md") and not p.startswith(("src/", "include/", "scripts/"))


def moved_by_docs_only(old, new):
    if run(["git", "merge-base", "--is-ancestor", old, new]).returncode:
        return False
    names = run(["git", "diff", "--name-only", old, new]).stdout.split()
    return all(docs_path(p) for p in names)


SWAPS = os.path.join(SNAP, "swap.json")


def swap_key(path):
    """What a swap_check verdict holds for: the file and every header."""
    h = hashlib.sha256(open(path, "rb").read())
    for p in sorted(glob.glob("include/*.h")):
        h.update(p.encode() + open(p, "rb").read())
    return h.hexdigest()


def swaps():
    try:
        return json.load(open(SWAPS))
    except (OSError, ValueError):
        return {}


def swap(files):
    os.makedirs(SNAP, exist_ok=True)
    out = os.path.join(SNAP, "swap-report.json")
    if os.path.exists(out):
        os.remove(out)
    print(f"swap_check.py --reaching over {' '.join(files)} (minutes to an hour)...", flush=True)
    r = subprocess.run([sys.executable, "scripts/swap_check.py", "--reaching", "--json", out] + files)
    if not os.path.exists(out):
        sys.exit("gate.py swap: swap_check.py wrote no report (see its output)")
    report = json.load(open(out))
    rec = swaps()
    for f in files:
        v = report["files"].get(f)
        print(f"{f}: {v}")
        if v == "SAME":
            rec[f] = {"key": swap_key(f), "verdict": v, "date": datetime.datetime.now().isoformat(timespec="seconds")}
        else:
            rec.pop(f, None)
    json.dump(rec, open(SWAPS, "w"), indent=1)
    return r.returncode


def check(commit, model, lead=None):
    try:
        state = json.load(open(os.path.join(SNAP, "state.json")))
    except FileNotFoundError:
        sys.exit("gate.py check: no snapshot (gate.py snapshot, before the helpers start)")
    fp = fingerprint()
    last_path = os.path.join(SNAP, "last_check.json")
    if commit:
        try:
            last = json.load(open(last_path))
        except (OSError, ValueError):
            last = None
        if last and last["fingerprint"] == fp and last["passed"] and last["lead"] == bool(lead) \
                and last["snapshot"] == state["head"]:
            print(f"(the tree is as the check of {last['when']} saw it: its result, not a second run)\n")
            print(last["report"] + "\n\ngate: PASSED")
            return commit_and_snapshot(last, model, lead)

    fails, warns = [], []
    hd = head()
    if hd != state["head"]:
        if moved_by_docs_only(state["head"], hd):
            warns.append(f"HEAD moved since the snapshot ({state['head'][:7]} -> {hd[:7]}), Markdown only")
        else:
            fails.append(f"HEAD moved since the snapshot ({state['head'][:7]} -> {hd[:7]}): snapshot again from a "
                         "clean tree")

    changed = changed_paths()
    src_changed, inc_changed, res_changed, doc_changed = [], [], [], []
    for st, p in changed:
        if p.startswith("build/"):
            continue
        if st == "D":
            fails.append(f"{p}: deleted")
        elif p.startswith("src/") and p.endswith(".c"):
            if st == "??":
                fails.append(f"{p}: a new src file (the second pass only changes existing ones)")
            else:
                src_changed.append(p)
        elif p.startswith("include/") and p.endswith(".h"):
            inc_changed.append((st, p))
        elif p.startswith(PASS2 + "/"):
            res_changed.append(p)
        elif lead and docs_path(p):
            doc_changed.append(p)
        else:
            fails.append(f"{p}: changed outside src/, include/ and {PASS2}/" + ("" if lead else
                         " (the lead's Markdown goes with --lead)"))

    for p in src_changed + [p for _, p in inc_changed]:
        new = any(q == p and st == "??" for st, q in changed)
        for i, line in enumerate(added_lines(p, new)):
            for rx, why in BANNED:
                if rx.search(line):
                    fails.append(f"{p}: {why}: {line.strip()[:100]}")
            if p.startswith("src/") and DECL.match(line):
                fails.append(f"{p}: a declaration in a .c file (one prototype, in include/): {line.strip()[:100]}")
    if not lead:
        for f, b in sorted(unfinished(src_changed).items()):
            fails.append(f"{f}: changed, but batch {b} has no results file (its helper didn't finish): "
                         "gate.py restore-unfinished")

    print("linkhash (a few minutes)...", flush=True)
    before_h = read_hashes(os.path.join(SNAP, "linkhash.txt"))
    after_path = os.path.join(SNAP, "linkhash-after.txt")
    after_h = linkhash(after_path)
    rec = swaps()
    swapped = []
    for f, v in sorted(after_h.items()):
        if v.startswith("BROKEN"):
            fails.append(f"{f}: {v}")
        elif f in before_h and before_h[f] != v and "match_check.py" not in open(f, errors="replace").read():
            if rec.get(f, {}).get("key") == swap_key(f):
                swapped.append(f)
            else:
                fails.append(f"{f}: a replay-checked file's code changed: gate.py swap {f} (or undo)")

    print("match_check over every verdict file...", flush=True)
    files = verdict_files()
    after = match_all(files)
    before = {k: (v[0], v[1] if v[0] == "NO MATCH" else None) for k, v in state["match"].items()}
    status = {}
    for key in sorted(set(before) | set(after)):
        f = key.split(" ")[0]
        b, a = before.get(key, ("-", None)), after.get(key, ("-", None))
        if a[0] == "BROKEN" or (a[0] == "-" and b[0] != "-"):
            fails.append(f"{key}: {a[0]} after, {b[0]} before")
            continue
        if b[0] == "MATCH" and a[0] != "MATCH":
            fails.append(f"{key}: REGRESSED: matched before, {a[0]} {a[1] or ''} now")
        elif f in src_changed or b != a:
            if a[0] == "MATCH" and b[0] != "MATCH":
                s = "NEW MATCH"
            elif a[0] == b[0] == "NO MATCH" and a[1] is not None and b[1] is not None:
                s = "IMPROVED" if a[1] < b[1] else "SAME" if a[1] == b[1] else "WORSE"
            else:
                s = "SAME" if a == b else f"{b[0]} -> {a[0]}"
            status[key] = (s, b, a)
            if s == "WORSE" and f in src_changed:
                fails.append(f"{key}: WORSE ({b[1]} -> {a[1]} words differ): restore it (git checkout -- {f})")
    for key, (v, w) in after.items():
        f = key.split(" ")[0]
        if not os.path.exists(f):
            continue
        claim, n = first_line_claim(f)
        if claim != v and not (claim == "NO MATCH" and v == "WRONG ADDRESS"):
            fails.append(f"{f}: its first line says {claim}, match_check.py says {v} (scripts/verdict.py {f})")
        elif f in src_changed and v == "NO MATCH" and n is not None and n != w:
            fails.append(f"{f}: its first line says {n} words differ, match_check.py says {w} (scripts/verdict.py {f})")
        elif f in src_changed and unclosed(f):
            fails.append(f"{f}: its verdict's parenthesis is never closed: close it after the reason")

    names = run([sys.executable, os.path.join(HERE, "names_check.py")]).stdout
    for line in sorted(set(names.splitlines()) - set(state["names"].splitlines())):
        fails.append(f"names_check.py, new: {line}")
    new_root = sorted(set(root_files()) - set(state["root"]))
    if new_root:
        fails.append("new files at the filesystem root (a helper's scratch?): " + " ".join("/" + f for f in new_root))
    if port_state() != state["port"]:
        warns.append(f"the port's checkout ({PORT}) changed since the snapshot: check no helper touched it")

    lines = [""]
    for key, (s, b, a) in sorted(status.items(), key=lambda kv: kv[1][0]):
        lines.append(f"  {s:10} {key}  ({b[0]} {b[1] or ''} -> {a[0]} {a[1] or ''})")
    for f in swapped:
        lines.append(f"  SWAP SAME  {f}  (replay-checked, its code changed; gate.py swap found it SAME)")
    n_match = sum(v[0] == "MATCH" for v in after.values())
    lines.append(f"\n{n_match} of {len(after)} match; headers changed: {len(inc_changed)}; results: {len(res_changed)}"
                 + (f"; docs: {len(doc_changed)}" if lead else ""))
    lines += ["WARN " + w for w in warns] + ["FAIL " + f for f in fails]
    report = "\n".join(lines)
    print(report)
    result = {"fingerprint": fp, "passed": not fails, "lead": bool(lead), "snapshot": state["head"],
              "when": datetime.datetime.now().isoformat(timespec="seconds"), "report": report,
              "status": status, "src": src_changed, "inc": inc_changed, "res": res_changed, "docs": doc_changed,
              "match": after, "names": names}
    json.dump(result, open(last_path, "w"), indent=0)
    if fails:
        print(f"\ngate: FAILED ({len(fails)})")
        if commit:
            print("nothing committed")
        return 1
    print("\ngate: PASSED")
    if commit:
        return commit_and_snapshot(result, model, lead)
    return 0


def commit_and_snapshot(result, model, lead):
    if lead:
        paths = result["src"] + [p for _, p in result["inc"]] + result["res"] + result["docs"]
        if not paths:
            print("nothing to commit")
            return 0
        run(["git", "add", "--"] + paths)
        r = run(["git", "commit", "-q", "-m", lead + "\n\n" + COAUTHOR, "--"] + paths)
        if r.returncode:
            sys.exit(f"git commit failed: {r.stderr}")
        print(f"committed {len(paths)} paths as one: {run(['git', 'log', '--oneline', '-1']).stdout.strip()}")
    else:
        status = {k: tuple(v) for k, v in result["status"].items()}
        do_commits(status, result["src"], [tuple(x) for x in result["inc"]], result["res"], model)
    if clean():
        write_state(head(), result["match"], result["names"], os.path.join(SNAP, "linkhash-after.txt"))
        print(f"snapshot at {head()[:7]}, from this check (no second run)")
    else:
        left = " ".join(p for _, p in changed_paths() if not p.startswith("build/"))
        print(f"not snapshotted: the tree still has changes ({left}): put them back or commit them, then "
              "gate.py snapshot")
    return 0


def git_commit(msg, paths, model):
    body = msg + f"\n\nWritten by a matching-run helper ({model}); checked by research/matching-run/gate.py.\n\n" \
                 + COAUTHOR
    run(["git", "add", "--"] + paths)
    r = run(["git", "commit", "-q", "-m", body, "--"] + paths)
    if r.returncode:
        sys.exit(f"git commit failed for {paths}: {r.stderr}")


def do_commits(status, src_changed, inc_changed, res_changed, model):
    n = 0
    if inc_changed:
        git_commit("headers: matching pass 2's declarations", [p for _, p in inc_changed], model)
        n += 1
    keep = set()
    for key, (s, b, a) in sorted(status.items()):
        f, name = key.split(" ")
        if f not in src_changed or f in keep:
            continue
        if s == "NEW MATCH":
            git_commit(f"{name}: MATCH (match_check.py), matching pass 2", [f], model)
        elif s == "IMPROVED":
            git_commit(f"{name}: closer, NO MATCH ({a[1]} words differ, was {b[1]}), matching pass 2", [f], model)
        else:
            continue
        keep.add(f)
        n += 1
    rest = [f for f in src_changed if f not in keep]
    if res_changed:
        git_commit("matching pass 2: the helpers' results", res_changed, model)
        n += 1
    print(f"committed {n}" + (f"; left uncommitted (no better than before): {' '.join(rest)}" if rest else ""))


def self_check(files):
    """A helper's quick check of its own files: verdicts, first lines, banned lines."""
    bad = 0
    res = match_all(files)
    for key, (v, w) in sorted(res.items()):
        f = key.split(" ")[0]
        claim, n = first_line_claim(f)
        ok = claim == v and (v != "NO MATCH" or n is None or n == w)
        open_paren = unclosed(f)
        print(f"{key}: {v}{'' if w is None else f' ({w} words differ)'}; first line says {claim}"
              f"{'' if n is None else f' {n}'}{'' if ok else '  <- FIX THE FIRST LINE (scripts/verdict.py ' + f + ')'}"
              f"{'  <- CLOSE THE VERDICT PARENTHESIS' if open_paren else ''}")
        bad += (not ok) + open_paren
    for f in files:
        for line in added_lines(f, False):
            for rx, why in BANNED:
                if rx.search(line):
                    print(f"{f}: {why}: {line.strip()[:100]}"); bad += 1
            if DECL.match(line):
                print(f"{f}: a declaration in a .c file (one prototype, in include/): {line.strip()[:100]}"); bad += 1
    print("self check: " + ("OK" if not bad else f"{bad} to fix"))
    return 1 if bad else 0


def batch(nnn):
    rows = [r for r in work_rows() if r[0] == nnn]
    if not rows:
        sys.exit(f"gate.py batch: no rows for batch {nnn} in {PASS2}/work.tsv")
    res = match_all([r[2] for r in rows])
    for b, name, f, words in rows:
        v = res.get(f"{f} {name}", ("?", None))
        if v[0] == "MATCH":
            print(f"{name}  {f}  MATCH already: skip it")
        else:
            print(f"{name}  {f}  {v[0]}{'' if v[1] is None else f' {v[1]} words differ'}"
                  + (f"  (work.tsv: {words})" if words and v[1] is not None and str(v[1]) != words else ""))
    return 0


def restore_unfinished():
    src_changed = [p for st, p in changed_paths() if p.startswith("src/") and p.endswith(".c") and st != "??"]
    todo = unfinished(src_changed)
    if not todo:
        print("nothing to restore: every changed src file's batch has a results file")
        return 0
    for f, b in sorted(todo.items()):
        keep = os.path.join(SNAP, "unfinished", b)
        os.makedirs(keep, exist_ok=True)
        shutil.copy(f, keep)
        run(["git", "checkout", "--", f])
        print(f"{f}: put back (batch {b} wrote no results); its edit is in {keep}/")
    return 0


def propose(nnn, why):
    """Batch NNN's header proposal: build/pass2/NNN/proposal/include/*.h (whole headers, changed) merged into include/
    (three-way, against the snapshot's version, so a change made since is kept), proposal/src/*.c copied over src/,
    then every verdict that changed is set (scripts/verdict.py)."""
    d = os.path.join("build", "pass2", nnn, "proposal")
    headers = sorted(glob.glob(os.path.join(d, "include", "*.h")))
    if not headers:
        sys.exit(f"gate.py propose: nothing in {d}/include/ (the brief: the changed header, whole)")
    state = json.load(open(os.path.join(SNAP, "state.json")))
    keep = os.path.join(SNAP, f"propose-{nnn}")
    os.makedirs(keep, exist_ok=True)
    for theirs in headers:
        mine = os.path.join("include", os.path.basename(theirs))
        base = os.path.join(keep, os.path.basename(theirs) + ".base")
        b = run(["git", "show", f"{state['head']}:{mine}"])
        if b.returncode:
            sys.exit(f"gate.py propose: {mine} isn't in the snapshot's commit")
        open(base, "w").write(b.stdout)
        shutil.copy(mine, keep)
        m = run(["git", "merge-file", "-p", mine, base, theirs])
        if m.returncode:
            sys.exit(f"gate.py propose: {theirs} conflicts with {mine} as it is now: merge it by hand")
        open(mine, "w").write(m.stdout)
        print(f"{mine}: the proposal merged in (the old one in {keep}/)")
    copied = []
    for src in sorted(glob.glob(os.path.join(d, "src", "*.c"))):
        dst = os.path.join("src", os.path.basename(src))
        if not os.path.exists(dst):
            print(f"{src}: no {dst}: not copied")
            continue
        shutil.copy(dst, keep)
        shutil.copy(src, dst)
        copied.append(dst)
        print(f"{dst}: the proposal's version (the old one in {keep}/)")
    print("match_check over every verdict file...", flush=True)
    after = match_all(verdict_files())
    redo = set()
    for k, (v, w) in after.items():
        f = k.split(" ")[0]
        if os.path.exists(f) and (f in copied or first_line_claim(f) != (v, w if v == "NO MATCH" else None)):
            redo.add(f)
    if redo:
        cmd = [sys.executable, "scripts/verdict.py"] + sorted(redo) + (["--why", why] if why else [])
        print(run(cmd).stdout)
    print("next: gate.py check (gate.py swap any replay-checked file it names), then "
          "gate.py check --commit --lead MESSAGE")
    return 0


if __name__ == "__main__":
    cmds = ("snapshot", "check", "self", "batch", "swap", "restore-unfinished", "propose")
    if len(sys.argv) < 2 or sys.argv[1] not in cmds:
        sys.exit(__doc__)
    cmd, rest = sys.argv[1], sys.argv[2:]
    if cmd == "snapshot":
        snapshot()
    elif cmd == "check":
        model = os.environ.get("GATE_MODEL", "DeepSeek V4.1 Flash")
        lead = rest[rest.index("--lead") + 1] if "--lead" in rest else None
        sys.exit(check("--commit" in rest, model, lead))
    elif cmd == "self":
        sys.exit(self_check(rest))
    elif cmd == "batch":
        sys.exit(batch(rest[0]))
    elif cmd == "swap":
        sys.exit(swap(rest))
    elif cmd == "restore-unfinished":
        sys.exit(restore_unfinished())
    else:
        why = rest[rest.index("--why") + 1] if "--why" in rest else None
        sys.exit(propose(rest[0], why))
