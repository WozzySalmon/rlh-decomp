"""linkhash.py OUT [SRC...]: each src file (all of src/ by default) built and linked as
swap_check.py links it, every name resolved to its address, and the md5 of the linked
bytes, one line each; BROKEN when it doesn't build or link.

For a change that should leave the built code alone (a rename, a header moved or merged,
a declaration's types): hash before and after, and diff. Names don't count, only code and
addresses, so a rename hashes the same and a wrong address doesn't. A file whose hash
changes needs swap_check.py again.

    python3 scripts/linkhash.py /tmp/before.txt
    ... edit ...
    python3 scripts/linkhash.py /tmp/after.txt && diff /tmp/before.txt /tmp/after.txt
"""
import contextlib
import glob
import hashlib
import io
import multiprocessing
import os
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
CALLED_FROM = os.getcwd()
sys.path.insert(0, HERE)
os.chdir(os.path.dirname(HERE))   # src paths are the repository's
import swap_check as sc  # noqa: E402

SYMBOLS = sc.Symbols()


def one(src):
    """'SRC HASH', or 'SRC BROKEN why'."""
    try:
        with tempfile.TemporaryDirectory() as work, contextlib.redirect_stderr(io.StringIO()):
            table, code, _ = sc.link(src, SYMBOLS, work)
        h = hashlib.md5()
        for name in sorted(table):
            h.update(f"{name} {table[name][0]:#x} {table[name][1]:#x}\n".encode())
        for addr, data in code:
            h.update(f"{addr:#x}".encode())
            h.update(data)
        return f"{src} {h.hexdigest()[:12]}"
    except BaseException as e:   # build.sh and link() exit through SystemExit
        why = str(e).splitlines()[0][:100] if str(e) else ""
        return f"{src} BROKEN {why}"


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    srcs = sys.argv[2:] or sorted(glob.glob("src/*.c"))
    with multiprocessing.Pool(min(20, os.cpu_count() or 1)) as pool:
        out = pool.map(one, srcs)
    with open(os.path.join(CALLED_FROM, sys.argv[1]), "w") as f:
        f.write("\n".join(out) + "\n")
    print(sum("BROKEN" in line for line in out), "broken of", len(out))


if __name__ == "__main__":
    main()
