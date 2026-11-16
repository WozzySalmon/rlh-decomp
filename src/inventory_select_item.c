/* inventory_select_item 0x175e38: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Chooses an inventory entry: a weapon is
 * remembered for the menu's close, any other item is sent message 0x20
 * (use); plays sound 0x158 and returns the reply (verified). */
#include "inventory_menu.h"

int inventory_select_item(Actor *item)
{
    int reply = 0;

    reply = actor_is_weapon(item);
    if (reply)
        ingame_menu_set_mode_alt(item);
    else
        actor_send_message(item, 0, MSG_USE, 0, &reply);
    ui_sound_play(0x158);
    return reply;
}
