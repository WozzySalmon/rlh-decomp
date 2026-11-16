/* inventory_is_storable 0x1b3e60: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a local kind
 * and an || chain of == tests in the original's compare order gives its compare tree instead of the switch's jump
 * table).
 * 1 if the actor's kind is one an inventory
 * holds (0x1c, 0x17, 0x1d-0x20, 0x32, 0x13; inferred from the callers). */
#include "inventory.h"
#include "actor_kind.h"

int inventory_is_storable(Actor *actor)
{
    int kind = actor->kind;

    if (kind == KIND_MERGE_ITEM || kind == KIND_HEALTH_ITEM || kind == KIND_KEY_ITEM || kind == KIND_THROW_ITEM
        || kind == KIND_ARMOR_ITEM || kind == KIND_SPECIAL_ITEM || kind == KIND_CLIP || kind == KIND_AMMO)
        return 1;
    return 0;
}
