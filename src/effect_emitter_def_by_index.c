/* effect_emitter_def_by_index 0x17e458: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The emitter definition with this index, or 0 when out of range. */
#include "effect.h"

EmitterDef *effect_emitter_def_by_index(int index)
{
    if (index < 0 || index >= effect_system.emitter_def_count)
        return 0;
    return effect_system.emitter_defs + index;
}
