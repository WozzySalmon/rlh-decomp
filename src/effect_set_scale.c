/* effect_set_scale 0x17dae0: sets a live effect's scale; 0, or 2 for a dead handle. */
#include "effect.h"

int effect_set_scale(int handle, float scale)
{
    EffectInstance *instance = effect_ptr_from_handle(handle);

    if (instance) {
        instance->scale = scale;
        return 0;
    }
    return 2;
}
