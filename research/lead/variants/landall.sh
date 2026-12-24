#!/bin/bash
# landall.sh "message": commit the changed tracked files under include/ and src/ (a header change with its users)
cd /root/projects/rlh/rlh-decomp; f=$(git diff --name-only -- include src); [ -n "$f" ] && git commit -qm "$1

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>" -- $f; git status --short
