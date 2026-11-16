/* screen10_draw 0x177248: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Draws the inventory screen
 * (inferred): begins the overlay pass, calls inventory_draw_hook with the word at 0x30fbf0 and ends the HUD pass
 * (verified from the disassembly). */
#include "inventory_menu.h"
#include "ui_draw.h"

void screen10_draw(void)
{
    ui_camera_begin(0, 0, 0, 1, 1);
    inventory_draw_hook(inventory_draw_arg);
    hud_end();
}
