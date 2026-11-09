"""gate.py: the lead's checks after a round of helpers, as one command (2026-11-09, for the second pass).

    gate.py snapshot              before the helpers start (the checkout clean): records the state in build/gate/
    gate.py check                 after they finish: everything below; exit 0 when nothing failed
    gate.py check --commit        then commits what passed (headers, then one commit per improved function, then
                                  the results), each with the helper's model named; push is left to the caller
    gate.py self SRC [SRC ...]    a helper's own check of its files (quick, safe while others work)

What `check` fails on (everything the round's README sections had the lead check by hand):
- a changed path outside src/*.c, include/*.h and research/matching-run/pass2/ (or a deleted or new src file);
- a replay-checked file (no `match_check.py` in it) whose built code changed (`linkhash.py`), or any BROKEN file;
- a file that matched and doesn't now, or a changed file further off than before (WORSE);
- a first line that says MATCH or NO MATCH wrongly, or, in a changed file, gives the wrong count;
- a new two-name address or two-prototype function (`names_check.py`);
- added lines with Ghidra's FUN_/DAT_ names, "+r" in inline asm, or a declaration (extern or a prototype) in a .c
  file (one definition, in include/);
- new files at the filesystem root. A change in the port's checkout is only warned of (other work goes on there).
"""
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
SNAP = os.path.join(REPO, "build", "gate")
PORT = os.environ.get("RLH_PORT") or os.path.normpath(os.path.join(REPO, "..", "run_like_hell_bevy"))
os.chdir(REPO)

VERDICT = re.compile(r"^(src/\S+\.c): (\w+): (MATCH|NO MATCH|WRONG ADDRESS|BROKEN)(?: \((\d+) word)?")
BANNED = [(re.compile(r"\b(FUN|DAT|LAB|PTR)_[0-9a-fA-F]{5,}"), "a Ghidra name (FUN_/DAT_...): name the thing"),
          (re.compile(r'"\+r"'), '"+r" in inline asm (the brief: a separate "=&r" output)')]
DECL = re.compile(r"^(extern\b|(?!static\b|typedef\b|return\b|OWN\()[A-Za-z_][\w \t\*]*\b\w+\s*\([^;{]*\)\s*;)")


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
    return out


def linkhash(path):
    run([sys.executable, "scripts/linkhash.py", path])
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


def first_line_claim(path):
    line = open(path, errors="replace").readline()
    if "match_check.py: MATCH" in line:
        return "MATCH", None
    m = re.search(r"NO MATCH, (\d+) words? differ", line)
    if m:
        return "NO MATCH", int(m.group(1))
    if "NO MATCH" in line:
        return "NO MATCH", None
    return "?", None


def snapshot():
    if run(["git", "status", "--porcelain", "--", "src", "include", "research"]).stdout.strip():
        sys.exit("gate.py snapshot: commit or put away the changes first (git status)")
    os.makedirs(SNAP, exist_ok=True)
    print("linkhash (a few minutes)...", flush=True)
    h = linkhash(os.path.join(SNAP, "linkhash.txt"))
    print("match_check over every verdict file...", flush=True)
    m = match_all(verdict_files())
    names = run([sys.executable, os.path.join(HERE, "names_check.py")]).stdout
    state = {"head": run(["git", "rev-parse", "HEAD"]).stdout.strip(), "match": m, "names": names,
             "root": root_files(), "port": port_state()}
    json.dump(state, open(os.path.join(SNAP, "state.json"), "w"), indent=0)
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


def added_lines(path, new):
    if new:
        return open(path, errors="replace").read().splitlines()
    d = run(["git", "diff", "-U0", "HEAD", "--", path]).stdout
    return [l[1:] for l in d.splitlines() if l.startswith("+") and not l.startswith("+++")]


def check(commit, model):
    try:
        state = json.load(open(os.path.join(SNAP, "state.json")))
    except FileNotFoundError:
        sys.exit("gate.py check: no snapshot (gate.py snapshot, before the helpers start)")
    fails, warns = [], []
    head = run(["git", "rev-parse", "HEAD"]).stdout.strip()
    if head != state["head"]:
        fails.append(f"HEAD moved since the snapshot ({state['head'][:7]} -> {head[:7]}): snapshot again from a clean tree")

    changed = changed_paths()
    src_changed, inc_changed, res_changed = [], [], []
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
        elif p.startswith("research/matching-run/pass2/"):
            res_changed.append(p)
        else:
            fails.append(f"{p}: changed outside src/, include/ and research/matching-run/pass2/")

    for p in src_changed + [p for _, p in inc_changed]:
        new = any(q == p and st == "??" for st, q in changed)
        for i, line in enumerate(added_lines(p, new)):
            for rx, why in BANNED:
                if rx.search(line):
                    fails.append(f"{p}: {why}: {line.strip()[:100]}")
            if p.startswith("src/") and DECL.match(line):
                fails.append(f"{p}: a declaration in a .c file (one prototype, in include/): {line.strip()[:100]}")

    print("linkhash (a few minutes)...", flush=True)
    before_h = {}
    for line in open(os.path.join(SNAP, "linkhash.txt")):
        f, rest = line.rstrip("\n").split(" ", 1)
        before_h[f] = rest
    after_h = linkhash(os.path.join(SNAP, "linkhash-after.txt"))
    for f, v in sorted(after_h.items()):
        if v.startswith("BROKEN"):
            fails.append(f"{f}: {v}")
        elif f in before_h and before_h[f] != v and "match_check.py" not in open(f, errors="replace").read():
            fails.append(f"{f}: a replay-checked file's code changed (needs swap_check.py --reaching, or undo)")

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
            fails.append(f"{f}: its first line says {claim}, match_check.py says {v}")
        elif f in src_changed and v == "NO MATCH" and n is not None and n != w:
            fails.append(f"{f}: its first line says {n} words differ, match_check.py says {w}")

    names = run([sys.executable, os.path.join(HERE, "names_check.py")]).stdout
    for line in sorted(set(names.splitlines()) - set(state["names"].splitlines())):
        fails.append(f"names_check.py, new: {line}")
    new_root = sorted(set(root_files()) - set(state["root"]))
    if new_root:
        fails.append("new files at the filesystem root (a helper's scratch?): " + " ".join("/" + f for f in new_root))
    if port_state() != state["port"]:
        warns.append(f"the port's checkout ({PORT}) changed since the snapshot: check no helper touched it")

    print()
    for key, (s, b, a) in sorted(status.items(), key=lambda kv: kv[1][0]):
        print(f"  {s:10} {key}  ({b[0]} {b[1] or ''} -> {a[0]} {a[1] or ''})")
    n_match = sum(v[0] == "MATCH" for v in after.values())
    print(f"\n{n_match} of {len(after)} match; headers changed: {len(inc_changed)}; results: {len(res_changed)}")
    for w in warns:
        print("WARN", w)
    for f in fails:
        print("FAIL", f)
    if fails:
        print(f"\ngate: FAILED ({len(fails)})")
        if commit:
            print("nothing committed")
        return 1
    print("\ngate: PASSED")
    if commit:
        do_commits(status, src_changed, inc_changed, res_changed, model)
    return 0


def git_commit(msg, paths, model):
    body = msg + f"\n\nWritten by a matching-run helper ({model}); checked by research/matching-run/gate.py.\n\n" \
                 "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>"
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
        print(f"{key}: {v}{'' if w is None else f' ({w} words differ)'}; first line says {claim}"
              f"{'' if n is None else f' {n}'}{'' if ok else '  <- FIX THE FIRST LINE'}")
        bad += not ok
    for f in files:
        for line in added_lines(f, False):
            for rx, why in BANNED:
                if rx.search(line):
                    print(f"{f}: {why}: {line.strip()[:100]}"); bad += 1
            if DECL.match(line):
                print(f"{f}: a declaration in a .c file (one prototype, in include/): {line.strip()[:100]}"); bad += 1
    print("self check: " + ("OK" if not bad else f"{bad} to fix"))
    return 1 if bad else 0


if __name__ == "__main__":
    if len(sys.argv) < 2 or sys.argv[1] not in ("snapshot", "check", "self"):
        sys.exit(__doc__)
    if sys.argv[1] == "snapshot":
        snapshot()
    elif sys.argv[1] == "check":
        model = os.environ.get("GATE_MODEL", "DeepSeek V4.1 Flash")
        sys.exit(check("--commit" in sys.argv, model))
    else:
        sys.exit(self_check(sys.argv[2:]))
