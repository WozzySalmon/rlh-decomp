/* player_start_clip_unless_playing 0x137568: byte for byte the original's (match_check.py: MATCH, 2026-11-16, an
 * int function may tail-call a void callee when the call is not through a cast; a goto to an empty label after it
 * keeps the original's separate jr ra block).
 * Starts `clip` on the player
 * unless it is already playing (the upper channel for the clips 0x110 to
 * 0x12c, the lower for the rest). */
#include "player.h"

int player_start_clip_unless_playing(Player *p, int clip, int mode)
{
    AnimState *anim = p->actor.anim;

    if ((unsigned int)(clip - 0x110) < 0x1d) {
        if (anim->upper_clip == clip && anim->upper_playing)
            goto out;
    } else {
        if (anim->clip == clip && anim->playing)
            goto out;
    }
    actor_start_clip(&p->actor, clip, mode);
/* the original returns nothing at all: with an int result this call is still a
 * sibling call (j actor_start_clip) as long as it is not made through a cast,
 * and the return path is this bare jr ra */
out:
    ;
}
