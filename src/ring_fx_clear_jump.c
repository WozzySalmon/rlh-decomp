/* ring_fx_clear_jump 0x1d1f00: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * A single jump into ring_fx_clear (level_load calls it here; verified from the words). */
#include "level.h"
#include "screenfx.h"

void ring_fx_clear_jump(void)
{
    ring_fx_clear();
}
