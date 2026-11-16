/* actor_speed_scale_add 0x198f98: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Raises the actor's speed ramp by a tenth of |speed| over its stats' top speed (+0x08), capped at 1. */
#include "npc.h"

void actor_speed_scale_add(Actor *actor, void *target, float speed)
{
    float ramp = ACTOR_SPEED_RAMP(actor) + fpu_abs(speed) / ((Npc *)actor)->stats->run_speed * 0.1f;

    ACTOR_SPEED_RAMP(actor) = ramp;
    if (1.0f < ramp)
        ACTOR_SPEED_RAMP(actor) = 1.0f;
}
