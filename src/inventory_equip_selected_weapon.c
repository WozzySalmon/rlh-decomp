/* inventory_equip_selected_weapon 0x175df0: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * If the player is not holding the
 * remembered weapon, sends him message 0x1f naming it (as sender and data;
 * verified). */
#include "inventory_menu.h"

void inventory_equip_selected_weapon(void)
{
    Player *player = (Player *)controlled_actor;
    Actor *weapon = menu_weapon;

    if ((Actor *)player->weapon != weapon && player != 0)
        actor_send_message(&player->actor, weapon, 0x1f, (int)weapon, 0);
}
