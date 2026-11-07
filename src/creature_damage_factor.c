/* creature_damage_factor 0x1159a0: the attack damage factor for a
 * declaration's word 0: its row's, else the terminator's (1.0). */
#include "creature.h"

float creature_damage_factor(int key)
{
    DamageFactor *row = creature_damage_factors;

    for (; row->key != 0 && row->key != key; row++)
        ;
    return row->factor;
}
