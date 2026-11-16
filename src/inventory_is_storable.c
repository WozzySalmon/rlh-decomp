/* inventory_is_storable 0x1b3e60: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a local kind
 * and an || chain of == tests in the original's compare order gives its compare tree instead of the switch's jump
 * table).
 * 1 if the actor's kind is one an inventory
 * holds (0x1c, 0x17, 0x1d-0x20, 0x32, 0x13; inferred from the callers). */
#include "inventory.h"

int inventory_is_storable(Actor *actor)
{
    int kind = actor->kind;

    if (kind == 0x1c || kind == 0x17 || kind == 0x1d || kind == 0x1e
        || kind == 0x1f || kind == 0x20 || kind == 0x32 || kind == 0x13)
        return 1;
    return 0;
}
