/* screen10_enter 0x178758: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Opens the inventory screen (verified from the disassembly): calls ingame_menu_mode (result unused), asks the
 * banner panel to show the inventory help line (replace), sets the draw hook's word to 1 and refreshes the weapon
 * and item lists. */
#include "inventory_menu.h"
#include "ingame_menu.h"

void screen10_enter(void)
{
    ingame_menu_mode();
    screen_request_push(&banner_panel, (int)inventory_help_text, 0, 1);
    inventory_draw_arg = 1;
    inventory_weapons_refresh();
}
