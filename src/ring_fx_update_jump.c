/* ring_fx_update_jump 0x1d1ef0: a single jump into ring_fx_update (level_change calls it here). */
#include "screenfx.h"

void ring_fx_update_jump(void)
{
    ring_fx_update();
}
