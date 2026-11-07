/* egg_sack_update 0x12f118: egg sack state machine. State 2 waits for its clip, then falls (5); 5 runs egg_sack_fall; 6 runs egg_sack_burst. The first sack of the table ticks the global timer down by 1/30 (verified). */
#include "egg.h"

void egg_sack_update(Actor *sack)
{
    int state = ACTOR_STATE(sack);

    if (state == 2) {
        if (actor_clip_done(sack))
            ACTOR_STATE(sack) = 5;
    } else if (state >= 3) {
        if (state == 5)
            egg_sack_fall(sack);
        else if (state == 6)
            egg_sack_burst(sack);
    }
    if (egg_sack_table[0].sack == sack)
        egg_drop_timer = egg_drop_timer - 1.0f / 30.0f;
}
