#!/bin/sh
# second near-miss permuter run (2026-11-14): three new helper near misses from their best files, then every
# earlier row that came closer and is at most 25 words off, going on from its best try. Low priority, 6 threads.
cd /root/projects/rlh-decomp
run() { nice -n 10 python3 research/permuter/permute.py run "$1" --seconds 900 -j 6 --from "$2"; }
run tweaker_set_creature_stat build/nearstart2/tweaker_set_creature_stat.c
run vec2_rotate_toward build/nearstart2/vec2_rotate_toward.c
run spline_halley_nearest build/nearstart2/spline_halley_nearest.c
nice -n 10 python3 research/permuter/permute.py batch --continue --within 25 --seconds 900 -j 6
