/* player_equip_weapon 0x138ab8: makes `weapon` (a weapon actor) the one he holds: hides the old one (flags bit 3), records the new one's type, sets the animation record's state word to 22 and the upper-body request to 1 (draw). Nothing happens for a null or non-weapon actor, or while player_switch_lock is set. */
#include "player.h"

void player_equip_weapon(Player *p, Weapon *weapon)
{
    if (weapon == 0 || !actor_is_weapon(weapon))
        return;
    if (player_switch_lock)
        return;
    if (p->weapon)
        p->weapon->actor.flags |= 8;
    p->weapon_type = weapon->actor.type;
    p->actor.anim->state = 22;
    p->upper_request = 1;
    p->weapon = weapon;
}
