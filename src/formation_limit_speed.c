/* formation_limit_speed 0x126878: UNCHECKED (match_check.py: NO MATCH, 44 words differ, ours 72 words, original 82; the only difference found is the constant 1e-6: the original's assembler turns `li.d` into a `dli` sequence (5 words, twice), ours loads it from .rodata; the rest is the same code, with the rest of the diff following from that offset; the lead's note on the assembler applies).
 * Lowers a formation's speed factor (verified): for a creature on the formation's list, when it is the first follower
 * the factor becomes `speed` if that is under 1.0 and above 1e-6, else 1.0; for any other member it is lowered to
 * `speed` when that is smaller and above 1e-6. */
#include "creature.h"

void formation_limit_speed(Creature *creature, float speed)
{
    int i;
    float *rate;

    if ((unsigned int)creature->formation_index >= 32)
        return;
    for (i = 0; i < 64; i++)
        if (formation_nodes[i].creature == creature)
            break;
    if (i == 64)
        return;
    if (formation_rows[creature->formation_index].members->next->creature == creature) {
        rate = &formation_rows[creature->formation_index].speed;
        if (speed < 1.0f && (double)speed > 1e-6)
            *rate = speed;
        else
            *rate = 1.0f;
    } else {
        rate = &formation_rows[creature->formation_index].speed;
        if (speed < *rate && (double)speed > 1e-6)
            *rate = speed;
    }
}
