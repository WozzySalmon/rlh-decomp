/* holo_target_lower 0x1304e0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Lowers a holo target: state 3, bit 31 set in
 * its body's wall_kind bit 31 (hidden, inferred) and a play-once clip: 0x68, or
 * 0x3f when `hit` is non-zero. */
#include "gameplay.h"
#include "body.h"

void holo_target_lower(Actor *actor, int hit)
{
    ACTOR_STATE(actor) = 3;
    ((Body *)ACTOR_BODY(actor))->wall_kind |= 0x80000000;
    if (hit == 0)
        actor_start_clip(actor, 0x68, 2);
    else
        actor_start_clip(actor, 0x3f, 2);
}
