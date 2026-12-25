#!/bin/bash
# errs.sh FILE: every error the match build gives
MATCH_BUILD=1 /root/projects/rlh/rlh-decomp/scripts/build.sh $1 /tmp/errs.o 2>&1 | sed 's/.*\.c:/line /' | head -${2:-30}
