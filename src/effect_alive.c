/* effect_alive 0x17db18: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the instance
 * address and the compare's result go through locals and the generation-0 arm tests an unset local and index
 * before both returning 2 (a nudge from the permuter)).
 * 0 when the handle names a live effect (index within the table, generation matches and is not 0), else 2
 * (verified). */
#include "effect.h"

int effect_alive(int handle)
{
    unsigned int index = handle & 0xffff;
    unsigned int generation = (unsigned int)handle >> 16;
    EffectInstance *instance;
    int stale;
    int alive;

    if ((int)index > (int)effect_system.instance_count)
        return 2;
    /* nudge: the instance's address and the compare's result are kept in locals, and the 0 returned goes through
       a local (the original forms the address first and tests the result; without them GCC folds the two
       returns of 2 into a conditional move) */
    instance = &effect_system.instances[index];
    stale = instance->generation != generation;
    if (stale)
        return 2;
    if (generation == 0) {
        /* nudge: both arms return 2, so the value of `alive` (not set yet here) never matters; the test keeps
           the original's branch to the shared return 2 (found by the permuter) */
        if (alive || index)
            return 2;
        else
            return 2;
    }
    alive = 0;
    return alive;
}
