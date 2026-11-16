/* actors_update_all 0x18e338: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Updates the actors of every kind but 0xb, then ticks the animations. */
#include "actor_update.h"
#include "actor_kind.h"

void actors_update_all(void)
{
    int kind;

    for (kind = 0; kind <= 0x50; kind++) {
        if (kind != KIND_CAMERA)
            actors_update_kind(kind);
    }
    anim_tick();
}
