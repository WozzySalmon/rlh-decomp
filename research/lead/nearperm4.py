"""The permuter again on the near misses, each from its kept try in research/permuter/tries/NAME.c (2026-11-15).

nearperm3 passed each try's source.c with --from, but setup() clears build/permuter/NAME/output-* before it reads
the file, so 40 of 41 starts were gone. Here each start is rebuilt: a fresh setup's base.c (the src file,
preprocessed, other functions cut to declarations) with the function replaced by the kept try's text, written to
build/permuter-starts/NAME/source.c (outside what setup clears), then run() from it as `batch --continue` does.
"""
import os
import sys

REPO = "/root/projects/rlh-decomp"
sys.path.insert(0, os.path.join(REPO, "research", "permuter"))
import permute  # noqa: E402


def start_text(name):
    d = permute.setup(name)
    base = open(os.path.join(d, "base.c")).read()
    tried = open(os.path.join(REPO, "research", "permuter", "tries", name + ".c")).read()
    tried = tried.split("*/\n", 1)[1]
    rest, pos = base, 0
    while True:
        m = permute.DEFINITION.search(rest, pos)
        if m is None:
            raise SystemExit(f"{name}: its definition isn't in base.c")
        depth, end = 1, m.end()
        while depth and end < len(rest):
            depth += {"{": 1, "}": -1}.get(rest[end], 0)
            end += 1
        if m.group(1) == name:
            return rest[:m.start()] + tried + rest[end:]
        pos = end


def main(names):
    rows = permute.read_results()
    for name in names:
        try:
            text = start_text(name)
        except SystemExit as e:
            print(f"{name}: no start ({e})", flush=True)
            continue
        where = os.path.join("build", "permuter-starts", name)
        os.makedirs(os.path.join(REPO, where), exist_ok=True)
        with open(os.path.join(REPO, where, "source.c"), "w") as f:
            f.write(text)
        # run() reads the earlier row's words_before and words_best, not just its best (2026-11-15: KeyError)
        try:
            row = permute.run(name, 900, 20, dict(rows[name], best=where))
        except Exception as e:  # one function's failure doesn't end the run
            print(f"{name}: the run failed ({e!r})", flush=True)
            continue
        rows = permute.read_results()
        rows[name] = row
        permute.write_results(rows)
        print(permute.say(row), flush=True)


if __name__ == "__main__":
    main([line.split("\t")[0] for line in open(os.path.join(REPO, "build", "lead", "nearperm3.list"))
          if line.strip() and not line.startswith("model_instance_setup")])
