/* health_item_update 0x126bc8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Health pickups update like any item (the shared empty update). */
#include "item.h"

void health_item_update(Actor *actor)
{
    item_update(actor);
}
