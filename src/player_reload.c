/* player_reload 0x138008: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the player's and
 * the weapon's data blocks are read off one base each (+0x168), the weapon-type and ammo-slot indexes are shared
 * locals, and the reserve is a member of ItemAndWeaponTables (needs the header proposal)).
 * The upper-body reload (mode 0x19): plays the
 * weapon's reload clip, at its event frame loads the magazine from the
 * reserve (message 0x19 to the weapon), and returns 1 when the clip ends. */
#include "player.h"
#include "inventory.h"

int player_reload(Player *p)
{
    char *pd = ACTOR_DATA(p);   /* the player's data block, +0x168 (verified: addiu s1,s0,360) */
    int row_index = *(int *)(pd + 0x6c) - WEAPON_FIRST_TYPE;   /* weapon_type */
    int amount;
    int clip = weapon_rows[row_index].reload_clip;

    if (p->actor.anim->upper_clip != clip)
        actor_start_clip(&p->actor, clip, 2);
    if (actor_upper_event(&p->actor)) {
        Weapon *w = *(Weapon **)(pd + 0x74);   /* weapon */
        int *wd = (int *)ACTOR_DATA(w);        /* the weapon's data block: kind +12, ammo +36, capacity +68 */
        int kind = wd[3];
        int slot = kind - WEAPON_FIRST_TYPE;
        int reserve = ((struct ItemAndWeaponTables *)item_table)->ammo_reserve[slot];

        amount = wd[17];
        /* Types 0x120 and 0x121 reload from nothing: no reserve (inferred). */
        if (reserve + wd[9] < amount && kind != 0x120 && kind != 0x121)
            amount = reserve + wd[9];
        if (amount != 0) {
            if ((unsigned int)(kind - 0x120) >= 2)
                ((struct ItemAndWeaponTables *)item_table)->ammo_reserve[slot] -= amount - wd[9];
            actor_send_message(&w->actor, controlled_actor, MSG_SET_AMMO, (int)&amount, 0);
        }
    }
    if (actor_upper_done(&p->actor)) {
        p->actor.anim->state = UPPER_HOLD;
        return 1;
    }
    return 0;
}
