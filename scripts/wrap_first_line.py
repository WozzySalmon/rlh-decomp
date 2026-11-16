"""wrap_first_line.py [--check] [--width W] [SRC ...]: wraps each src file's long first comment line (2026-11-16, the
clean-up pass).

A file's comment starts `/* NAME 0xADDRESS: ` and its verdict, and the matching run's helpers put the reason for
the verdict on that same line, often several hundred characters long. This tool breaks that one line into comment
lines of at most W characters (default 115), at spaces. Only the first line changes; the lines after it stay as
they are. Comments only: the compiled code can't change.

What stays on the first line, because the tools read it from there (gate.py, own_fix.py, permute.py, status.py):
the head and the verdict up to its date (`match_check.py: MATCH, 2026-11-15,`), or up to the count
(`UNCHECKED (match_check.py: NO MATCH, 59 words differ,`). The verdict's parentheses may run over several lines:
scripts/verdict.py reads them that way.

With no SRC, every src/*.c. --check: change nothing; list the files it would change, exit 1 when there is one.
"""
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import verdict as verdict_tool  # noqa: E402

KEEP = re.compile(r"^/\* \w+(?: 0x[0-9a-fA-F]+)?: (?:byte for byte the original's \(match_check\.py: MATCH, "
                  r"[0-9-]+,?|UNCHECKED \(match_check\.py: NO MATCH, \d+ word(?:s|\(s\))? differs?,?)?")


def wrap(text, width):
    """TEXT with its first line wrapped, or None when the first line is short enough or isn't a comment's."""
    nl = text.find("\n")
    first, rest = (text, "") if nl < 0 else (text[:nl], text[nl:])
    if len(first) <= width or not first.startswith("/*"):
        return None
    closes = first.rstrip().endswith("*/")
    body = first.rstrip()[:-2].rstrip() if closes else first.rstrip()
    m = KEEP.match(body)
    lead = m.group(0).rstrip() if m else "/*"
    at = verdict_tool.find(body + " */")  # (it stops at the comment's end)
    parts = [body[len(lead):]]
    if at and at[1] is not None and at[1] < len(body) and at[1] > len(lead):
        parts = [body[len(lead):at[1]], body[at[1]:]]  # the verdict, then the description on a line of its own
    lines, cur = [], lead
    for n, part in enumerate(parts):
        if n:
            lines.append(cur)
            cur = " *"
        for w in part.split():
            if len(cur) + 1 + len(w) <= width or cur in ("/*", " *"):
                cur += " " + w  # (a word longer than the width gets a line of its own)
            else:
                lines.append(cur)
                cur = " * " + w
    if cur in (lead, " *") and not lines:
        return None
    if closes:
        if len(cur) + 3 <= width:
            cur += " */"
        else:
            lines.append(cur)
            cur = " */"
    lines.append(cur)
    out = "\n".join(lines)
    return None if out == first else out + rest


def main(argv):
    check = "--check" in argv
    width = 115
    if "--width" in argv:
        width = int(argv[argv.index("--width") + 1])
    files = [a for a in argv if a.endswith(".c")] or sorted(glob.glob("src/*.c"))
    changed = []
    for f in files:
        with open(f, encoding="utf-8", newline="") as fh:
            text = fh.read()
        new = wrap(text, width)
        if new is None:
            continue
        changed.append(f)
        if not check:
            with open(f, "w", encoding="utf-8", newline="") as fh:
                fh.write(new)
    for f in changed:
        print(f)
    print(f"{len(changed)} file(s) {'to wrap' if check else 'wrapped'}", file=sys.stderr)
    return 1 if check and changed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
