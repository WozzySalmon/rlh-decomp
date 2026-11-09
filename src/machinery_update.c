/* machinery_update 0x129b60: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Counts the machinery's delay down; at zero starts the clip 0x6e (machine 0x52) or 0x2c (verified). The address-
 * taken local is there so GCC does not turn the two calls into tail calls, as the original's (verified: needed for
 * the match). */
#include "machinery.h"

void machinery_update(Actor *actor)
{
    MachineryData *d = MACHINERY_DATA(actor);
    int unused;
    int *keep = &unused;

    if (d->delay != 0) {
        d->delay--;
        if (d->delay == 0) {
            if (d->type == 0x52)
                actor_start_clip(actor, 0x6e, 1);
            else
                actor_start_clip(actor, 0x2c, 1);
        }
    }
}
