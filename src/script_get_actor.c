/* script_get_actor 0x1c76f8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the result is
 * a local set to 0 after the actor lookup, then 1 by one || test, one return).
 * Resolves an action's actor argument. A
 * declaration index other than -1 replaces *actor with that declared actor
 * (-1 keeps the caller's). Returns 1 if there is none, it has no hit
 * points left (+0x26c, a short) or its flags bit 0 is set (hidden or gone),
 * else 0 (verified). */
#include "script.h"

int script_get_actor(int decl_index, Actor **actor)
{
    int result;
    if (decl_index != SCRIPT_ACTOR_PLAYER)
        *actor = actor_by_decl_index(decl_index);
    result = 0;
    if (!*actor || OFS(*actor, short, 0x26c) <= 0 || ((*actor)->flags & 1))
        result = 1;
    return result;
}
