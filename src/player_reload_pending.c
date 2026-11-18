/* player_reload_pending 0x138148: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * player's data block is one base at +0x168, its weapon_type +0x6c and weapon +0x74 read off it, the weapon row
 * looked up once for the clip and again for the pending count, and the two anim stores written state first then
 * upper_playing).
 * The upper-body pending-reload mode
 * (0x18): plays the reload clip, at its event frame sends the weapon the
 * pending count (message 0x19), and returns 1 when the clip ends. */
#include "player.h"

int player_reload_pending(Player *p)
{
    char *pd = ACTOR_DATA(p);   /* the player's data block, +0x168 (verified: addiu s1,s0,360) */
    int clip = weapon_rows[*(int *)(pd + 0x6c) - WEAPON_FIRST_TYPE].reload_clip;
    int count;

    if (p->actor.anim->upper_clip != clip)
        actor_start_clip(&p->actor, clip, 2);
    if (actor_upper_event(&p->actor)) {
        count = weapon_rows[*(int *)(pd + 0x6c) - WEAPON_FIRST_TYPE].pending_reload;
        actor_send_message(*(Weapon **)(pd + 0x74), &p->actor, MSG_SET_AMMO,
                           (int)&count, 0);
    }
    if (actor_upper_done(&p->actor)) {
        p->actor.anim->state = UPPER_AIM;
        p->actor.anim->upper_playing = 1;
        return 1;
    }
    return 0;
}
