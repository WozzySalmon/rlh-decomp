"""adiff.py SRC [FN]: an aligned view of how SRC's functions differ from the original's.

match_check.py counts the words that differ in place, so one missing or extra instruction early in a function makes
every later word count as different. This lines the two instruction lists up first (difflib over the instructions,
with the fields relocations fill masked) and prints, per function that does not match: the in-place count, the
aligned count (the instructions that really differ), and with FN only the regions that differ.

Example: boss_bfg_phase2 was 499 words off in place but 24 aligned (2026-11-21)."""
import difflib
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def norm(s):
    return re.sub(r'0x[0-9a-f]+|-?\d+(?=\()', 'N', s)


def functions(src):
    out = subprocess.run([sys.executable, os.path.join(HERE, 'match_check.py'), src, '--show'],
                         capture_output=True, text=True).stdout
    cur, rows = None, {}
    for line in out.splitlines():
        m = re.match(r'\S+: (\w+): NO MATCH \((\d+) word.*original (\d+)', line)
        if m:
            cur = m.group(1)
            rows[cur] = [int(m.group(2)), int(m.group(3)), [], []]
            continue
        m = re.match(r'[! ] ([0-9a-f]{4,})  ours (.*?)\s{2,}target (.*)$', line)
        if m and cur:
            if m.group(2).strip():
                rows[cur][2].append(m.group(2).strip())
            if m.group(3).strip():
                rows[cur][3].append(m.group(3).strip())
    return rows


def main(argv):
    if not argv:
        print(__doc__)
        return 2
    src, only = argv[0], (argv[1] if len(argv) > 1 else None)
    for name, (inplace, total, ours, target) in functions(src).items():
        if only and name != only:
            continue
        sm = difflib.SequenceMatcher(None, [norm(x) for x in ours], [norm(x) for x in target], autojunk=False)
        ops = [op for op in sm.get_opcodes() if op[0] != 'equal']
        aligned = sum(max(i2 - i1, j2 - j1) for _, i1, i2, j1, j2 in ops) + max(0, total - len(target))
        print(f'{name}: {inplace} in place, {aligned} aligned')
        if not only:
            continue
        for tag, i1, i2, j1, j2 in ops:
            print(f'--- {tag} ours +{i1 * 4:#x}..+{i2 * 4:#x}  original +{j1 * 4:#x}..+{j2 * 4:#x}')
            for k in range(max(i2 - i1, j2 - j1)):
                a = ours[i1 + k] if i1 + k < i2 else ''
                b = target[j1 + k] if j1 + k < j2 else ''
                print(f'   {a:40s} {b}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
