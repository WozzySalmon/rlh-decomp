/* player_start_clip_unless_playing 0x137568: starts `clip` on the player
 * unless it is already playing (the upper channel for the clips 0x110 to
 * 0x12c, the lower for the rest). */
#include "player.h"

int player_start_clip_unless_playing(Player *p, int clip, int mode)
{
    AnimState *anim = p->actor.anim;
    int playing;

    if ((unsigned int)(clip - 0x110) < 0x1d)
        playing = (anim->upper_clip == clip) ? anim->upper_playing : 0;
    else
        playing = (anim->clip == clip) ? anim->playing : 0;
    if (!playing)
        actor_start_clip(&p->actor, clip, mode);
    return 0;
}
