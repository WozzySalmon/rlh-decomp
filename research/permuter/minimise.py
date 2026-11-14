"""minimise.py NAME [NAME ...]: the least of a permuter's try that still makes every word match.

A try stacks every change the permuter happened to make on the way (automap_free_room_buffers: seven new
variables), and most do nothing. This takes the try's changes one group of lines at a time (the differences
between the permuter's own rewriting of base.c and the try) and drops every group the match doesn't need (delta
debugging: each candidate is built by the function's compile.sh and counted by permute.py's judge). What is left
is printed as a diff, and the try in research/permuter/tries/NAME.c is replaced by the smaller one.

For a function whose best try (build/permuter/NAME/, from permute.py's results) has no word differing. The change
is still made in src/NAME.c by hand: the diff is in the permuter's formatting, macros expanded.
"""
import difflib
import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import permute  # noqa: E402


def before(d):
    """The permuter's own rewriting of base.c, which its tries start from: debug_source.c, written by its --debug
    run in the function's directory (permute.py's base_score)."""
    path = os.path.join(d, "debug_source.c")
    if not os.path.exists(path):
        permute.base_score(d)
    with open(path) as f:
        return f.readlines()


def applied(base, tried, ops, chosen):
    """BASE's lines with the changes numbered in CHOSEN made (OPS: every difflib opcode from BASE to TRIED)."""
    out, k = [], 0
    for tag, i1, i2, j1, j2 in ops:
        if tag == "equal":
            out += base[i1:i2]
        else:
            out += tried[j1:j2] if k in chosen else base[i1:i2]
            k += 1
    return out


def least(n, holds):
    """A subset of range(N) that HOLDS and from which no single member can go (ddmin)."""
    keep, parts = list(range(n)), 2
    while len(keep) >= 2:
        size = max(1, len(keep) // parts)
        chunks = [keep[i:i + size] for i in range(0, len(keep), size)]
        for chunk in chunks:
            if holds(chunk):
                keep, parts = chunk, 2
                break
        else:
            for chunk in chunks:
                rest = [x for x in keep if x not in chunk]
                if rest and holds(rest):
                    keep, parts = rest, max(parts - 1, 2)
                    break
            else:
                if parts >= len(keep):
                    break
                parts = min(len(keep), parts * 2)
    return keep


def minimise(name):
    rows = permute.read_results()
    row = rows.get(name)
    if not row or str(row.get("words_best")) != "0" or not row.get("best"):
        print(f"== {name}: no try with every word matching in permute.py's results")
        return 1
    out = os.path.join(permute.REPO, row["best"])
    d = os.path.dirname(out)
    base = before(d)
    with open(os.path.join(out, "source.c")) as f:
        tried = f.readlines()
    ops = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, base, tried, autojunk=False).get_opcodes():
        if tag == "insert":      # each added line on its own: a declaration nothing uses can then go
            ops += [("insert", i1, i1, j, j + 1) for j in range(j1, j2)]
        else:
            ops.append((tag, i1, i2, j1, j2))
    n = sum(tag != "equal" for tag, *_ in ops)
    builds = 0

    def holds(chosen):
        nonlocal builds
        builds += 1
        path = os.path.join(d, "minimise.c")
        with open(path, "w") as f:
            f.writelines(applied(base, tried, ops, set(chosen)))
        obj = permute.build(d, path)
        return obj is not None and permute.words_off(obj, name) == 0

    if not holds(range(n)):
        print(f"== {name}: the whole try doesn't match when built again")
        return 1
    if holds([]):
        print(f"== {name}: the permuter's rewriting of base.c matches with no change of the try's: the "
              f"formatting alone did it (compare base.c with {os.path.relpath(d, permute.REPO)}/minimise.c)")
        return 1
    keep = least(n, holds)
    small = applied(base, tried, ops, set(keep))
    diff = [line for line in difflib.unified_diff(base, small, "the file's code, as the permuter writes it",
                                                  "the least that matches", n=2)]
    print(f"== {name}: {len(keep)} of the try's {n} changes are needed ({builds} builds)")
    sys.stdout.writelines(diff[2:])
    text = permute.function_text("".join(small), name)
    if text:
        os.makedirs(permute.TRIES, exist_ok=True)
        with open(os.path.join(permute.TRIES, name + ".c"), "w") as f:
            f.write(f"/* {name}: the least of decomp-permuter's try that matches the original word for word "
                    f"(minimise.py), where {row['file']} had {row['words_before']} words differing.\n"
                    " * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it "
                    "shows is made in the src file\n * by hand (research/permuter/README.md). */\n" + text)
    return 0


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    codes = []
    for fn in sys.argv[1:]:
        codes.append(minimise(fn))
        shutil.rmtree(permute.scratch_dir(fn), ignore_errors=True)   # its builds' folder (permute.py, scratch_dir)
    sys.exit(max(codes))
