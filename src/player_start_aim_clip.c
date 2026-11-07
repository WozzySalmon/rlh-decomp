/* player_start_aim_clip 0x137b28: starts the upper-body aim clip of the
 * held weapon's type (weapon_rows). While aiming in state 3 with the
 * raised-pose flag clear, a stopped upper clip is only restarted (mode
 * 0x100); otherwise the aim clip starts unless it is already the upper
 * clip (mode 0x41 over the clip 0x9b, else 0x11). */
#include "player.h"

void player_start_aim_clip(Player *p)
{
    int aim_clip = weapon_rows[p->weapon_type - WEAPON_FIRST_TYPE].aim_clip;
    AnimState *anim;

    if (p->state == 3 && !(p->weapon->mode_flags & 1)) {
        anim = p->actor.anim;
        if (anim->upper_playing && !(anim->upper_mode & 0x100))
            actor_start_clip(&p->actor, anim->upper_clip, 0x100);
        return;
    }
    anim = p->actor.anim;
    if (anim->upper_clip == aim_clip)
        return;
    if (anim->clip == 0x9b)
        actor_start_clip(&p->actor, aim_clip, 0x41);
    else
        actor_start_clip(&p->actor, aim_clip, 0x11);
}
