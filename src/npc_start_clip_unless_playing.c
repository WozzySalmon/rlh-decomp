/* npc_start_clip_unless_playing 0x130dd0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * early return for a clip already playing (if (clip == x && playing != 0) return) jumps straight to the tail call
 * when the clip differs, and lays the lower channel out as the else block, as the original does).
 * Starts `clip` on the character
 * unless it is already playing (the upper channel for the clips 0x110 to
 * 0x12c, the lower for the rest). */
#include "gameplay.h"

void npc_start_clip_unless_playing(Actor *actor, int clip, int mode)
{
    AnimState *anim = actor->anim;

    if ((unsigned int)(clip - 0x110) < 0x1d) {
        if (anim->upper_clip == clip && anim->upper_playing != 0)
            return;
    } else {
        if (anim->clip == clip && anim->playing != 0)
            return;
    }
    actor_start_clip(actor, clip, mode);
}
