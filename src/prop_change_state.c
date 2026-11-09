/* prop_change_state 0x12c4c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message data word 3 of 31 or 40 (verified) restarts the prop's clip 0x68: with mode 2050 when the clip is not
 * already 0x68, else 66. */
#include "gameplay.h"

void prop_change_state(Actor *actor, void *data)
{
    int kind = ((int *)data)[3];

    if (kind == 31 || kind == 40) {
        if (actor->anim->clip != 0x68)
            actor_start_clip(actor, 0x68, 2050);
        else
            actor_start_clip(actor, 0x68, 66);
    }
}
