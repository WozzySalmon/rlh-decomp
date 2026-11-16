/* player_equip_weapon 0x138ab8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * player's own words are read through a base at +0x168 computed before the checks (the original's addiu s0,s2,360
 * then lw 116(s0)), and the held-weapon store is written before the draw request so the two stores come out in the
 * original's order).
 * Makes `weapon` (a weapon actor) the one he holds: hides the old one (flags bit 3), records the new one's type, sets the animation record's state word to UPPER_DRAW and the upper-body request to 1 (draw). Nothing happens for a null or non-weapon actor, or while player_switch_lock is set.
 * The original works from the player's own words, past the Actor (Player.weapon_type, .weapon and .upper_request at +0x168 + 0x6c / 0x74 / 0xa4: addiu s0,s2,360 then lw 116(s0)), so they are read as offsets here (verified). */
#include "player.h"

void player_equip_weapon(Player *p, Weapon *weapon)
{
    char *data;

    data = ACTOR_DATA(p);                     /* the player's own words */
    if (weapon == 0)
        return;
    if (!actor_is_weapon(weapon))
        return;
    if (player_switch_lock)
        return;
    if (*(Weapon **)(data + 0x74))                /* the held weapon, +0x1dc */
        (*(Weapon **)(data + 0x74))->actor.flags |= 8;
    *(int *)(data + 0x6c) = weapon->actor.type;   /* weapon_type, +0x1d4 */
    p->actor.anim->state = UPPER_DRAW;
    *(Weapon **)(data + 0x74) = weapon;
    *(int *)(data + 0xa4) = 1;                    /* upper_request, +0x20c */
}
