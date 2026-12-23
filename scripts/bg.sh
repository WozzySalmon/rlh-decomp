#!/bin/bash
# bg.sh NAME COMMAND [ARGS...]: run a long job (a gate check, a replay check, a commit and push) as a systemd
# service, so it outlives the shell that started it (2026-11-13).
#
# A service starts with an almost empty environment: no HOME, so git can't find /root/.gitconfig and its GitHub
# login (`gh auth git-credential`), and a push fails with "could not read Username"; and no RLH_DATA or RLH_PORT,
# so match_check.py and swap_check.py find no disc and no port. This sets all three.
#
# The job runs in the repository root. Its output goes to build/bg/NAME.log; when it ends, build/bg/NAME.done
# holds "exit N". Wait on that file, not on a process name:
#     scripts/bg.sh w60 sh -c 'python3 research/matching-run/gate.py check --commit && git push'
#     until [ -f build/bg/w60.done ]; do sleep 60; done; cat build/bg/w60.done
set -e
[ $# -ge 2 ] || { echo "usage: scripts/bg.sh NAME COMMAND [ARGS...]" >&2; exit 2; }
name=$1; shift
root=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$root/build/bg"
rm -f "$root/build/bg/$name.done"
: "${RLH_DATA:=/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)}"
: "${RLH_PORT:=/root/projects/rlh/run_like_hell_bevy}"
# the job's words, quoted for the inner shell
job=$(printf '%q ' "$@")
systemd-run --unit="rlh-$name" --collect --working-directory="$root" \
    --setenv=HOME="${HOME:-/root}" --setenv=RLH_DATA="$RLH_DATA" --setenv=RLH_PORT="$RLH_PORT" \
    --setenv=PATH="$PATH" \
    /bin/bash -c "$job > '$root/build/bg/$name.log' 2>&1; echo \"exit \$?\" > '$root/build/bg/$name.done'"
echo "running as rlh-$name; log build/bg/$name.log, then build/bg/$name.done"
