/* ring_fx_draw_jump 0x1d1ef8: A single jump into ring_fx_draw (frame_draw_world calls it here; verified from the
 * words). */
#include "screenfx.h"

void ring_fx_draw_jump(void)
{
    ring_fx_draw();
}
