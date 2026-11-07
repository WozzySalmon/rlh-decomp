/* effect_handle_from_ptr 0x17cb68: an effect record's handle (generation in the high half, table index in the low); 0 if it is not in the table or free. */
#include "effect.h"

int effect_handle_from_ptr(EffectInstance *instance)
{
    int index = (((int)instance - (int)effect_system.instances) * (int)0xb6db6db7) >> 4;   /* exact division by 0x70 */

    if ((unsigned int)index < effect_system.instance_count && instance->generation != 0)
        return (instance->generation << 16) | (index & 0xffff);
    return 0;
}
