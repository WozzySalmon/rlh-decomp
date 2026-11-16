/* player_reload_pending 0x138148: the upper-body pending-reload mode
 * (0x18): plays the reload clip, at its event frame sends the weapon the
 * pending count (message 0x19), and returns 1 when the clip ends. */
#include "player.h"

int player_reload_pending(Player *p)
{
    WeaponRow *row = &weapon_rows[p->weapon_type - WEAPON_FIRST_TYPE];
    int count;

    if (p->actor.anim->upper_clip != row->reload_clip)
        actor_start_clip(&p->actor, row->reload_clip, 2);
    if (actor_upper_event(&p->actor)) {
        count = row->pending_reload;
        actor_send_message(&p->weapon->actor, &p->actor, MSG_SET_AMMO, (int)&count, 0);
    }
    if (actor_upper_done(&p->actor)) {
        p->actor.anim->upper_playing = 1;
        p->actor.anim->state = UPPER_AIM;
        return 1;
    }
    return 0;
}
