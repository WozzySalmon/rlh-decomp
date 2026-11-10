/* screen17_enter 0x16bef0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts the clips of menu models 0x104-0x10c and
 * makes them fully opaque (inferred meaning, verified calls). */
#include "ingame_menu.h"

void screen17_enter(void)
{
    int i;

    menu_models_start_clips(0x104, 0x10c, 1);
    i = 0x104;
    do {
        menu_model_alpha_fade(i, 0, 255);
        i++;
    } while (i < 0x10d);
}
