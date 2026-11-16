/* creature_damage_factor 0x1159a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the infinite
 * while (1) with the two break tests (not a for loop): that shape keeps the index and the address computation the
 * original has instead of strength-reducing them to a pointer).
 * The attack damage factor for a
 * declaration's word 0: its row's, else the terminator's (1.0). */
#include "creature.h"

float creature_damage_factor(int key)
{
    int i = 0;

    while (1) {
        if (creature_damage_factors[i].key == 0)
            break;
        if (creature_damage_factors[i].key == key)
            break;
        i++;
    }
    return creature_damage_factors[i].factor;
}
