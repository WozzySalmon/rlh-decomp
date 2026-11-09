/* automap_marker_fire 0x12dd10: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fires the marker: stores 255 in its word at +0x17c (actor +0x168 + 0x14) and sets the trigger it
 * names at +0x184 (verified: disassembly; roles inferred). */
#include "gameplay.h"

void automap_marker_fire(Actor *actor)
{
    int *d = (int *)((char *)actor + 0x168);

    d[0x14 / 4] = 255;
    trigger_set(d[0x1c / 4], 1);
}
