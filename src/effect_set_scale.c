/* effect_set_scale 0x17dae0: Sets a live effect's scale; 0, or 2 for a dead handle.
 * Written this way to match: the early return 2 for a dead handle leaves the live path falling through, so the store
 * sits in the branch-likely's delay slot and return 0 at the shared epilogue. */
#include "effect.h"

int effect_set_scale(int handle, float scale)
{
    EffectInstance *instance = effect_ptr_from_handle(handle);

    if (instance == 0)
        return 2;
    instance->scale = scale;
    return 0;
}
