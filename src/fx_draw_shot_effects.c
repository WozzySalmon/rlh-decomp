/* fx_draw_shot_effects 0x1c7428: The world pass's shot effects, in order: the spark trails, the flashes, then every
 * active beam (a tail call). */
#include "fx.h"
#include "burst.h"

void fx_draw_shot_effects(void)
{
    sparks_draw();
    flashes_draw();
    beam_draw_all();
}
