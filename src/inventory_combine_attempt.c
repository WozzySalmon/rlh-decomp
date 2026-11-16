/* inventory_combine_attempt 0x177368: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * reply word and the flag's 1 are both pinned to v0 (nudge: no call between each set and its use)).
 *
 * Tries the two chosen combine parts: item (or weapon) of part 0 and the item of part 1, sends message 0x25 with a reply word; on a reply plays sound 344, returns to the weapons or items page and resets the cursor; on refusal sets combine_limit_reached and plays one of two voice lines (1181 or 1182 by a coin flip) (verified from the disassembly; the call of ingame_menu_mode that is made twice when its result differs from part 0 is a quirk of the original). */
#include "inventory_menu.h"
#include "actor_kind.h"
#include "ingame_menu.h"
#include "rand.h"
#include "sound.h"
#include "actor.h"

OWN(0x40ff2c, int combine_limit_reached);

void inventory_combine_attempt(void)
{
    Weapon *first;
    Weapon *second;
    int reply;
    register int got asm("$2");   /* nudge: the original loads the reply word into v0, ours into v1 */
    register int one asm("$2");   /* nudge: and the flag's 1 is in v0 too (the reply is dead by then) */

    if (inventory_menu.part_kind[0] == KIND_WEAPON)
        first = inventory_weapon_by_order(inventory_menu.part_index[0]);
    else
        first = inventory_item_at(inventory_menu.part_index[0]);
    second = inventory_item_at(inventory_menu.part_index[1]);
    if (ingame_menu_mode() != (struct Actor *)first)
        ingame_menu_mode();
    actor_send_message(&second->actor, &first->actor, 0x25, (int)&reply, 0);
    got = reply;
    if (got) {
        ui_sound_play(344);
        if (inventory_menu.part_kind[0] == KIND_WEAPON)
            MENU_VIEW()->page = MENU_PAGE_WEAPONS;
        else
            MENU_VIEW()->page = MENU_PAGE_ITEMS;
        inventory_cursor_reset();
    } else {
        one = 1;
        combine_limit_reached = one;
        voice_over_play(rand_int_range(0, 100) <= 49 ? 1181 : 1182, 0, 0);
    }
}
