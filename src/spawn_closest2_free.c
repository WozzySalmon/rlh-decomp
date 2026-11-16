/* spawn_closest2_free 0x17ca28: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * stops the effect zone's running effect (particles too) if there is one, and clears the handle (verified from the
 * words). */
#include "effect.h"

void spawn_closest2_free(Actor *actor)
{
    EffectZoneData *z = EFFECT_ZONE_DATA(actor);

    if (z->handle != 0) {
        effect_stop(z->handle, 0);
        z->handle = 0;
    }
}
