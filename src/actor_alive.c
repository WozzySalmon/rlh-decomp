/* actor_alive 0x1411e0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, one `alive` local set to
 * 0 and assigned under `actor != 0 && ACTOR_HEALTH(actor) > 0`, returned once).
 * The actor exists, has health above 0 and its flag bit 0 is clear. */
#include "scene_mgr.h"

int actor_alive(Actor *actor)
{
    int alive = 0;

    if (actor != 0 && ACTOR_HEALTH(actor) > 0)
        alive = (actor->flags ^ 1) & 1;
    return alive;
}
