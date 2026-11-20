"""gate.py: the lead's checks after a round of helpers, as one command (2026-11-09, for the second pass).

    gate.py snapshot               before the helpers start (the checkout clean): records the state in build/gate/
    gate.py batch NNN              a batch's functions as they are now (a helper's list; ones that match are skipped);
                                   a batch named wNN is the writing run's (research/write-run/work.tsv, from 2026-11-11)
    gate.py self SRC [SRC ...]     a helper's own check of its files (quick, safe while others work)
    gate.py check                  after they finish: everything below; exit 0 when nothing failed. Incremental
                                   (2026-11-13): it builds and matches only the changed src files and the users
                                   of a changed header, the rest keeping the snapshot's result; every file when a
                                   checking tool changed since the snapshot, or with --full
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

    gate.py tree NAME [NAME ...]   a checkout of its own for each helper (a git worktree, build/trees/NAME, at HEAD,
                                   the toolchain linked in): its path is the helper's working directory, so no
                                   helper can touch another's files (from 2026-11-10)
    gate.py collect [NAME ...]     brings the trees' work into this checkout (every tree when none is named) and
                                   removes them: changed and new files copied, a file changed here too merged three
                                   ways, build/pass2/ scratch copied; what can't be taken is said and kept in
                                   build/gate/collect/NAME/. Then `check`, as before
    gate.py drop NAME [NAME ...]   removes trees, taking nothing

After a `check --commit` the snapshot is taken again from the check itself (no second run), when the tree is clean.
`check --commit` reuses the last `check`'s result when nothing changed since (the tree's fingerprint).

Matching the replay-checked files (research/replay-match/, batches rNNN, from 2026-11-11): a file the replays check
on part of its paths is kept only when it matches (its verdict by `verdict.py --adopt`); otherwise it goes back as
it was. Its changed code without a verdict fails as any replay-checked file's (`gate.py swap`, or undo).

The writing run (research/write-run/, from 2026-11-11) writes the functions that have no C yet, as new files: a new
src file is allowed when the writing run's work list names it, and it must either match (its verdict on its first
line, as any matching file) or carry no verdict and be SAME by `gate.py swap` (as a replay-checked file whose code
changed). Its helpers may add to include/; a change there that moves another file's code fails, as before.

What `check` fails on (everything the round's README sections had the lead check by hand):
- a changed path outside src/*.c, include/*.h, research/matching-run/pass2/ and research/write-run/ (or a deleted
  src file, or a new one the writing run's work list doesn't name, or one with a NO MATCH verdict); with
  --lead, Markdown files (README.md, HANDOFF.md, research/**.md) too;
- a replay-checked file (no `match_check.py` in it) whose built code changed (`linkhash.py`), or a new one, unless
  `gate.py swap` found it SAME as it is now; or any BROKEN file;
- a file that matched and doesn't now, or a changed file further off than before (WORSE), unless the lead's
  header change (--lead) or behaviour fix (--lead --behaviour-fix) caused it and the file's first line gives the
  new count; or, with --lead --unforce (2026-11-20, the owner's rule of 2026-11-19: a forced match's trick goes
  even when its plain C doesn't match), unless the file used a compiler trick at HEAD (status.py's forced()),
  uses none now, and its first line gives the new count (a file that didn't match at HEAD either may then be
  further off, on the same terms: 2026-11-20);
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
import difflib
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
WRITE = os.path.join("research", "write-run")    # the writing run (2026-11-11): batches w01, w02, ...
REPLAY = os.path.join("research", "replay-match")  # matching the replay-checked files (2026-11-11): r001, ...
PASSES = (PASS2, WRITE, REPLAY)
LABELS = {PASS2: "matching pass 2", WRITE: "the writing run", REPLAY: "matching the replay-checked"}


def pass_dir(batch):
    return WRITE if batch.startswith("w") else REPLAY if batch.startswith("r") else PASS2


def pass_label(batch):
    return LABELS[pass_dir(batch)]
PORT = os.environ.get("RLH_PORT") or os.path.normpath(os.path.join(REPO, "..", "run_like_hell_bevy"))
os.chdir(REPO)
sys.path.insert(0, os.path.join(REPO, "scripts"))
import verdict as verdict_tool   # noqa: E402  (scripts/verdict.py: the verdict's parser)

VERDICT = re.compile(r"^(src/\S+\.c): (\w+): (MATCH|NO MATCH|WRONG ADDRESS|BROKEN)(?: \((\d+) word)?")
BANNED = [(re.compile(r"\b(FUN|DAT|LAB|PTR)_[0-9a-fA-F]{5,}"), "a Ghidra name (FUN_/DAT_...): name the thing"),
          (re.compile(r'"\+r"'), '"+r" in inline asm (the brief: a separate "=&r" output)'),
          (re.compile(r'"\+m"'), '"+m" in inline asm (banned; a tied "=m" output only on the function\'s own locals)'),
          (re.compile(r'asm\s*(?:volatile|__volatile__)?\s*\(\s*""\s*:\s*"=&?[rf]"\s*\([^)]*\)\s*:\s*(?!"0")"'),
           'an empty asm with a register output not tied to its input ("0"): the output\'s value is undefined '
           '(r1751)'),
          (re.compile(r'(?<![\w])volatile\b(?!\s*\()(?!\s*""\s*\))'),
           'volatile outside an asm statement (on a global, a local or through a cast; r1838)')]
VOLATILE_WHY = BANNED[-1][1]


def banned_hits(path, line):
    """The BANNED reasons LINE of PATH hits. The volatile rule (r1838) is for non-matching results, where a volatile
    access can stand in for a different program: it skips comment lines, and a file whose first line says it is
    byte for byte the original's (2026-11-17, water_init: the match needs the volatile store its helper already had;
    a matched file's words are the original's, so its behaviour is too)."""
    out = []
    for rx, why in BANNED:
        if not rx.search(line):
            continue
        if why == VOLATILE_WHY:
            text = line.lstrip("+").strip()
            if text.startswith(("/*", "//")) or re.match(r"\*(\s|/|$)", text):   # a comment line, not a `*(` access
                continue
            try:
                with open(path, errors="replace") as fh:
                    if "byte for byte the original's" in fh.readline():
                        continue
            except OSError:
                pass
        out.append(why)
    return out


DECL = re.compile(r"^(extern\b|(?!static\b|typedef\b|return\b|OWN\()[A-Za-z_][\w \t\*]*\b\w+\s*\([^;{]*\)\s*;)")
COAUTHOR = "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>"


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def verdict_files():
    return sorted(os.path.join("src", f) for f in os.listdir("src")
                  if f.endswith(".c") and has_verdict(os.path.join("src", f)))


def has_verdict(path):
    """Whether the file's comment carries a verdict (scripts/verdict.py's form), not only a mention of match_check
    (2026-11-12: two of the writing run's files named it in their comments and were taken for verdict files)."""
    return verdict_tool.find(open(path, errors="replace").read()) is not None


def was_replay_checked(path):
    """Whether HEAD's copy of the file carries no verdict (a replay-checked file there)."""
    r = run(["git", "show", "HEAD:" + path])
    return r.returncode == 0 and verdict_tool.find(r.stdout) is None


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


def linkhash(path, files=()):
    run([sys.executable, "scripts/linkhash.py", path] + list(files))
    return read_hashes(path)


# The tools whose change can move any file's result: when one differs from the snapshot's, `check` runs over
# every file (2026-11-13: the incremental check).
TOOLS = ("scripts/match_check.py", "scripts/linkhash.py", "scripts/swap_check.py", "scripts/build.sh",
         "scripts/cmp.py", "scripts/verdict.py")
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def tools_hash():
    h = hashlib.sha256()
    for p in TOOLS:
        if os.path.exists(p):
            h.update(p.encode() + b"\0" + open(p, "rb").read())
    return h.hexdigest()


def header_users(headers):
    """The src files that include any of HEADERS (include/NAME.h), directly or through other headers."""
    direct = {}
    for p in glob.glob("include/*.h") + glob.glob("src/*.c"):
        direct[p] = {"include/" + os.path.basename(m) for m in INCLUDE.findall(open(p, errors="replace").read())}
    reach = set(headers)
    grew = True
    while grew:                           # headers that include a changed header count as changed
        grew = False
        for p, inc in direct.items():
            if p.startswith("include/") and p not in reach and inc & reach:
                reach.add(p)
                grew = True
    return {p for p, inc in direct.items() if p.startswith("src/") and inc & reach}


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


def claim_for(key):
    """The claim for one function of a file (key "FILE NAME"): the file's first line for the function the file is
    named after; for a sibling written in the same file (one the export folds into its range), the first comment's
    "NAME: MATCH" or "NAME: N words differ" when it gives one, else the first line (2026-11-20: a file with two
    functions that don't match, static_bridge and static_node_instance, can't give both counts on its first line)."""
    f, _, name = key.partition(" ")
    if name and name != os.path.splitext(os.path.basename(f))[0]:
        text = open(f, errors="replace").read()
        head = re.sub(r"\s*\n\s*\*(?!/)\s?", " ", text[:text.find("*/")] if "*/" in text else "")
        m = re.search(r"\b" + re.escape(name) + r": (?:NO MATCH, )?(\d+) words? differs?", head)
        if m:
            return "NO MATCH", int(m.group(1))
        if re.search(r"\b" + re.escape(name) + r": MATCH\b", head):
            return "MATCH", None
    return first_line_claim(f)


def unclosed(path):
    at = verdict_tool.find(open(path, errors="replace").read())
    return at is not None and at[1] is None


def clean():
    return not run(["git", "status", "--porcelain", "--", "src", "include", "research"]).stdout.strip()


def write_state(hd, match, names, hashes_from):
    os.makedirs(SNAP, exist_ok=True)
    if os.path.abspath(hashes_from) != os.path.abspath(os.path.join(SNAP, "linkhash.txt")):
        shutil.copyfile(hashes_from, os.path.join(SNAP, "linkhash.txt"))
    state = {"head": hd, "match": match, "names": names, "root": root_files(), "port": port_state(),
             "tools": tools_hash()}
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


def stacked_asm(lines):
    """Added asm lines that repeat the one before them twice or more: the same nudge stacked three or more times in
    a row (r1861 stacked seven `asm volatile("" : : "r"(cb));`). The brief bans stacking one nudge."""
    out, run_len, prev = [], 0, None
    for line in lines:
        key = re.sub(r"/\*.*?\*/", "", line).strip()
        run_len = run_len + 1 if key and key == prev and "asm" in key else 1
        prev = key
        if run_len == 3:
            out.append(line)
    return out


def uninit_names(path):
    """The locals cc1 says "might be used uninitialized" for in PATH (r1871: a helper's new local was read before
    it was ever set, and the build was otherwise fine). A plain build with -Wuninitialized -Werror: cc1 prints
    every such warning and then fails, so a clean file assembles as usual."""
    os.makedirs(os.path.join("build", "tmp"), exist_ok=True)
    obj = os.path.join("build", "tmp", "uninit-%d.o" % os.getpid())
    env = dict(os.environ, CFLAGS_EXTRA="-Wuninitialized -Werror")
    env.pop("MATCH_BUILD", None)
    r = run(["scripts/build.sh", path, obj], env=env)
    if os.path.exists(obj):
        os.remove(obj)
    return set(re.findall(r"`(\w+)' might be used uninitialized", r.stdout + r.stderr))


def new_uninit(path):
    """Locals PATH is warned about that HEAD's version of it is not (the file's older warnings are cc1's usual
    false alarms on goto-built code, so only new names count)."""
    now = uninit_names(path)
    if not now:
        return set()
    rel = os.path.relpath(os.path.abspath(path), run(["git", "rev-parse", "--show-toplevel"]).stdout.strip())
    old = run(["git", "show", "HEAD:" + rel])
    if old.returncode != 0:
        return now
    d = os.path.join("build", "tmp", "uninit-head-%d" % os.getpid())
    os.makedirs(d, exist_ok=True)
    head_copy = os.path.join(d, os.path.basename(path))
    with open(head_copy, "w") as fh:
        fh.write(old.stdout)
    before = uninit_names(head_copy)
    os.remove(head_copy)
    os.rmdir(d)
    return now - before


def work_rows():
    """[(batch, name, file, words)] from pass2/work.tsv and the writing run's work.tsv (words: "" there)."""
    rows = []
    for line in open(os.path.join(PASS2, "work.tsv")):
        f = line.rstrip("\n").split("\t")
        if len(f) >= 4 and f[0].isdigit():
            rows.append((f[0], f[2], f[3], f[4] if len(f) > 4 else ""))
    wpath = os.path.join(WRITE, "work.tsv")
    if os.path.exists(wpath):
        for line in open(wpath):
            f = line.rstrip("\n").split("\t")
            if len(f) >= 4 and re.match(r"w\d+$", f[0]):
                rows.append((f[0], f[2], f[3], ""))
    rpath = os.path.join(REPLAY, "work.tsv")
    if os.path.exists(rpath):
        for line in open(rpath):
            f = line.rstrip("\n").split("\t")
            if len(f) >= 4 and re.match(r"r\d+$", f[0]):
                rows.append((f[0], f[1], f[2], f[3]))
    return rows


def write_files():
    """{file: batch} the writing run may create."""
    return {f: b for b, _, f, _ in work_rows() if b.startswith("w")}


def unfinished(src_changed):
    """{file: batch} for changed src files whose batch has no results file."""
    out = {}
    for b, name, f, _ in work_rows():
        if f in src_changed and not os.path.exists(os.path.join(pass_dir(b), "results", f"{b}.md")) \
                and not in_new_results(b, name):
            out[f] = b
    return out


def in_new_results(b, name):
    """Whether a results file not yet committed, in batch B's run, has a table row for NAME: a batch of the lead's
    own make-up (rperm1, rbfg3: one family or the permuter's tries) works on functions the work list puts in other
    batches (2026-11-15)."""
    d = os.path.join(pass_dir(b), "results")
    new = run(["git", "status", "--porcelain", "--", d]).stdout.split("\n")
    for line in new:
        p = line[3:].strip()
        if p.endswith(".md") and os.path.exists(p) and f"| {name} |" in open(p, errors="replace").read():
            return True
    return False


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


def forced_at_head(f):
    """Whether HEAD's version of f uses a compiler trick (status.py's forced())."""
    import status as status_tool
    return bool(status_tool.FORCED.search(run(["git", "show", f"HEAD:{f}"]).stdout))


def forced_now(f):
    import status as status_tool
    return bool(status_tool.FORCED.search(open(f, errors="replace").read()))


def check(commit, model, lead=None, full=False, behaviour_fix=False, unforce=False):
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
    src_changed, inc_changed, res_changed, doc_changed, src_new = [], [], [], [], []
    allowed_new = write_files()
    for st, p in changed:
        if p.startswith("build/"):
            continue
        if st == "D":
            fails.append(f"{p}: deleted")
        elif p.startswith("src/") and p.endswith(".c"):
            if st == "??":
                if p in allowed_new:
                    src_new.append(p)
                    src_changed.append(p)
                else:
                    fails.append(f"{p}: a new src file the writing run's work list doesn't name")
            else:
                src_changed.append(p)
        elif p.startswith("include/") and p.endswith(".h"):
            inc_changed.append((st, p))
        elif any(p.startswith(d + "/") for d in PASSES):
            res_changed.append(p)
        elif lead and docs_path(p):
            doc_changed.append(p)
        else:
            fails.append(f"{p}: changed outside src/, include/, {PASS2}/ and {WRITE}/" + ("" if lead else
                         " (the lead's Markdown goes with --lead)"))

    for p in src_changed + [p for _, p in inc_changed]:
        new = any(q == p and st == "??" for st, q in changed)
        if p.startswith("src/") and p.endswith(".c"):
            for name in sorted(new_uninit(p)):
                fails.append(f"{p}: cc1 says `{name}' might be used uninitialized, and HEAD's version has no such "
                             "warning: a local read before it is set (r1871)")
        for line in stacked_asm(added_lines(p, new)):
            fails.append(f"{p}: the same asm nudge three or more times in a row (r1861): {line.strip()[:100]}")
        for i, line in enumerate(added_lines(p, new)):
            for why in banned_hits(p, line):
                fails.append(f"{p}: {why}: {line.strip()[:100]}")
            if p.startswith("src/") and DECL.match(line):
                fails.append(f"{p}: a declaration in a .c file (one prototype, in include/): {line.strip()[:100]}")
    if not lead:
        for f, b in sorted(unfinished(src_changed).items()):
            fails.append(f"{f}: changed, but batch {b} has no results file (its helper didn't finish): "
                         "gate.py restore-unfinished")

    # Incremental (2026-11-13): only the changed src files and the users of a changed header are built and
    # matched again; every other file keeps the snapshot's result. A change to a checking tool, or --full,
    # checks everything.
    before_h = read_hashes(os.path.join(SNAP, "linkhash.txt"))
    after_path = os.path.join(SNAP, "linkhash-after.txt")
    if state.get("tools") != tools_hash():
        full = True
        print("(a checking tool changed since the snapshot: every file is checked)")
    affected = None if full else set(src_changed) | header_users({p for _, p in inc_changed})
    if affected is None:
        print("linkhash, every file (a few minutes)...", flush=True)
        after_h = linkhash(after_path)
    else:
        print(f"linkhash, {len(affected)} file(s) the change can touch...", flush=True)
        part_path = os.path.join(SNAP, "linkhash-part.txt")
        after_h = dict(before_h)
        if affected:
            after_h.update(linkhash(part_path, sorted(f for f in affected if os.path.exists(f))))
        with open(after_path, "w") as out:
            for f in sorted(after_h):
                out.write(f"{f} {after_h[f]}\n")
    rec = swaps()
    swapped = []
    for f, v in sorted(after_h.items()):
        if v.startswith("BROKEN"):
            fails.append(f"{f}: {v}")
        elif (f in before_h and before_h[f] != v and was_replay_checked(f) and has_verdict(f)
              and first_line_claim(f)[0] != "MATCH"):
            # 2026-11-17: a helper gave a replay-checked file a NO MATCH verdict, which made it look like a matching
            # file, and the lead's collect took it (r1725, undone in 84a77c87).
            fails.append(f"{f}: a replay-checked file (no verdict at HEAD) changed and given a verdict that isn't "
                         "MATCH: only a MATCH may change it (git checkout -- " + f + ")")
        elif f in before_h and before_h[f] != v and not has_verdict(f):
            if rec.get(f, {}).get("key") == swap_key(f):
                swapped.append(f)
            else:
                fails.append(f"{f}: a replay-checked file's code changed: gate.py swap {f} (or undo)")
        elif f in src_new and not has_verdict(f):
            if rec.get(f, {}).get("key") == swap_key(f):
                swapped.append(f)
            else:
                fails.append(f"{f}: a new file that doesn't match: gate.py swap {f} (it must be SAME)")
    for f in src_new:
        if f not in after_h:
            fails.append(f"{f}: new, but linkhash.py built no code for it")
        elif first_line_claim(f)[0] == "NO MATCH":
            fails.append(f"{f}: a new file with a NO MATCH verdict: a written function that doesn't match carries "
                         "no verdict (it is replay-checked: gate.py swap)")

    files = verdict_files()
    if affected is None:
        print("match_check over every verdict file...", flush=True)
        after = match_all(files)
    else:
        part = [f for f in files if f in affected]
        print(f"match_check over {len(part)} verdict file(s) the change can touch...", flush=True)
        kept = set(files) - affected
        after = {k: tuple(v) for k, v in state["match"].items() if k.split(" ")[0] in kept}
        after.update(match_all(part))
    before = {k: (v[0], v[1] if v[0] == "NO MATCH" else None) for k, v in state["match"].items()}
    status = {}
    for key in sorted(set(before) | set(after)):
        f = key.split(" ")[0]
        b, a = before.get(key, ("-", None)), after.get(key, ("-", None))
        if a[0] == "BROKEN" or (a[0] == "-" and b[0] != "-"):
            fails.append(f"{key}: {a[0]} after, {b[0]} before")
            continue
        if b[0] == "MATCH" and a[0] != "MATCH":
            # The owner's rule (2026-11-19): a forced match's trick goes even when the plain C doesn't match;
            # allowed with --lead --unforce when the trick was there at HEAD, is gone now, and the file's first
            # line gives the new count.
            if a[0] == "NO MATCH" and lead and unforce and f in src_changed and forced_at_head(f) \
                    and not forced_now(f) and claim_for(key) == ("NO MATCH", a[1]):
                print(f"  (allowed with --lead --unforce: {key} loses its compiler trick and is {a[1]} words off, "
                      "as its first line says)")
                status[key] = ("UNFORCED", b, a)
            else:
                fails.append(f"{key}: REGRESSED: matched before, {a[0]} {a[1] or ''} now")
        elif f in src_changed or b != a:
            if a[0] == "MATCH" and b[0] != "MATCH":
                s = "NEW MATCH"
            elif a[0] == b[0] == "NO MATCH" and a[1] is not None and b[1] is not None:
                s = "IMPROVED" if a[1] < b[1] else "SAME" if a[1] == b[1] else "WORSE"
            else:
                s = "SAME" if a == b else f"{b[0]} -> {a[0]}"
            status[key] = (s, b, a)
            # A lead's header change may cost a non-matching file a few words (2026-11-12, batch r103's
            # particle_burst_add order): allowed only with --lead, a changed header, and the file's own first
            # line already giving the new count, so the cost is written down where the file is.
            # A lead's behaviour fix (a constant or a step our C had wrong, verified against the original) may
            # cost a non-matching file a few words too (2026-11-14, batch r761's particle_missile_exhaust): allowed
            # with --lead and --behaviour-fix, on the same terms.
            if s == "WORSE" and f in src_changed and lead and (inc_changed or behaviour_fix) \
                    and claim_for(key) == ("NO MATCH", a[1]):
                print(f"  (allowed with --lead: {key} is {a[1] - b[1]} words further off, as its first line says)")
            elif s == "WORSE" and f in src_changed and lead and unforce and forced_at_head(f) \
                    and not forced_now(f) and claim_for(key) == ("NO MATCH", a[1]):
                # The owner's rule of 2026-11-19 holds for a file that didn't match either (2026-11-20): its tricks
                # go, and the file's first line gives the new count.
                print(f"  (allowed with --lead --unforce: {key} loses its compiler trick and is {a[1] - b[1]} words "
                      "further off, as its first line says)")
            elif s == "WORSE" and f in src_changed:
                fails.append(f"{key}: WORSE ({b[1]} -> {a[1]} words differ): restore it (git checkout -- {f})")
    for key, (v, w) in after.items():
        f = key.split(" ")[0]
        if not os.path.exists(f):
            continue
        claim, n = claim_for(key)
        if claim != v and not (claim == "NO MATCH" and v == "WRONG ADDRESS"):
            fails.append(f"{f}: its first line says {claim}, match_check.py says {v} (scripts/verdict.py {f})")
        elif f in src_changed and v == "NO MATCH" and n is not None and n != w:
            fails.append(f"{f}: its first line says {n} words differ, match_check.py says {w} (scripts/verdict.py {f})")
        elif f in src_changed and unclosed(f):
            fails.append(f"{f}: its verdict's parenthesis is never closed: close it after the reason")

    names = run([sys.executable, os.path.join(HERE, "names_check.py")])
    for line in sorted(set(names.stdout.splitlines()) - set(state["names"].splitlines())):
        fails.append(f"names_check.py, new: {line}")
    if names.stderr.strip():  # it stopped with an error: its lines say nothing
        fails.append(f"names_check.py failed: {names.stderr.strip().splitlines()[-1]}")
    new_root = sorted(set(root_files()) - set(state["root"]))
    if new_root:
        fails.append("new files at the filesystem root (a helper's scratch?): " + " ".join("/" + f for f in new_root))
    if port_state() != state["port"]:
        warns.append(f"the port's checkout ({PORT}) changed since the snapshot: check no helper touched it")

    lines = [""]
    for key, (s, b, a) in sorted(status.items(), key=lambda kv: kv[1][0]):
        lines.append(f"  {s:10} {key}  ({b[0]} {b[1] or ''} -> {a[0]} {a[1] or ''})")
    for f in swapped:
        lines.append(f"  SWAP SAME  {f}  (replay-checked, " + ("new" if f in src_new else "its code changed")
                     + "; gate.py swap found it SAME)")
    n_match = sum(v[0] == "MATCH" for v in after.values())
    lines.append(f"\n{n_match} of {len(after)} match; headers changed: {len(inc_changed)}; results: {len(res_changed)}"
                 + (f"; docs: {len(doc_changed)}" if lead else ""))
    lines += ["WARN " + w for w in warns] + ["FAIL " + f for f in fails]
    report = "\n".join(lines)
    print(report)
    result = {"fingerprint": fp, "passed": not fails, "lead": bool(lead), "snapshot": state["head"],
              "when": datetime.datetime.now().isoformat(timespec="seconds"), "report": report,
              "status": status, "src": src_changed, "inc": inc_changed, "res": res_changed, "docs": doc_changed,
              "new": src_new, "swapped": swapped,
              "match": after, "names": names.stdout}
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
        do_commits(status, result["src"], [tuple(x) for x in result["inc"]], result["res"], model,
                   result.get("new", []), result.get("swapped", []))
    if clean():
        write_state(head(), result["match"], result["names"], os.path.join(SNAP, "linkhash-after.txt"))
        print(f"snapshot at {head()[:7]}, from this check (no second run)")
    else:
        left = " ".join(p for _, p in changed_paths() if not p.startswith("build/"))
        print(f"not snapshotted: the tree still has changes ({left}): put them back or commit them, then "
              "gate.py snapshot")
    return 0


def git_commit(msg, paths, model):
    body = msg + f"\n\nWritten by a helper ({model}); checked by research/matching-run/gate.py.\n\n" \
                 + COAUTHOR
    run(["git", "add", "--"] + paths)
    r = run(["git", "commit", "-q", "-m", body, "--"] + paths)
    if r.returncode:
        sys.exit(f"git commit failed for {paths}: {r.stderr}")


def do_commits(status, src_changed, inc_changed, res_changed, model, src_new=(), swapped=()):
    n = 0
    batch_of = {f: b for b, _, f, _ in work_rows()}
    if inc_changed:
        labels = sorted({pass_label(batch_of.get(f, "")) for f in src_changed}) or ["matching pass 2"]
        git_commit(f"headers: {' and '.join(labels)}'s declarations", [p for _, p in inc_changed], model)
        n += 1
    keep = set()
    for f in sorted(src_new):
        if f in swapped:
            name = os.path.basename(f)[:-2]
            git_commit(f"{name}: written, SAME on the replays (swap_check.py --reaching), the writing run", [f], model)
            keep.add(f)
            n += 1
    for key, (s, b, a) in sorted(status.items()):
        f, name = key.split(" ")
        if f not in src_changed or f in keep:
            continue
        if s == "NEW MATCH" and f in src_new:
            git_commit(f"{name}: written, MATCH (match_check.py), the writing run", [f], model)
        elif s == "NEW MATCH" and batch_of.get(f, "").startswith("r"):
            git_commit(f"{name}: MATCH (match_check.py), so every path of it is proven (it was SAME on the replays' "
                       "paths only)", [f], model)
        elif s == "NEW MATCH":
            git_commit(f"{name}: MATCH (match_check.py), {pass_label(batch_of.get(f, ''))}", [f], model)
        elif s == "IMPROVED":
            git_commit(f"{name}: closer, NO MATCH ({a[1]} words differ, was {b[1]}), "
                       f"{pass_label(batch_of.get(f, ''))}", [f], model)
        else:
            continue
        keep.add(f)
        n += 1
    rest = [f for f in src_changed if f not in keep]
    if res_changed:
        for d in PASSES:
            mine = [p for p in res_changed if p.startswith(d + "/")]
            if mine:
                git_commit(f"{LABELS[d]}: the helpers' results", mine, model)
                n += 1
    print(f"committed {n}" + (f"; left uncommitted (no better than before): {' '.join(rest)}" if rest else ""))


def self_check(files):
    """A helper's quick check of its own files: verdicts, first lines, banned lines."""
    bad = 0
    res = match_all(files)
    untracked = {p for st, p in changed_paths() if st == "??"}
    for key, (v, w) in sorted(res.items()):
        f = key.split(" ")[0]
        claim, n = claim_for(key)
        ok = claim == v and (v != "NO MATCH" or n is None or n == w)
        if f in untracked and v in ("NO MATCH", "WRONG ADDRESS") and claim == "?":
            ok = True   # the writing run: a new file that doesn't match carries no verdict (swap_check judges it)
            print(f"{key}: {v} ({w} words differ); no verdict: a new file, judged by swap_check.py --reaching "
                  "(it must say SAME)")
            continue
        if f not in untracked and claim == "?" and v != "MATCH":
            changed_here = bool(run(["git", "diff", "--name-only", "HEAD", "--", f]).stdout.strip())
            if changed_here:
                print(f"{key}: a replay-checked file, changed, and it doesn't match ({v}): put it back exactly "
                      f"(cp build/pass2/NNN/{os.path.basename(f)}.orig {f})")
                bad += 1
            else:
                print(f"{key}: {v}; a replay-checked file, unchanged: OK")
            continue
        if claim == "?" and v == "MATCH":
            print(f"{key}: MATCH; no verdict on its first line  <- scripts/verdict.py --adopt {f} --why \"...\"")
            bad += 1
            continue
        if f in untracked and claim == "NO MATCH":
            print(f"{key}: a new file with a NO MATCH verdict: take the verdict out (it is judged by swap_check)")
            bad += 1
            continue
        open_paren = unclosed(f)
        print(f"{key}: {v}{'' if w is None else f' ({w} words differ)'}; first line says {claim}"
              f"{'' if n is None else f' {n}'}{'' if ok else '  <- FIX THE FIRST LINE (scripts/verdict.py ' + f + ')'}"
              f"{'  <- CLOSE THE VERDICT PARENTHESIS' if open_paren else ''}")
        bad += (not ok) + open_paren
    for f in files:
        for name in sorted(new_uninit(f)):
            print(f"{f}: cc1 says `{name}' might be used uninitialized, and HEAD's version has no such warning: "
                  "a local read before it is set (r1871)"); bad += 1
        for line in stacked_asm(added_lines(f, f in untracked)):
            print(f"{f}: the same asm nudge three or more times in a row (r1861): {line.strip()[:100]}"); bad += 1
        for line in added_lines(f, f in untracked):
            for why in banned_hits(f, line):
                print(f"{f}: {why}: {line.strip()[:100]}"); bad += 1
            if DECL.match(line):
                print(f"{f}: a declaration in a .c file (one prototype, in include/): {line.strip()[:100]}"); bad += 1
    print("self check: " + ("OK" if not bad else f"{bad} to fix"))
    return 1 if bad else 0


def batch(nnn):
    rows = [r for r in work_rows() if r[0] == nnn]
    if not rows:
        sys.exit(f"gate.py batch: no rows for batch {nnn} in {pass_dir(nnn)}/work.tsv")
    if nnn.startswith("w"):
        for b, name, f, _ in rows:
            have = os.path.exists(f)
            r = match_all([f]).get(f"{f} {name}", ("?", None)) if have else None
            print(f"{name}  {f}  " + ("not written yet" if not have else
                  f"written: {r[0]}{'' if r[1] is None else f' {r[1]} words differ'}"))
        return 0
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
    (three-way, against the version the helper's tree started from, proposal/BASE, written by `collect`; else the
    snapshot's: so a change made since is kept), proposal/src/*.c copied over src/,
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
        start = open(os.path.join(d, "BASE")).read().strip() if os.path.exists(os.path.join(d, "BASE")) \
            else state["head"]
        b = run(["git", "show", f"{start}:{mine}"])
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


TREES = os.path.join(REPO, "build", "trees")
LINKS = ("compilers", "wineprefix32", ".pi")   # what git doesn't track and a tree needs: linked, not copied
TREE_NAME = re.compile(r"[A-Za-z0-9][A-Za-z0-9_.-]*$")


def git(*args, cwd=None):
    r = run(["git"] + (["-C", cwd] if cwd else []) + list(args))
    if r.returncode:
        sys.exit(f"gate.py: git {' '.join(args)} failed: {r.stderr.strip()}")
    return r.stdout


def main_checkout(what):
    if os.path.isfile(os.path.join(REPO, ".git")):
        sys.exit(f"gate.py {what}: run it in the main checkout, not in a tree")


def tree(names):
    """A checkout of its own for each helper: a git worktree, build/trees/NAME, at this checkout's HEAD, with the
    toolchain and Pi's settings linked in (LINKS; .git/info/exclude keeps the links out of git status). Helpers in
    one checkout overwrote each other's output and left files no batch owned (2026-11-09); in a tree a helper
    can't touch another's files, and whatever it changes is its own. Prints each tree's path: a helper's working
    directory. `collect` brings the work back."""
    main_checkout("tree")
    if not names:
        sys.exit("gate.py tree NAME [NAME ...]: a name per helper (its batch's number)")
    for name in names:
        if not TREE_NAME.match(name):
            sys.exit(f"gate.py tree: {name!r} is no name for a directory (letters, digits, . _ -)")
        if os.path.lexists(os.path.join(TREES, name)):
            sys.exit(f"gate.py tree: build/trees/{name} is there already: gate.py collect {name}, or gate.py drop "
                     f"{name}")
    dirty = run(["git", "status", "--porcelain", "--", "src", "include", "scripts", "research"]).stdout.strip()
    if dirty:
        print("WARN this checkout has changes the trees won't have (a tree starts at HEAD):\n" + dirty)
    exclude = os.path.join(REPO, ".git", "info", "exclude")
    have = open(exclude).read().splitlines() if os.path.exists(exclude) else []
    new = [f"/{link}" for link in LINKS if f"/{link}" not in have]
    if new:
        with open(exclude, "a") as f:
            f.write("# gate.py tree: a helper's tree links these in from the main checkout\n" + "\n".join(new) + "\n")
    base = head()
    os.makedirs(TREES, exist_ok=True)
    for name in names:
        path = os.path.join(TREES, name)
        git("worktree", "add", "--detach", "-q", path, base)
        for link in LINKS:
            if os.path.lexists(os.path.join(REPO, link)):
                os.symlink(os.path.join(REPO, link), os.path.join(path, link))
        with open(path + ".base", "w") as f:
            f.write(base + "\n")
        print(path)
    return 0


def tree_names(names, what):
    if not names:
        names = sorted(n for n in os.listdir(TREES) if os.path.isdir(os.path.join(TREES, n))) \
            if os.path.isdir(TREES) else []
    for name in names:
        if not os.path.isdir(os.path.join(TREES, name)) or not os.path.exists(os.path.join(TREES, name + ".base")):
            sys.exit(f"gate.py {what}: no tree build/trees/{name} (gate.py tree made none by that name)")
    return names


def remove_tree(name):
    path = os.path.join(TREES, name)
    git("worktree", "remove", "--force", path)
    os.remove(path + ".base")


def collect(names):
    """Brings each tree's work into this checkout, then removes the tree (every tree when none is named). A file
    the tree changed or added is copied here; one this checkout changed too since the tree was made (another
    tree's work on the same header, the lead's) is merged three ways against the tree's start. What can't be
    taken (a conflict, a deleted file, a new file that is here already with other contents) is said, its tree's
    version kept in build/gate/collect/NAME/, and the exit is 1. A tree's build/pass2/ (scratch files, a header
    proposal) comes over too; the rest of its build/ goes with it. Then `check` judges the lot, as before."""
    main_checkout("collect")
    names = tree_names(names, "collect")
    if not names:
        print("no trees to collect")
        return 0
    bad = 0
    for name in names:
        path = os.path.join(TREES, name)
        base = open(path + ".base").read().strip()
        took, merged, problems = [], [], []
        if git("rev-parse", "HEAD", cwd=path).strip() != base:
            print(f"WARN {name}: its helper committed in the tree (the rules: no git command that changes "
                  "anything); what the commits changed is taken as its work")
        changed = [tuple(line.split("\t", 1)) for line in
                   git("diff", "--name-status", "--no-renames", base, cwd=path).splitlines()]
        changed += [("??", p) for p in git("ls-files", "--others", "--exclude-standard", cwd=path).splitlines()]

        def keep(p):
            dst = os.path.join(SNAP, "collect", name, p)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copy(os.path.join(path, p), dst)
            return f"its version is in build/gate/collect/{name}/{p}"

        for st, p in sorted(changed, key=lambda c: c[1]):
            theirs = os.path.join(path, p)
            if st == "D":
                problems.append(f"{p}: deleted in the tree: not taken")
                continue
            their = open(theirs, "rb").read()
            mine = open(p, "rb").read() if os.path.exists(p) else None
            if mine == their:
                continue
            was = subprocess.run(["git", "show", f"{base}:{p}"], capture_output=True)
            if st == "??" or was.returncode:
                if mine is not None:
                    problems.append(f"{p}: new in the tree, and here already with other contents: {keep(p)}")
                    continue
                os.makedirs(os.path.dirname(p) or ".", exist_ok=True)
                shutil.copy(theirs, p)
                took.append(p)
            elif mine is None:
                problems.append(f"{p}: changed in the tree, deleted here: {keep(p)}")
            elif mine == was.stdout:
                shutil.copyfile(theirs, p)
                took.append(p)
            else:
                os.makedirs(os.path.join(SNAP, "collect", name), exist_ok=True)
                start = os.path.join(SNAP, "collect", name, "merge-base")
                with open(start, "wb") as f:
                    f.write(was.stdout)
                m = subprocess.run(["git", "merge-file", "-p", p, start, theirs], capture_output=True)
                if m.returncode and p.startswith("include/") and only_added(was.stdout, mine) \
                        and only_added(was.stdout, their):
                    # the writing run: two trees added declarations at the same spot of a header; both additions
                    # are kept (names_check.py and the rebuild in `check` catch a duplicate or a clash). A change
                    # to a line that was there stays a conflict.
                    m = subprocess.run(["git", "merge-file", "-p", "--union", p, start, theirs], capture_output=True)
                    if not m.returncode:
                        m.stdout, dups = drop_repeated_declarations(m.stdout, was.stdout)
                        print(f"WARN {name}: {p}: additions at the same spot as another tree's, both kept "
                              "(--union): read the merged lines")
                        for line in dups:
                            print(f"  dropped, the same line is already above:  {line}")
                os.remove(start)
                if m.returncode:
                    problems.append(f"{p}: its change conflicts with one made here since the tree's start: {keep(p)}")
                    continue
                with open(p, "wb") as f:
                    f.write(m.stdout)
                merged.append(p)
        scratch = os.path.join(path, "build", "pass2")
        if os.path.isdir(scratch):
            # Symlinks are left out: a helper's scratch folder that linked to its tree's root (r479, 2026-11-13)
            # made the copy follow build/ into itself without end (11 GB before the time limit stopped it).
            shutil.copytree(scratch, os.path.join("build", "pass2"), dirs_exist_ok=True,
                            ignore=lambda d, names: [n for n in names if os.path.islink(os.path.join(d, n))])
            # A proposal's headers are whole files from this tree's start: `propose` merges against that commit
            # (2026-11-12: against the snapshot's, a header line changed since read as the helper changing it back).
            for prop in glob.glob(os.path.join(scratch, "*", "proposal")):
                with open(os.path.join("build", "pass2", os.path.relpath(prop, scratch), "BASE"), "w") as f:
                    f.write(base + "\n")
        remove_tree(name)
        print(f"{name}: {len(took)} taken" + (f", {len(merged)} merged with a change made here" if merged else "")
              + (": " + " ".join(took + merged) if took or merged else ""))
        for line in problems:
            print(f"  NOT TAKEN  {line}")
        bad += bool(problems)
    print("next: gate.py check" + (" (first see to what was not taken)" if bad else ""))
    return 1 if bad else 0


DECLARATION = re.compile(rb"^\s*(extern\s|typedef\s|#define\s|[A-Za-z_][\w \t\*]*\(.*\)\s*;\s*$|[A-Za-z_][\w \t\*\[\]]*;\s*$)")


def drop_repeated_declarations(text, base):
    """After a --union merge: two trees often added the same declaration line. Drops a one-line declaration (it
    ends in ';', or is a #define) that is the same, byte for byte, as a line above it, if the merge base didn't
    already have it twice, with the comment lines right above it that the base didn't have. Only lines outside
    any braces count. Returns (the text, the dropped lines). A declaration over several lines, or two that differ,
    stays for names_check.py and the rebuild in `check` to report."""
    in_base = {}
    for line in base.splitlines():
        in_base[line] = in_base.get(line, 0) + 1
    seen, out, dropped = {}, [], []
    depth, in_comment = 0, False  # the brace depth: only top-level lines count (struct fields and the lines of
    for line in text.splitlines(keepends=True):  # an inline function repeat on purpose)
        key = line.rstrip(b"\r\n")
        bare = key.strip()
        top = depth == 0
        code, i = b"", 0
        while i < len(key):
            if in_comment:
                j = key.find(b"*/", i)
                if j < 0:
                    break
                in_comment, i = False, j + 2
            elif key.startswith(b"/*", i):
                in_comment, i = True, i + 2
            elif key.startswith(b"//", i):
                break
            else:
                code, i = code + key[i:i + 1], i + 1
        depth = max(0, depth + code.count(b"{") - code.count(b"}"))
        if top and bare and DECLARATION.match(key) and (bare.endswith(b";") or bare.startswith(b"#define")) \
                and seen.get(key, 0) >= max(1, in_base.get(key, 0)):
            # its comment goes with it: the comment lines right above, if the merge base didn't have them
            while out and out[-1].strip().startswith((b"/*", b"*", b"//")) and out[-1].rstrip(b"\r\n") not in in_base:
                dropped.append(out.pop().strip().decode(errors="replace"))
            dropped.append(bare.decode(errors="replace"))
            continue
        seen[key] = seen.get(key, 0) + 1
        out.append(line)
    return b"".join(out), dropped


def only_added(base, new):
    """Whether `new` (bytes) is `base` with lines added and none changed or taken out."""
    sm = difflib.SequenceMatcher(None, base.splitlines(), new.splitlines(), autojunk=False)
    return all(op in ("equal", "insert") for op, *_ in sm.get_opcodes())


def drop(names):
    """Removes trees without taking anything from them (a helper that failed, a tree made by mistake)."""
    main_checkout("drop")
    if not names:
        sys.exit("gate.py drop NAME [NAME ...]")
    for name in tree_names(names, "drop"):
        remove_tree(name)
        print(f"build/trees/{name}: removed, nothing taken")
    return 0


if __name__ == "__main__":
    cmds = ("snapshot", "check", "self", "batch", "swap", "restore-unfinished", "propose", "tree", "collect", "drop")
    if len(sys.argv) < 2 or sys.argv[1] not in cmds:
        sys.exit(__doc__)
    cmd, rest = sys.argv[1], sys.argv[2:]
    if cmd == "snapshot":
        snapshot()
    elif cmd == "check":
        model = os.environ.get("GATE_MODEL", "DeepSeek V4.1 Flash")
        lead = rest[rest.index("--lead") + 1] if "--lead" in rest else None
        sys.exit(check("--commit" in rest, model, lead, "--full" in rest, "--behaviour-fix" in rest,
                       "--unforce" in rest))
    elif cmd == "self":
        sys.exit(self_check(rest))
    elif cmd == "batch":
        sys.exit(batch(rest[0]))
    elif cmd == "swap":
        sys.exit(swap(rest))
    elif cmd == "restore-unfinished":
        sys.exit(restore_unfinished())
    elif cmd == "tree":
        sys.exit(tree(rest))
    elif cmd == "collect":
        sys.exit(collect(rest))
    elif cmd == "drop":
        sys.exit(drop(rest))
    else:
        why = rest[rest.index("--why") + 1] if "--why" in rest else None
        sys.exit(propose(rest[0], why))
