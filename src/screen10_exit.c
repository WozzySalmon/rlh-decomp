/* screen10_exit 0x1787a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Closes the inventory's help line on the banner panel and clears the draw hook's word (verified from the
 * disassembly). */
#include "inventory_menu.h"

void screen10_exit(void)
{
    screen_request_close(&banner_panel, (int)inventory_help_text);
    inventory_draw_arg = 0;
}
