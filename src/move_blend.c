/* move_blend 0x198a38: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Plays a clip (mode 0x21 if the walk 0x29 or 0x95 is playing, else 0x31) when it is not the playing one, records
 * the blend weight and argument in the animation record, and unless the clip's mode has bit 0x10 steps forward by
 * from x (1 - t) + to x t. */
#include "npc.h"

void move_blend(Actor *actor, float from, float to, float t, int clip, int arg)
{
    AnimState *anim = actor->anim;
    int playing;

    anim->blend_arg = arg;
    playing = anim->clip;
    anim->blend_weight = t;
    if (playing != clip) {
        if (playing == 0x29 || playing == 0x95)
            actor_start_clip(actor, clip, 0x21);
        else
            actor_start_clip(actor, clip, 0x31);
        anim = actor->anim;
    }
    if (!(anim->mode & 0x10))
        move_forward_step(actor, to * t + from * (1.0f - t));
}
