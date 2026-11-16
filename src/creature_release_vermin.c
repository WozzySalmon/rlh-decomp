/* creature_release_vermin 0x11e178: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A creature's vermin let go: tail call to vermin_group_start_dive with the creature. */
#include "creature.h"
#include "vermin.h"

void creature_release_vermin(Creature *creature)
{
    vermin_group_start_dive((Actor *)creature);
}
