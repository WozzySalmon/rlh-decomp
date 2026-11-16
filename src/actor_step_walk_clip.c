/* actor_step_walk_clip 0x1988d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Plays a clip (mode 0x11) unless it is the one playing, then steps forward by speed. */
#include "npc.h"

void actor_step_walk_clip(Actor *actor, int clip, float speed)
{
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 0x11);
    move_forward_step(actor, speed);
}
