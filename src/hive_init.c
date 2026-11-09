/* hive_init 0x12fb28: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Hive init: clears four words of its data block (actor +0x168): +0x48, +0x4c, +0x54 and +0x5c, that is actor
 * +0x1b0, +0x1b4, +0x1bc and +0x1c4 (verified: the stores; roles in hive_update: the attacks sent, the swarms released). */
#include "gameplay.h"

void hive_init(Actor *actor)
{
    int *d = (int *)((char *)actor + 0x168);

    d[0x4c / 4] = 0;
    d[0x48 / 4] = 0;
    d[0x54 / 4] = 0;
    d[0x5c / 4] = 0;
}
