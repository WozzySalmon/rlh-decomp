/* script_get_actor 0x1c76f8: resolves an action's actor argument. A
 * declaration index other than -1 replaces *actor with that declared actor
 * (-1 keeps the caller's). Returns 1 if there is none, it has no hit
 * points left (+0x26c, a short) or its flags bit 0 is set (hidden or gone),
 * else 0 (verified). */
#include "script.h"

int script_get_actor(int decl_index, Actor **actor)
{
    if (decl_index != SCRIPT_ACTOR_PLAYER)
        *actor = actor_by_decl_index(decl_index);
    if (!*actor)
        return 1;
    if (OFS(*actor, short, 0x26c) <= 0)
        return 1;
    if ((*actor)->flags & 1)
        return 1;
    return 0;
}
