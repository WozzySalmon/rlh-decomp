/* formation_limit_speed 0x126878: byte for byte the original's (match_check.py: MATCH, 2026-11-08, with the game's
 * assembler).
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
