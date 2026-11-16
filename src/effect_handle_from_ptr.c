/* effect_handle_from_ptr 0x17cb68: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * early 'return 0' of an || condition is emitted inline between the two tests, not shared at the end).
 * An effect record's handle (generation in the high half, table index in the low); 0 if it is not in the table or
 * free. */
#include "effect.h"

int effect_handle_from_ptr(EffectInstance *instance)
{
    int index = (((int)instance - (int)effect_system.instances) * (int)0xb6db6db7) >> 4;   /* exact division by 0x70 */

    if ((unsigned int)index >= effect_system.instance_count || instance->generation == 0)
        return 0;
    return (instance->generation << 16) | (index & 0xffff);
}
