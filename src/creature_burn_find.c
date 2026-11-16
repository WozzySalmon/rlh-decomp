/* creature_burn_find 0x11c950: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the loop's end
 * test is a signed comparison, as the original's slt).
 * Finds the creature's entry in the eight-slot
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
    } while ((int)e < (int)(creature_burn_table + 8));   /* signed, as the original's slt (verified) */
    return 0;
}
