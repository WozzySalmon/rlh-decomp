/* range_raise_random 0x1307b8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, adopted).
 * Picks one of the range's targets that is in
 * state 0 (down) at random and sends it message 1 (raise). Returns 1 if it
 * sent one, 0 if none was down. */
#include "gameplay.h"
#include "rand.h"

int range_raise_random(Actor *range)
{
    int down[16];
    int n = 0, i, pick;

    for (i = 0; i < range_target_count; i++) {
        if (ACTOR_STATE(range_targets[i].actor) == 0)
            down[n++] = i;
    }
    if (n == 0)
        return 0;
    pick = rand_short() % n;
    actor_send_message(range_targets[down[pick]].actor, range, MSG_START, 0, 0);
    return 1;
}
