/* player_weapon_hold 0x1390c8: keeps the weapon-hold pose on the upper
 * body. With a weapon held, outside the walking, use, melee, hit and dead
 * states and the clips 0x9b, 0xf3, 0xf4, 0xf1, with no dodge running, not
 * aiming (request 3) and the raised flag set, it starts the hold clip
 * (0x114). Otherwise a stopped-but-running upper clip is restarted with
 * mode 0x100. */
#include "player.h"

void player_weapon_hold(Player *p)
{
    AnimState *anim;

    if (actor_is_weapon(p->weapon)) {
        int state = p->state;

        if (state != 0x2a && state != 0x34 && state != 0x30 && state != 0x20
            && state != 0x21 && state != 0x22 && state != 0x23 && state != 0x25
            && state != 0x24 && state != 0x38 && state != 0x15) {
            int clip = p->actor.anim->clip;

            if (clip != 0x9b && clip != 0xf3 && clip != 0xf4 && clip != 0xf1
                && player_dodge_timer == 0 && p->upper_request != 3
                && (p->weapon->mode_flags & 1)) {
                player_start_clip_unless_playing(p, 0x114, 1);
                return;
            }
        }
    }
    anim = p->actor.anim;
    if (anim->upper_playing && !(anim->upper_mode & 0x100))
        actor_start_clip(&p->actor, anim->upper_clip, 0x100);
}
