#!/bin/bash
# remote.sh start HOST NAME | back HOST NAME: run a helper's batch on another machine (2026-11-16).
#   start: a tree for NAME here (gate.py tree), the checkout copied to HOST at this HEAD, and the same tree there.
#   back:  the files the helper changed or added in HOST's tree (and its scratch build/pass2/NAME/) copied into
#          this machine's tree, so `gate.py collect NAME` (collect_clean.sh) takes them as from any helper.
# HOST: think (root@100.109.200.52) or lap-boi (mrbigg@100.107.46.45). The other machine needs what
# think got on 2026-11-16: wine32, binutils-mips-linux-gnu, python3-numpy, Pi, the disc's SLUS_200.37, the
# port's scripts/, docs/ and local-reference/.
set -e
cd /root/projects/rlh-decomp
case "$2" in
    think)   R=root@100.109.200.52; H=/root ;;
    lap-boi) R=mrbigg@100.107.46.45; H=/home/mrbigg ;;
    *) echo "remote.sh: no host $2"; exit 2 ;;
esac
P=$H/projects/rlh-decomp
N=$3
export RLH_DATA="/root/projects/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/run_like_hell_bevy
case "$1" in
start)
    python3 research/matching-run/gate.py tree "$N" | tail -1
    rsync -a --delete --exclude=/.git/worktrees --exclude=/build/trees --exclude=/build/pass2 --exclude=/build/permuter --exclude=/build/speed \
        --exclude=/build/pads ./ "$R:$P/"
    ssh "$R" bash -s <<EOF2
cd $P && git worktree prune
export PATH=$H/.local/bin:\$PATH RLH_DATA="$H/projects/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=$H/projects/run_like_hell_bevy
python3 research/matching-run/gate.py tree $N | tail -1 && python3 research/matching-run/gate.py batch $N
EOF2
    # A retry ("retry from rNNN" in its work.tsv row): that batch's scratch C files too, since /build/pass2 isn't copied.
    FROM=$(grep -P "^$N\t" research/replay-match/work.tsv | grep -oP 'retry from \Kr[0-9a-z]+' | head -1)
    if [ -n "$FROM" ] && [ -d "build/pass2/$FROM" ]; then
        rsync -a --include='*/' --include='*.c' --include='*.txt' --include='*.md' --exclude='*' \
            "build/pass2/$FROM/" "$R:$P/build/pass2/$FROM/" && echo "copied build/pass2/$FROM (C files)"
    fi
    ;;
back)
    echo "test -d $P/build/trees/$N" | ssh "$R" bash -s || { echo "remote.sh: no tree $N on $2 (the helper's work is gone)"; exit 1; }
    files=$(echo "cd $P/build/trees/$N && git status --porcelain --untracked-files=all -- src include research | sed 's/^...//'" | ssh "$R" bash -s)
    for f in $files; do
        mkdir -p "build/trees/$N/$(dirname "$f")"
        scp -q "$R:$P/build/trees/$N/$f" "build/trees/$N/$f"
        echo "back: $f"
    done
    mkdir -p "build/pass2/$N"
    rsync -a "$R:$P/build/trees/$N/build/pass2/$N/" "build/pass2/$N/" 2>/dev/null || true
    echo "cd $P && (python3 research/matching-run/gate.py drop $N >/dev/null 2>&1 || git worktree remove --force build/trees/$N)" | ssh "$R" bash -s || true
    ;;
*) echo "remote.sh start|back HOST NAME"; exit 2 ;;
esac
