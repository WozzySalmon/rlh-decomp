/* automap_marker_update 0x12dd28: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * When both of its trigger numbers (data +0x14 and +0x18) are set, fires the marker (verified). */
#include "gameplay.h"

void automap_marker_update(Actor *actor)
{
    int *d = (int *)((char *)actor + 0x168);

    if (trigger_get(d[0x14 / 4]) && trigger_get(d[0x18 / 4]))
        automap_marker_fire(actor);
}
