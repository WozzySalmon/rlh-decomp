/* inventory_combine_attempt 0x177368: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 72 words, original 73;
 * the original compares rand_int_range's result with a 49 held in a register (addiu 49; slt) where GCC folds it to slti
 * 50, and reads the reply word into v0 instead of v1). Tries the two chosen combine parts: item (or weapon) of part 0
 * and the item of part 1, sends message 0x25 with a reply word; on a reply plays sound 344, returns to the weapons or
 * items page and resets the cursor; on refusal sets combine_limit_reached and plays one of two voice lines (1181 or 1182
 * by a coin flip) (verified from the disassembly; the call of ingame_menu_mode that is made twice when its result
 * differs from part 0 is a quirk of the original). */
#include "inventory_menu.h"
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

    if (inventory_menu.part_kind[0] == 0xc)
        first = inventory_weapon_by_order(inventory_menu.part_index[0]);
    else
        first = inventory_item_at(inventory_menu.part_index[0]);
    second = inventory_item_at(inventory_menu.part_index[1]);
    if (ingame_menu_mode() != (struct Actor *)first)
        ingame_menu_mode();
    actor_send_message(&second->actor, &first->actor, 0x25, (int)&reply, 0);
    if (reply) {
        ui_sound_play(344);
        if (inventory_menu.part_kind[0] == 0xc)
            MENU_VIEW()->page = MENU_PAGE_WEAPONS;
        else
            MENU_VIEW()->page = MENU_PAGE_ITEMS;
        inventory_cursor_reset();
    } else {
        combine_limit_reached = 1;
        voice_over_play(rand_int_range(0, 100) > 49 ? 1182 : 1181, 0, 0);
    }
}
