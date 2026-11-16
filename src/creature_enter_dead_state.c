/* creature_enter_dead_state 0x116820: byte for byte the original's (match_check.py: MATCH, 2026-11-12, storing
 * state before the second flags |= makes the original's store order: state, then flags in the held test's delay
 * slot).
 * The creature dies: leaves the live
 * count (if spawned and counted), sets the dead flag, plays its death clip
 * (not from the hit reactions 0x8000008 / 0x8000027) at mode 18, and goes
 * to AI state 0x1c000009; the record it holds loses its +0x14. */
#include "creature.h"

#define ACTOR_DEAD 0x1000000   /* flags bit set on death (inferred) */

void creature_enter_dead_state(Creature *creature)
{
    int clip;

    if (creature->spawner != 0 && !(creature->flags2 & CREATURE2_NOT_COUNTED))
        creature_spawned_count--;
    creature->flags |= ACTOR_DEAD;
    if (creature->state != 0x8000008 && creature->state != 0x8000027) {
        clip = creature_start_death_clip(creature);
        if (clip != 0)
            actor_start_clip((Actor *)creature, clip, 18);
    }
    creature->state = 0x1c000009;
    creature->flags |= ACTOR_DEAD;
    if (creature->held != 0)
        creature->held[5] = 0;
}
