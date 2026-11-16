/* screen26_enter 0x1785d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the clips of menu models 260 to 268, then 269 to 289, at mode 0 (verified from the disassembly). */
#include "inventory_menu.h"

void screen26_enter(void)
{
    menu_models_start_clips(260, 268, 0);
    menu_models_start_clips(269, 289, 0);
}
