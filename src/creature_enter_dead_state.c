/* creature_enter_dead_state 0x116820: byte for byte the original's (match_check.py: MATCH, 2026-11-12, storing
 * state before the second flags |= makes the original's store order: state, then flags in the body test's delay
 * slot).
 * The creature dies: leaves the live
 * count (if spawned and counted), sets the dead flag, plays its death clip
 * (not from the hit reactions CREATURE_STATE_KNOCKED / CREATURE_STATE_SIDE_HIT)
 * at mode 18, and goes
 * to AI state CREATURE_STATE_DEATH_CLIP; the record it holds loses its +0x14. */
#include "creature.h"

#define ACTOR_DEAD 0x1000000   /* flags bit set on death (inferred) */

void creature_enter_dead_state(Creature *creature)
{
    int clip;

    if (creature->spawner != 0 && !(creature->flags2 & CREATURE2_NOT_COUNTED))
        creature_spawned_count--;
    creature->flags |= ACTOR_DEAD;
    if (creature->state != CREATURE_STATE_KNOCKED && creature->state != CREATURE_STATE_SIDE_HIT) {
        clip = creature_start_death_clip(creature);
        if (clip != 0)
            actor_start_clip((Actor *)creature, clip, 18);
    }
    creature->state = CREATURE_STATE_DEATH_CLIP;
    creature->flags |= ACTOR_DEAD;
    if (creature->body != 0)
        creature->body[5] = 0;
}
