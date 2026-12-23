"""try_remove.py: the clean-up pass's removal of matching tricks (2026-11-16).

For each src file that says MATCH: takes out its empty asm statements one at a time, then its register pins (the
`register` and the `asm("$N")` go; the variable stays), each kept only when match_check.py still says MATCH.
Prints one line a file: what went, what had to stay. Comments that mention a removed trick are not touched: listed
for the lead to fix by hand."""
import glob
import multiprocessing
import os
import re
import subprocess

os.chdir("/root/projects/rlh-decomp")
env = dict(os.environ, RLH_DATA="/root/projects/RLH PS2/RLH - Run Like Hell (USA)",
           RLH_PORT="/root/projects/run_like_hell_bevy")
ASM_LINE = re.compile(r'^[ \t]*(?:__asm__|asm)[ \t]*(?:__volatile__|volatile)?[ \t]*\(""[^;\n]*\);[^\n]*\n', re.M)
PIN = re.compile(r'\bregister[ \t]+([^;=\n]*?)[ \t]*(?:__asm__|asm)[ \t]*\("\$\w+"\)')


def matches(f):
    r = subprocess.run(["python3", "scripts/match_check.py", f], env=env, capture_output=True, text=True)
    out = r.stdout.strip().split("\n")
    return bool(out) and all(": MATCH" in l for l in out if l.startswith(f + ":"))


def work(f):
    text = open(f).read()
    if not matches(f):
        return f, "not MATCH before: skipped", 0, 0, 0, 0
    removed_asm = kept_asm = removed_pin = kept_pin = 0
    for kind, pat in (("asm", ASM_LINE), ("pin", PIN)):
        i = 0
        while True:
            ms = list(pat.finditer(text))
            if i >= len(ms):
                break
            m = ms[i]
            new = text[:m.start()] + ("" if kind == "asm" else m.group(1)) + text[m.end():]
            open(f, "w").write(new)
            if matches(f):
                text = new
                if kind == "asm":
                    removed_asm += 1
                else:
                    removed_pin += 1
            else:
                open(f, "w").write(text)
                i += 1
                if kind == "asm":
                    kept_asm += 1
                else:
                    kept_pin += 1
    return f, "", removed_asm, kept_asm, removed_pin, kept_pin


if __name__ == "__main__":
    files = sorted(f for f in glob.glob("src/*.c")
                   if (ASM_LINE.search(open(f).read()) or PIN.search(open(f).read())))
    with multiprocessing.Pool(20) as pool:
        for f, note, ra, ka, rp, kp in pool.imap_unordered(work, files):
            print(f"{f}\t{note or 'ok'}\tasm removed {ra} kept {ka}\tpins removed {rp} kept {kp}", flush=True)
