/* actor_play_and_back_step 0x198b08: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Plays a clip (mode 0x11) unless it is the one playing, then steps backward by speed. */
#include "npc.h"

void actor_play_and_back_step(Actor *actor, int clip, float speed)
{
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 0x11);
    move_forward_step(actor, -speed);
}
