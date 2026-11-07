/* npc_start_clip_unless_playing 0x130dd0: starts `clip` on the character
 * unless it is already playing (the upper channel for the clips 0x110 to
 * 0x12c, the lower for the rest). */
#include "gameplay.h"

void npc_start_clip_unless_playing(Actor *actor, int clip, int mode)
{
    AnimState *anim = actor->anim;
    int playing;

    if ((unsigned int)(clip - 0x110) < 0x1d)
        playing = (anim->upper_clip == clip) ? anim->upper_playing : 0;
    else
        playing = (anim->clip == clip) ? anim->playing : 0;
    if (!playing)
        actor_start_clip(actor, clip, mode);
}
