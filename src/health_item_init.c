/* health_item_init 0x126c40: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/health_item_init.c)).
 * Health pickups start like any item. */
#include "item.h"

void health_item_init(Actor *actor)
{
    item_init(actor);
}
