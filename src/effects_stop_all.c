/* effects_stop_all 0x17d1d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Walks the active effect list and stops every effect with its particles (effect_stop with particles_too 1), then
 * empties the list (verified from the words). */
#include "effect.h"
#include "level.h"

void effects_stop_all(void)
{
    EffectInstance *instance;
    EffectInstance *next;

    for (instance = effect_system.active; instance != 0; instance = next) {
        next = instance->next;
        effect_stop(effect_handle_from_ptr(instance), 1);
    }
    effect_system.active = 0;
}
