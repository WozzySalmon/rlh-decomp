/* screen00_cb7 0x172a00: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The gameplay screen's leave callback: frees the alternate scope model's (record 375) sway data (sway_free_screen
 * on its clump; verified from the words). */
#include "hud.h"
#include "ui_draw.h"
#include "sway.h"

void screen00_cb7(void)
{
    sway_free_screen(MODEL_CLUMP(375));
}
