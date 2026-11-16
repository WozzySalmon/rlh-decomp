/* actor_play_and_slide 0x198920: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Plays a clip (mode 0x11) unless it is the one playing, then slides sideways by step. */
#include "npc.h"

void actor_play_and_slide(Actor *actor, int clip, float step)
{
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 0x11);
    actor_slide_step(actor, step);
}
