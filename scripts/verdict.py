"""verdict.py SRC.c [SRC.c ...] [--why TEXT] [--reason TEXT] [--check]: sets each file's verdict from match_check.py.

The verdict is the start of the file's comment, after `NAME 0xADDRESS: ` (the matching run's brief):
    byte for byte the original's (match_check.py: MATCH, DATE[, WHY]).
    UNCHECKED (match_check.py: NO MATCH, N words differ, ours X words, original Y; WHAT STILL DIFFERS).
It may run on over several comment lines; the new one is written on the first line, in its place.

    --why TEXT     on a new MATCH, what made it match (`since ...`), after the date
    --reason TEXT  on a NO MATCH, what still differs (default: the reason the file already gives)
    --check        change nothing; list the files whose verdict disagrees with match_check.py (exit 1 if any)

On a new MATCH the old reason is dropped and printed: read the rest of the comment for text about it. A file that
matched and no longer does is left as it is and reported (exit 1). BROKEN and WRONG ADDRESS are reported, not
written. (2026-11-09: the lead rewrote these by hand after every header change, twice leaving stale text.)
"""
import datetime
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
RESULT = re.compile(r"^(\S+\.c): (\w+): (MATCH|NO MATCH|WRONG ADDRESS|BROKEN)"
                    r"(?: \((\d+) word\(s\) differ, ours (\d+) words, original (\d+))?")


def results(files):
    """{file: (verdict, differ, ours, original)} from match_check.py."""
    r = subprocess.run([sys.executable, os.path.join(HERE, "match_check.py"), "-j", "20"] + files,
                       capture_output=True, text=True)
    out = {}
    for line in r.stdout.splitlines() + r.stderr.splitlines():
        m = RESULT.match(line)
        if m:
            f, _, v, d, o, g = m.groups()
            out[os.path.normpath(f)] = (v, *(int(x) if x else None for x in (d, o, g)))
        elif ": BROKEN" in line and line.split(":")[0].endswith(".c"):
            out[os.path.normpath(line.split(":")[0])] = ("BROKEN", None, None, None)
    return out


COUNT = re.compile(r"NO MATCH, (\d+) word(?:s|\(s\))? differs?(?:, ours (\d+) words, original (\d+))?")


def find(text):
    """(start, end, kind, reason, count) of the verdict in the file's text, or None. kind: MATCH or NO MATCH; end
    (and reason) None when its parenthesis is never closed; count: the NO MATCH's number as written."""
    head = re.match(r"/\* \w+(?: 0x[0-9a-fA-F]+)?: ", text)
    if not head:
        return None
    i = head.end()
    m = re.compile(r"byte for byte the original's[^(\n]*\(|UNCHECKED \(").match(text, i)
    if not m:
        return None
    kind = "NO MATCH" if m.group(0).startswith("UNCHECKED") else "MATCH"
    stop = text.find("*/", i)
    depth, j = 0, m.end() - 1
    while j < stop:
        if text[j] == "(":
            depth += 1
        elif text[j] == ")":
            depth -= 1
            if depth == 0:
                break
        j += 1
    c = COUNT.search(text, i, stop) if kind == "NO MATCH" else None
    count = int(c.group(1)) if c and c.start() < i + 80 else None
    if j >= stop:
        return i, None, kind, None, count
    inner = re.sub(r"\s*\n\s*\*\s?", " ", text[m.end():j])
    end = j + 1
    if text.startswith(".", end):
        end += 1
    reason = inner.split(";", 1)[1].strip() if kind == "NO MATCH" and ";" in inner else ""
    return i, end, kind, reason, count


def words(n):
    return f"{n} word differs" if n == 1 else f"{n} words differ"


def main():
    args = sys.argv[1:]
    why = reason = None
    check = "--check" in args
    args = [a for a in args if a != "--check"]
    for opt in ("--why", "--reason"):
        if opt in args:
            k = args.index(opt)
            val = args[k + 1]
            del args[k:k + 2]
            if opt == "--why":
                why = val
            else:
                reason = val
    files = [os.path.normpath(a) for a in args]
    if not files:
        sys.exit(__doc__)
    res = results(files)
    today = datetime.date.today().isoformat()
    bad = 0
    for f in files:
        if f not in res:
            print(f"{f}: no result from match_check.py"); bad += 1
            continue
        v, d, ours, orig = res[f]
        text = open(f).read()
        at = find(text)
        if at is None:
            print(f"{f}: no verdict found after `NAME 0xADDRESS: `"); bad += 1
            continue
        i, end, kind, old_reason, count = at
        if v in ("BROKEN", "WRONG ADDRESS"):
            print(f"{f}: {v}: not written"); bad += 1
            continue
        unclosed = end is None
        if v == "MATCH" and kind == "MATCH":
            print(f"{f}: MATCH (unchanged)" + ("; its parenthesis is never closed" if unclosed else ""))
            bad += unclosed
            continue
        if v == "NO MATCH" and kind == "MATCH":
            print(f"{f}: REGRESSED: its verdict says MATCH, match_check.py says NO MATCH ({d}): left as it is")
            bad += 1
            continue
        if check:
            if kind != v or count != d:
                print(f"{f}: says {kind}{'' if count is None else f' ({count})'}, match_check.py says {v}"
                      f"{'' if d is None else f' ({d})'}"); bad += 1
            elif unclosed:
                print(f"{f}: {v} ({d}), but its verdict's parenthesis is never closed: close it after the reason")
                bad += 1
            continue
        if v == "NO MATCH" and reason is None:
            c = COUNT.search(text, i, i + 400)
            if c and c.start() < i + 80:      # only the numbers change: in place, the reason as it is
                new = f"NO MATCH, {words(d)}, ours {ours} words, original {orig}"
                if c.group(0) == new:
                    print(f"{f}: NO MATCH ({d}) (unchanged)")
                    continue
                open(f, "w").write(text[:c.start()] + new + text[c.end():])
                print(f"{f}: NO MATCH ({d} words differ, was {count}): written")
                continue
        if unclosed:
            print(f"{f}: its verdict's parenthesis is never closed: fix it by hand"); bad += 1
            continue
        if v == "MATCH":
            new = "byte for byte the original's (match_check.py: MATCH, " + today + (f", {why}" if why else "") + ")."
        else:
            new = f"UNCHECKED (match_check.py: NO MATCH, {words(d)}, ours {ours} words, original {orig}; " \
                  f"{reason or old_reason or 'what still differs: open'})."
        rest = text[end:]
        if not rest.startswith(("\n", " ")):
            rest = " " + rest
        open(f, "w").write(text[:i] + new + rest)
        print(f"{f}: {v}{'' if d is None else f' ({d} words differ)'}: written")
        if v == "MATCH" and old_reason:
            print(f"    dropped: {old_reason}\n    (read the rest of the comment for text about it)")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
