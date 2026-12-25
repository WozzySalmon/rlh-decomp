#!/bin/bash
# land.sh "MESSAGE" FILE...: check.sh (every file, every test), then commit the files with the status, and push. Stops at a failure
"$(dirname "$0")/check.sh" || exit 1
cd /root/projects/rlh/rlh-decomp; M="$1"; shift
git commit -qm "$M

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>" -- "$@" research/status.md && git push -q; git status -sb
