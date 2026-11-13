/* fx_draw_shot_effects 0x1c7428: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The world pass's shot effects, in order: the
 * spark trails, the flashes, then every active beam (a tail call). */
#include "fx.h"
#include "burst.h"

void fx_draw_shot_effects(void)
{
    sparks_draw();
    flashes_draw();
    beam_draw_all();
}
