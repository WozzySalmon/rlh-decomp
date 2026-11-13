/* gamestate00_cb2 0x1b7068: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The draw callback of game state 0: draws the world's sections (sections_update_draw);
 * the original ends with a jump to it, the compiler's sibling call. */
#include "state.h"
#include "world.h"

void gamestate00_cb2(void)
{
    sections_update_draw();
}
