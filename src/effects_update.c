/* effects_update 0x17d3d8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/effects_update.c)).
 * Updates every active effect by the step; one with no emitters and no particles left is stopped (verified). */
#include "effect.h"

void effects_update(float step)
{
    EffectInstance *e = effect_system.active;
    EffectInstance *next;

    while (e != 0) {
        next = e->next;
        effect_update(e, step);
        if (e->emitters == 0 && e->particles == 0)
            effect_stop(effect_handle_from_ptr(e), 0);
        e = next;
    }
}
