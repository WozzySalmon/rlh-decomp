/* collision_kind_special 0x1a3c48: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * 1 when the actor's kind (+0x20) is 9, 0x13 or 0x44, else 0 (verified). */
#include "collision.h"
#include "actor_kind.h"

int collision_kind_special(Actor *actor)
{
    int k = actor->kind;

    if (k == KIND_DOOR || k == KIND_AMMO || k == KIND_INVISIBLE_DOOR)
        return 1;
    return 0;
}
