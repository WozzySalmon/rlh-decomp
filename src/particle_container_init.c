/* particle_container_init 0x12de28: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Records the particle container actor in effect_container and its data block (actor +0x168) in
 * effect_container_data (verified: the two stores). */
#include "item.h"

void particle_container_init(Actor *actor)
{
    effect_container = (EffectContainer *)actor;
    effect_container_data = (char *)actor + 0x168;
}
