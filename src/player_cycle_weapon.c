/* player_cycle_weapon 0x138600: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since one do loop
 * holds the type test (the goto exits and the goto-based back edge keep this compiler from rotating it), both
 * class reads and the weapon slots go through item_table's base, and the tail reuses the held variable in s1).
 * Switches the held weapon. With `type` it
 * searches the slots from that type onwards (stepping back or forward by
 * `backwards`); with 0 it steps to the next weapon class that has a weapon.
 * Holsters the old one (hidden flag), takes the new one, returns 1 if it
 * changed.
 *
 * The shape below is the original's, word for word (match_check.py: MATCH, 2026-11-16): one `do` loop that holds
 * the `type` test, so the test is the loop's head and the back edge returns to it; the search's result and the
 * three exits are `goto`s (a `break` and a `for (;;)` make this compiler rotate the loop and duplicate the test);
 * both class reads and the weapon slots are reached from `item_table`'s base. */
#include "inventory_menu.h"
#include "player.h"

/* item_table, weapon_slots (40 words after it), ammo_reserve and weapon_class_slots as one record (as merge_items.c
 * has it; this function reads the three tables through this base). */
struct WeaponTables {
    Weapon *items[INVENTORY_ITEM_SLOTS];   /* item_table */
    Weapon *weapons[WEAPON_TYPE_COUNT];    /* weapon_slots */
    int ammo[WEAPON_TYPE_COUNT];           /* ammo_reserve */
    int classes[3];                        /* weapon_class_slots */
};
#define TABLES ((struct WeaponTables *)item_table)

int player_cycle_weapon(Player *p, int backwards, int type)
{
    char *data = ACTOR_DATA(p);   /* the player's own words: held weapon +0x74, weapon type +0x6c (verified: one base) */
    Weapon *held = *(Weapon **)(data + 0x74);
    int cur = -1;
    int idx = 0;
    int slot;
    int start;
    Weapon *old;
    int i, j, n;
    register int back asm("$18");   /* nudge: the original keeps `backwards` in s2 */

    back = backwards;
    if (!actor_is_weapon(held))
        held = 0;
    slot = 0;
    if (type != 0) {
        slot = type - WEAPON_FIRST_TYPE;
    } else if (held) {
        char *hdata = ACTOR_DATA(held);   /* its inventory slot byte at +0xe4 (verified: addiu t0,held,360) */
        slot = *(int *)(data + 0x6c) - WEAPON_FIRST_TYPE;
        for (i = 0; i < 3; i++) {
            if (*(unsigned char *)(hdata + 0xe4) == TABLES->classes[i]) {
                cur = i;
                idx = back ? cur - 1 : cur + 1;
                idx = idx < 0 ? 2 : (idx > 2 ? 0 : idx);   /* the original's conditional expression (bltz/movn) */
                break;
            }
        }
    }
    if ((unsigned int)slot >= WEAPON_TYPE_COUNT)
        slot = 0;
    start = slot;

    do {
        if (type == 0) {
            n = 0;
            do {
                if (TABLES->classes[idx] >= 0 && idx != cur) {
                    for (j = 0; j < WEAPON_TYPE_COUNT; j++) {
                        Weapon *w = TABLES->weapons[j];
                        if (w && w->slot == TABLES->classes[idx]) {
                            slot = j;
                            goto found;
                        }
                    }
                    goto found;
                }
                idx += back ? -1 : 1;
                idx = idx < 0 ? 2 : (idx > 2 ? 0 : idx);
                n++;
            } while (n < 3);
        found:
            if (TABLES->weapons[slot] == 0 || TABLES->weapons[slot] == held)
                return 0;
            goto out;
        }
        {
            Weapon *w = TABLES->weapons[slot];
            if (w != 0 && w != held)
                goto out;
        }
        slot += back ? -1 : 1;
        slot = slot < 0 ? WEAPON_TYPE_COUNT - 1 : (slot > WEAPON_TYPE_COUNT - 1 ? 0 : slot);
    } while (slot != start);
    return 0;

out:
    old = *(Weapon **)(data + 0x74);
    if (old)
        old->actor.flags |= WEAPON_FLAG_HIDDEN;
    held = TABLES->weapons[slot];   /* the old `held` is dead here; the original keeps the new one in s1 */
    inventory_set_weapon_cursor(held->slot);
    *(Weapon **)(data + 0x74) = held;
    *(int *)(data + 0x6c) = held->actor.type;
    return 1;
}
