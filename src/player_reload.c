/* player_reload 0x138008: the upper-body reload (mode 0x19): plays the
 * weapon's reload clip, at its event frame loads the magazine from the
 * reserve (message 0x19 to the weapon), and returns 1 when the clip ends. */
#include "player.h"

int player_reload(Player *p)
{
    WeaponRow *row = &weapon_rows[p->weapon_type - WEAPON_FIRST_TYPE];
    int amount;

    if (p->actor.anim->upper_clip != row->reload_clip)
        actor_start_clip(&p->actor, row->reload_clip, 2);
    if (actor_upper_event(&p->actor)) {
        Weapon *w = p->weapon;
        int kind = w->kind;
        int reserve = ammo_reserve[kind - WEAPON_FIRST_TYPE];

        amount = w->capacity;
        /* Types 0x120 and 0x121 reload from nothing: no reserve (inferred). */
        if (reserve + w->ammo < amount && kind != 0x120 && kind != 0x121)
            amount = reserve + w->ammo;
        if (amount != 0) {
            if ((unsigned int)(kind - 0x120) >= 2)
                ammo_reserve[kind - WEAPON_FIRST_TYPE] = reserve - (amount - w->ammo);
            actor_send_message(&w->actor, controlled_actor, 0x19, (int)&amount, 0);
        }
    }
    if (actor_upper_done(&p->actor)) {
        p->actor.anim->state = UPPER_HOLD;
        return 1;
    }
    return 0;
}
