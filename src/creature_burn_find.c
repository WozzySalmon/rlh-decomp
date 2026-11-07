/* creature_burn_find 0x11c950: finds the creature's entry in the eight-slot
 * burning-effect table at 0x2b5690 (52 bytes each, the creature first):
 * 1 and the entry, or 0. */
#include "creature.h"

int creature_burn_find(Creature *creature, void **entry)
{
    BurnEntry *e = creature_burn_table;

    do {
        if (e->creature == creature) {
            *entry = e;
            return 1;
        }
        e++;
    } while (e < creature_burn_table + 8);
    return 0;
}
