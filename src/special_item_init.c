/* special_item_init 0x141e50: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/special_item_init.c)).
 * The special items start as plain items do. */
#include "item.h"

void special_item_init(Actor *actor)
{
    item_init(actor);
}
