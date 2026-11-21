"""adiff.py SRC [FN]: an aligned view of how SRC's functions differ from the original's.

match_check.py counts the words that differ in place, so one missing or extra instruction early in a function makes
every later word count as different. This lines the two instruction lists up first (difflib over the instructions
with every number taken out, so a relocated field can't stop two instructions lining up), then compares each pair
it lined up word for word, masking only the fields our relocations fill (as match_check.py does) and a branch's
offset (an instruction more or less in between moves it; the in-place count still has it). It prints, per
function that does not match: the in-place count, the aligned count (the instructions that really differ), and
with FN only the regions that differ.

The words are the ones match_check.py's verdict compared (its DETAIL), so a function its AT_FN siblings follow
or whose jump-table cases come after it is seen whole (2026-11-21: this read cmp.py's text, which stopped at the
first symbol's length and left decimal %lo values unmasked).

Example: boss_bfg_phase2 was 499 words off in place but 23 aligned (2026-11-21)."""
import difflib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import cmp  # noqa: E402
import match_check as mc  # noqa: E402

NUMBER = re.compile(r"(?<![\w$.])-?(?:0x[0-9a-f]+|\d+)")


def is_branch(w):
    """A conditional or relative branch: its offset follows from what lies between it and its target."""
    op = w >> 26
    return op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (op in (17, 18) and (w >> 21) & 31 == 8)


def shape(text):
    """An instruction's text with its numbers taken out: what lines up."""
    return NUMBER.sub("N", text)


def functions(src):
    """{name: (in-place count, ours, kinds, target)} for each function of SRC that doesn't match."""
    mc.DETAIL = {}
    mc.check_one((src, False))
    out = {}
    for name, (ours, kinds, target, matched) in mc.DETAIL.items():
        if matched:
            continue
        bad, _, _ = mc.compare(ours, kinds, target, len(target))
        out[name] = (len(bad), list(ours), kinds, list(target))
    return out


def aligned(ours, kinds, target):
    """(count of instructions that differ, [(tag, i1, i2, j1, j2)] of the regions that differ, texts)."""
    od, td = cmp.dis_all(ours) if ours else [], cmp.dis_all(target) if target else []
    sm = difflib.SequenceMatcher(None, [shape(x) for x in od], [shape(x) for x in td], autojunk=False)
    ops, count = [], 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            ops.append((tag, i1, i2, j1, j2))
            count += max(i2 - i1, j2 - j1)
            continue
        # lined up: the same instruction but for its numbers; a number no relocation fills must be equal too
        run = None
        for k in range(i2 - i1):
            m = mc.MASK.get(kinds.get(i1 + k), 0xFFFFFFFF)
            if is_branch(ours[i1 + k]):
                m &= 0xFFFF0000          # an instruction more or less between it and its target moves the offset
            if (ours[i1 + k] & m) != (target[j1 + k] & m):
                count += 1
                run = run or [i1 + k, j1 + k]
                continue
            if run:
                ops.append(("operand", run[0], i1 + k, run[1], j1 + k)); run = None
        if run:
            ops.append(("operand", run[0], i2, run[1], j2))
    return count, sorted(ops, key=lambda o: o[1]), (od, td)


def main(argv):
    if not argv:
        print(__doc__)
        return 2
    src, only = argv[0], (argv[1] if len(argv) > 1 else None)
    for name, (inplace, ours, kinds, target) in functions(src).items():
        if only and name != only:
            continue
        count, ops, (od, td) = aligned(ours, kinds, target)
        print(f"{name}: {inplace} in place, {count} aligned")
        if not only:
            continue
        for tag, i1, i2, j1, j2 in ops:
            print(f"--- {tag} ours +{i1 * 4:#x}..+{i2 * 4:#x}  original +{j1 * 4:#x}..+{j2 * 4:#x}")
            for k in range(max(i2 - i1, j2 - j1)):
                a = od[i1 + k] if i1 + k < i2 else ""
                b = td[j1 + k] if j1 + k < j2 else ""
                print(f"   {a:40s} {b}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
