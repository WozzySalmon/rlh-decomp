/* death_banner_statics_init 0x169c98: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Static constructor: zeroes the banner panel's first two words (screen and queued; verified: disassembly). The
 * export's range runs on into menu_model_add_material_cb (0x169cb0, already in screen.h) and is not compared. */
#include "screen.h"

void death_banner_statics_init(void)
{
    banner_panel.screen = 0;
    banner_panel.queued = 0;
}
