/* spawn_closest2_update 0x17c958: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the leave
 * test is a second plain if (!inside && z->handle != 0) rather than an else-if, which keeps inside in s2 across
 * the calls and stops the tail call).
 * An effect zone (kind 66): while the controlled actor is inside it starts its effect once (scaled, sets flag_set,
 * clears flag_clear); when it leaves, stops the effect (particles finish) and forgets the handle. */
#include "effect.h"
#include "gameplay.h"
#include "item.h"

void spawn_closest2_update(Actor *actor)
{
    EffectZoneData *z = EFFECT_ZONE_DATA(actor);
    int inside = effect_zone_test(actor, controlled_actor);

    if (inside) {
        if (z->effect != 0 && z->handle == 0) {
            z->handle = effect_start(actor, z->effect, 0, 0, 0.0f, 0);
            if (z->handle != 0) {
                effect_set_scale(z->handle, z->scale);
                trigger_set(z->flag_set, 1);
                trigger_set(z->flag_clear, 0);
            }
        }
    }
    if (!inside && z->handle != 0) {
        effect_stop(z->handle, 0);
        z->handle = 0;
    }
}
