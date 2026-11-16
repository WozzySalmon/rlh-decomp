/* ring_fx_draw_jump 0x1d1ef8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * A single jump into ring_fx_draw (frame_draw_world calls it here; verified from the words). */
#include "screenfx.h"

void ring_fx_draw_jump(void)
{
    ring_fx_draw();
}
