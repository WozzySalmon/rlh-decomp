/* effect_find 0x17ef80: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the inner test's arms are
 * the original's way round: order < 0 first, so GCC lays bgez over the else block with high = mid in its delay
 * slot and blez over the return with low = mid in its slot, where the swapped arms gave bltzl and a different
 * block).
 * Binary search of the sorted effect table for a name; the entry, or 0. */
#include "effect.h"

EffectDef *effect_find(const char *name)
{
    unsigned int high = effect_system.effect_count;
    unsigned int low = 0;
    unsigned int mid = high >> 1;
    unsigned int previous;
    int order;

    if (mid != 0) {
        do {
            previous = mid;
            order = effect_name_compare(effect_system.effects[mid].name, name);
            if (order < 0) {
                high = mid;
            } else {
                if (order <= 0)
                    return &effect_system.effects[mid];
                low = mid;
            }
            mid = (high + low) >> 1;
        } while (previous != mid);
    }
    if (effect_system.effect_count == 0)
        return 0;
    if (effect_name_compare(effect_system.effects[0].name, name) != 0)
        return 0;
    return effect_system.effects;
}
