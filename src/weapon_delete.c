/* weapon_delete 0x145ed0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written; the original
 * works from the weapon's data block at +0x168, so the base is a char pointer 0x168 in and the fields +0xd8 and
 * +0xe0).
 * Deletes the effect actor it made and stops its
 * running effect. The original works from the weapon's data block at +0x168:
 * its +0xd8 is the effect actor (Weapon.effect_actor) and its +0xe0 the
 * effect handle (Weapon.effect_handle). */
#include "effect.h"
#include "weapon.h"


void weapon_delete(Weapon *weapon)
{
    char *data = ACTOR_DATA(weapon);

    if (*(Actor **)(data + 0xd8))
        actor_delete(*(Actor **)(data + 0xd8));
    effect_stop(*(int *)(data + 0xe0), 0);
}
