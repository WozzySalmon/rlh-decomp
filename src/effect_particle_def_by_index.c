/* effect_particle_def_by_index 0x17e0c0: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * The particle definition with this index, or 0 when out of range. */
#include "effect.h"

ParticleDef *effect_particle_def_by_index(int index)
{
    if (index < 0 || index >= effect_system.particle_def_count)
        return 0;
    return effect_system.particle_defs + index;
}
