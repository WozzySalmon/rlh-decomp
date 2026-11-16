/* actor_is_weapon 0x1b3eb8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The actor exists and its kind (+0x20) is 0xc, a weapon. */
#include "weapon.h"
#include "actor_kind.h"

int actor_is_weapon(void *actor)
{
    return actor != 0 && ((Actor *)actor)->kind == KIND_WEAPON;
}
