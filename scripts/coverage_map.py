"""coverage_map.py [--updates N] [--out research/coverage-map]: how much of
each game function the savestate replays reach.

Replays every usable savestate (none held out) and every playthrough
snapshot (pressing the player's recorded input) through the level update
(`level_change` 0x1adc70), as `swap_check.py` does, keeping coverage marks
over the game code (0x100008 to 0x1eb748), and tabulates per function: the
instructions run, the conditional branches seen going both ways, and the
savestates that reach it. Writes OUT.tsv (every game function) and OUT.md
(the summary). What it can't show: anything outside the level update's
calls (the main loop, the camera, rendering, menus, loading).
"""
import argparse
import collections
import glob
import multiprocessing
import os
import re
import time

import numpy as np

import swap_check as sc
from paths import REPO

GAME = (0x100008, 0x1EB748)
MODE = sc.MODE    # the front-end mode: 0 play, 2 a menu is up (the port's frontend-rules.md, verified)
NOTES = os.path.join(REPO, "docs", "research", "function-notes.tsv")
SIZES = ((256, "under 256 B"), (1024, "256 B to 1 KB"), (1 << 30, "over 1 KB"))


def replay(job):
    """One savestate replayed alone, with marks over the game code."""
    state, updates = job
    t0 = time.time()
    case = sc.state_case(state)
    ram, vu_r = sc.case_start(case)
    e = sc.machine(ram, vu_r)
    pressed = sc.case_input(e, case)
    mode = e.r32(MODE)
    e.cover(*GAME)
    marks, stop, n, closed = bytes(e.marks), None, 0, 0
    for n in range(updates):
        stop = sc.update(e, case, pressed)
        if stop:
            break
        marks = bytes(e.marks)   # only whole updates count
        if sc.paused(e, mode, pressed):
            n, stop = n + 1, "paused"
            break
        if pressed:
            closed += pressed.follow(e)
    else:
        n = updates
    return {"state": state, "updates": n, "stop": stop, "paused": mode == 2, "marks": marks, "closed": closed,
            "draw_stop": getattr(e, "draw_stop", None),
            "seconds": round(time.time() - t0, 1)}


def port_citations():
    """The identifiers and hex addresses the port's Rust code mentions."""
    words, addrs = set(), set()
    for path in glob.glob(os.path.join(REPO, "crates", "**", "*.rs"), recursive=True):
        with open(path, errors="replace") as f:
            text = f.read()
        words.update(re.findall(r"\b[a-z_][a-z0-9_]*\b", text))
        addrs.update(int(a, 16) for a in re.findall(r"\b0x([0-9a-fA-F]{6})\b", text))
    return words, addrs


def notes():
    """{address: (part, note)} from the port's function notes."""
    out = {}
    with open(NOTES) as f:
        next(f)
        for line in f:
            p = line.rstrip("\n").split("\t")
            if len(p) >= 5:
                out[int(p[0], 16)] = (p[2], p[4])
    return out


def size_class(nbytes):
    return next(label for limit, label in SIZES if nbytes < limit)


def tabulate(results, symbols):
    marks = [np.frombuffer(r["marks"], np.uint8) for r in results]
    merged = np.bitwise_or.reduce(marks) if marks else np.zeros(0, np.uint8)
    words, addrs = port_citations()
    note = notes()
    rows = []
    for start, name in symbols.functions:
        if not GAME[0] <= start < GAME[1]:
            continue
        end = min(symbols.end(start), GAME[1])
        c = sc.coverage(merged, GAME[0], start, end, sc.elf_words(start, end))
        k = (start - GAME[0]) // 4
        reached_by = [r["state"] for r, m in zip(results, marks) if m[k] & 1]
        part, what = note.get(start, ("", ""))
        rows.append({
            "address": start, "name": name, "bytes": 4 * c["instructions"],
            "instructions": c["instructions"], "ran": c["ran"],
            "branches": c["branches"], "both_ways": c["both_ways"], "one_way": len(c["one_way"]),
            "states": len(reached_by), "reached_by": reached_by,
            "cited": name in words or start in addrs, "part": part, "note": what,
        })
    return rows


def write_tsv(rows, path):
    cols = ["address", "name", "bytes", "instructions", "ran", "branches", "both_ways", "one_way",
            "states", "cited", "part", "reached_by"]
    with open(path, "w") as f:
        f.write("\t".join(cols) + "\n")
        for r in rows:
            v = dict(r, address=f"{r['address']:#x}", cited="yes" if r["cited"] else "",
                     reached_by=",".join(r["reached_by"]))
            f.write("\t".join(str(v[c]) for c in cols) + "\n")


def pct(a, b):
    return f"{100 * a / b:.0f}%" if b else "-"


def write_md(rows, results, updates, seconds, path, tsv):
    reached = [r for r in rows if r["states"]]
    full = [r for r in reached if r["ran"] == r["instructions"] and r["both_ways"] == r["branches"]]
    instr = sum(r["instructions"] for r in rows)
    ran = sum(r["ran"] for r in rows)
    out = [f"# Coverage map ({time.strftime('%Y-%m-%d')})", "",
           f"Made by `scripts/coverage_map.py`: every usable savestate (none held out) and every "
           f"playthrough snapshot (`RUN/NAME`, pressing the player's recorded input) replayed "
           f"for {updates} updates through the level update (`level_change` 0x1adc70), in "
           f"{seconds:.0f} s. Per function: `{os.path.basename(tsv)}`. A function counts as reached "
           f"when its first instruction ran in a whole update; the words after its last `jr ra` "
           f"and delay slot are not counted.", "",
           "## In short", "",
           f"- **{len(reached)} of {len(rows)} game functions are reached** "
           f"({pct(sum(r['bytes'] for r in reached), sum(r['bytes'] for r in rows))} of the game code's bytes); "
           f"{len(full)} of them completely (every instruction, every branch both ways).",
           f"- {ran} of {instr} game-code instructions run ({pct(ran, instr)}).",
           f"- Reached functions: {sum(r['ran'] for r in reached)} of "
           f"{sum(r['instructions'] for r in reached)} instructions run "
           f"({pct(sum(r['ran'] for r in reached), sum(r['instructions'] for r in reached))}), "
           f"{sum(r['both_ways'] for r in reached)} of {sum(r['branches'] for r in reached)} branches both ways "
           f"({pct(sum(r['both_ways'] for r in reached), sum(r['branches'] for r in reached))}).", "",
           "## By size", "",
           "| Size | Functions | Reached | Fully covered | Instructions run, of the reached |",
           "|---|---|---|---|---|"]
    for _, label in SIZES:
        g = [r for r in rows if size_class(r["bytes"]) == label]
        gr = [r for r in g if r["states"]]
        gf = [r for r in gr if r in full]
        out.append(f"| {label} | {len(g)} | {len(gr)} | {len(gf)} | "
                   f"{pct(sum(r['ran'] for r in gr), sum(r['instructions'] for r in gr))} |")
    out += ["", "## By part (the port's notes)", "",
            "Cited: the port's Rust code names the function or its address.", "",
            "| Part | Functions | Reached | Cited by the port | Cited and reached |", "|---|---|---|---|---|"]
    for part in sorted({r["part"] for r in rows}):
        g = [r for r in rows if r["part"] == part]
        out.append(f"| {part or '(not in the notes)'} | {len(g)} | {sum(1 for r in g if r['states'])} | "
                   f"{sum(1 for r in g if r['cited'])} | {sum(1 for r in g if r['cited'] and r['states'])} |")
    out += ["", "## The savestates", "",
            "A savestate taken with a menu, help box or thought up (the front-end mode 0x41045c = 2) "
            "replays nearly nothing: `level_change` skips the world while it is 2, and only the "
            "front-end, outside the level update, closes it. A playthrough's replay closes a "
            "menu its update opened where the PS2's trace shows it closed (Menus closed: "
            "`replay_trace.Input.follow`); a savestate's replay without recorded input ends where "
            "a menu opens (Stopped: paused)." + (
                " Each update is followed by the draw pass (SWAP_DRAW=0: not); where the "
                "interpreter can't follow one, the case goes on without drawing (Drawing stopped: "
                "where, and the game's update count then)." if sc.DRAW else ""), "",
            "| Savestate | Updates | Functions reached | Only this one reaches | Menu up | Menus closed | Stopped |"
            + (" Drawing stopped |" if sc.DRAW else ""),
            "|---|---|---|---|---|---|---|" + ("---|" if sc.DRAW else "")]
    only = collections.Counter(r["reached_by"][0] for r in rows if r["states"] == 1)
    for res in results:
        n = sum(1 for r in rows if res["state"] in r["reached_by"])
        out.append(f"| {res['state']} | {res['updates']} | {n} | {only[res['state']]} | "
                   f"{'yes' if res['paused'] else ''} | {res['closed'] or ''} | {res['stop'] or ''} |"
                   + (f" {res['draw_stop'] or ''} |" if sc.DRAW else ""))
    big = sorted((r for r in reached if r["ran"] < r["instructions"]),
                 key=lambda r: r["instructions"] - r["ran"], reverse=True)[:25]
    out += ["", "## Reached, with the most left unrun", "",
            "| Function | Bytes | Run | Branches both ways | Savestates |", "|---|---|---|---|---|"]
    out += [f"| `{r['name']}` {r['address']:#x} | {r['bytes']} | {r['ran']}/{r['instructions']} | "
            f"{r['both_ways']}/{r['branches']} | {r['states']} |" for r in big]
    unreached = sorted((r for r in rows if not r["states"] and r["cited"]), key=lambda r: -r["bytes"])[:40]
    out += ["", "## Cited by the port, never reached (the largest 40)", "",
            "What the level-update replays can't test: called from outside the level update (the "
            "main loop, the camera, rendering, menus, loading), or by play the savestates don't hold "
            "(shooting, a fight, a door).", "",
            "| Function | Bytes | Part | Note (the port's, mostly inferred) |", "|---|---|---|---|"]
    out += [f"| `{r['name']}` {r['address']:#x} | {r['bytes']} | {r['part']} | {r['note'][:110]} |"
            for r in unreached]
    with open(path, "w") as f:
        f.write("\n".join(out) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--updates", type=int, default=600)
    ap.add_argument("--state", action="append", help="a savestate (repeat); default: every usable one")
    ap.add_argument("--out", default=os.path.join(sc.ROOT, "research", "coverage-map"))
    ap.add_argument("--jobs", type=int)
    a = ap.parse_args()
    states = sc.check_states(a.state or sc.usable_states())
    t0 = time.time()
    for run in {s.rpartition("/")[0] for s in states} - {""}:
        sc.run_input(run)   # the cache, made once before the workers read it
    with multiprocessing.get_context("fork").Pool(a.jobs or min(len(states), os.cpu_count() or 1)) as pool:
        results = pool.map(replay, [(s, a.updates) for s in states])
    seconds = time.time() - t0
    rows = tabulate(results, sc.Symbols())
    write_tsv(rows, a.out + ".tsv")
    write_md(rows, results, a.updates, seconds, a.out + ".md", a.out + ".tsv")
    print(f"{sum(1 for r in rows if r['states'])} of {len(rows)} game functions reached; "
          f"{a.out}.md, {a.out}.tsv ({seconds:.0f} s)")


if __name__ == "__main__":
    main()
