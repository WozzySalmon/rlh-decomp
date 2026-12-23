/* player_start_clip_unless_playing 0x137568: starts `clip` on the player
 * unless it is already playing (the upper channel for the clips 0x110 to
 * 0x12c, the lower for the rest). */
#include "player.h"

void player_start_clip_unless_playing(Player *p, int clip, int mode)
{
    AnimState *anim = p->actor.anim;

    if ((unsigned int)(clip - 0x110) < 0x1d) {
        if (anim->upper_clip == clip && anim->upper_playing)
            return;
    } else {
        if (anim->clip == clip && anim->playing)
            return;
    }
    actor_start_clip(&p->actor, clip, mode);
}
