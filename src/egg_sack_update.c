/* egg_sack_update 0x12f118: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the dispatch is the
 * original's goto chain (a branch per state, bodies out of line in 2, 5, 6 order) on an unsigned state).
 * Egg sack state machine. State 2 waits for its clip, then falls (5); 5 runs egg_sack_fall; 6 runs egg_sack_burst.
 * The first sack of the table ticks the global timer down by 1/30 (verified). */
#include "egg.h"

void egg_sack_update(Actor *sack)
{
    unsigned int state = ACTOR_STATE(sack);

    /* The dispatch needs its gotos: each test jumps forward, and the compiler puts the bodies after the whole
     * dispatch in 2, 5, 6 order (verified). A plain if/else chain puts each body inline and 38 words differ. */
    if (state == 2)
        goto clip;
    if (state < 3)
        goto out;
    if (state == 5)
        goto fall;
    if (state == 6)
        goto burst;
    goto out;
clip:
    if (actor_clip_done(sack))
        ACTOR_STATE(sack) = 5;
    goto out;
fall:
    egg_sack_fall(sack);
    goto out;
burst:
    egg_sack_burst(sack);
out:
    if (egg_sack_table[0].sack == sack)
        egg_drop_timer = egg_drop_timer - 1.0f / 30.0f;
}
