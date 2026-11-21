"""verdict.py SRC.c [SRC.c ...] [--why TEXT] [--reason TEXT] [--check] [--adopt]: sets each file's verdict from
match_check.py.

The verdict is the start of the file's comment, after `NAME 0xADDRESS: ` (the matching run's brief):
    byte for byte the original's (match_check.py: MATCH, DATE[, WHY]).
    UNCHECKED (match_check.py: NO MATCH, N words differ, ours X words, original Y; WHAT STILL DIFFERS).
It may run on over several comment lines; the new one is written on the first line, in its place.

    --why TEXT     on a new MATCH, what made it match (`since ...`), after the date
    --reason TEXT  on a NO MATCH, what still differs (default: the reason the file already gives)
    --check        change nothing; list the files whose verdict disagrees with match_check.py (exit 1 if any)
    --adopt        only the files with no verdict (written for the replays, checked by swap_check.py): one whose
                   every function matches as it is gets the MATCH verdict (`..., DATE, adopted`), so every path of
                   it is proven and gate.py keeps it matching; the others are left as they are. With --check:
                   lists the ones that match and don't say so. `verdict.py --adopt src/*.c` is safe at any time.
                   With --why TEXT, TEXT stands in the verdict in place of `adopted` (the writing run's new files,
                   2026-11-11: `--adopt src/NAME.c --why "written"`).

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
RESULT = re.compile(r"^(\S+\.c): (\w+): (MATCH|NO MATCH|WRONG ADDRESS|UNCHECKED ADDRESS|BROKEN)"
                    r"(?: \((\d+) word\(s\) differ, ours (\d+) words, original (\d+))?")


def check_lines(files):
    """match_check.py's output over the files, as lines."""
    r = subprocess.run([sys.executable, os.path.join(HERE, "match_check.py"), "-j", "20"] + files,
                       capture_output=True, text=True)
    return r.stdout.splitlines() + r.stderr.splitlines()


def results(files, lines=None):
    """{file: (verdict, differ, ours, original)} from match_check.py (its lines, when the caller has them)."""
    out = {}
    for line in check_lines(files) if lines is None else lines:
        m = RESULT.match(line)
        if m:
            f, _, v, d, o, g = m.groups()
            out[os.path.normpath(f)] = (v, *(int(x) if x else None for x in (d, o, g)))
        elif ": BROKEN" in line and line.split(":")[0].endswith(".c"):
            out[os.path.normpath(line.split(":")[0])] = ("BROKEN", None, None, None)
    return out


def each_function(lines):
    """{file: [the verdict of each function it defines]} from match_check.py's lines: a file matches when all do."""
    out = {}
    for line in lines:
        m = RESULT.match(line)
        if m:
            out.setdefault(os.path.normpath(m.group(1)), []).append(m.group(3))
        elif ": BROKEN" in line and line.split(":")[0].endswith(".c"):
            out.setdefault(os.path.normpath(line.split(":")[0]), []).append("BROKEN")
    return out


COUNT = re.compile(r"NO MATCH, (\d+) word(?:s|\(s\))? differs?(?:, ours (\d+) words, original (\d+))?")
HEAD = re.compile(r"/\* \w+(?: 0x[0-9a-fA-F]+)?: ")


def find(text):
    """(start, end, kind, reason, count) of the verdict in the file's text, or None. kind: MATCH or NO MATCH; end
    (and reason) None when its parenthesis is never closed; count: the NO MATCH's number as written."""
    head = HEAD.match(text)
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


def adopted(text, today, why=None):
    """A file's text with the MATCH verdict put after `NAME 0xADDRESS: `, for a file that has none; None when it
    doesn't start that way. The comment's own text follows as the matching run's files have it: on the next line
    of a comment that runs over several, after a space in a one-line one, its first word capitalised when it is a
    plain word: `a`, or two letters or more with nothing else in it (not a name such as `v` or `anim_update`)."""
    head = HEAD.match(text)
    if not head:
        return None
    i = head.end()
    rest = text[i:]
    if re.match(r"(?:a|[a-z]{2,})[ ,:;]", rest):
        rest = rest[0].upper() + rest[1:]
    stop = text.find("*/", i)
    several = "\n" in text[i:stop if stop != -1 else len(text)]
    return (text[:i] + f"byte for byte the original's (match_check.py: MATCH, {today}, {why or 'adopted'})."
            + ("\n * " if several else " ") + rest)


def adopt(files, check, why=None):
    """--adopt: see the docstring. Exit 1 when a file is BROKEN, gives no result or can't be written; with --check,
    when one matches and doesn't say so."""
    todo = []
    for f in files:
        with open(f, encoding="utf-8", newline="") as fh:
            if find(fh.read()) is None:
                todo.append(f)
    if not todo:
        print("every file has a verdict: nothing to adopt")
        return 0
    per = each_function(check_lines(todo))
    today = datetime.date.today().isoformat()
    done = left = bad = 0
    for f in todo:
        vs = per.get(f)
        if not vs or "BROKEN" in vs:
            print(f"{f}: " + ("BROKEN in the match build" if vs else "no result from match_check.py")
                  + ": left as it is")
            bad += 1
        elif any(v != "MATCH" for v in vs):
            if "NO MATCH" not in vs:
                print(f"{f}: WRONG ADDRESS (every word matches): left as it is")
            left += 1
        elif check:
            print(f"{f}: matches, and its first line doesn't say so (verdict.py --adopt {f})")
            bad += 1
        else:
            with open(f, encoding="utf-8", newline="") as fh:
                new = adopted(fh.read(), today, why)
            if new is None:
                print(f"{f}: matches, but doesn't start with `/* NAME 0xADDRESS: `: write its verdict by hand")
                bad += 1
                continue
            with open(f, "w", encoding="utf-8", newline="") as fh:
                fh.write(new)
            print(f"{f}: MATCH: written (adopted)")
            done += 1
    print(f"{done} adopted; {left} of the {len(todo)} files without a verdict don't match and stay as they are")
    return 1 if bad else 0


def words(n):
    return f"{n} word differs" if n == 1 else f"{n} words differ"


def main():
    args = sys.argv[1:]
    why = reason = None
    check = "--check" in args
    adopting = "--adopt" in args
    args = [a for a in args if a not in ("--check", "--adopt")]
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
    if adopting:
        sys.exit(adopt(files, check, why))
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
        if v in ("BROKEN", "WRONG ADDRESS", "UNCHECKED ADDRESS"):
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
