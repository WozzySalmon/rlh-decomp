/* actor_step_run_clip 0x1989c8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Plays the run clip if the model has it (else clip 0x29, the walk) unless already playing, then steps forward by
 * speed. */
#include "npc.h"

void actor_step_run_clip(Actor *actor, float speed, int clip)
{
    if (anim_clip_lookup(clip, actor->model) == 0)
        clip = 0x29;
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 0x11);
    move_forward_step(actor, speed);
}
