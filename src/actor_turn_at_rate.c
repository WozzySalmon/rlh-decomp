/* actor_turn_at_rate 0x198d88: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the flag
 * test is an if/else storing 1 or 4 (not a ?: select)).
 * Turns the actor toward a point (or away from it) by up to `degrees`: flat (yaw only) when flags & 0x60000 is
 * clear (turn_mode 1), full otherwise (turn_mode 4). Returns the turn's result (verified: tail call; the callee's
 * point and flag arguments pass through untouched). */
#include "npc.h"

int actor_turn_at_rate(Actor *actor, RwV3d *point, int away, float degrees)
{
    if ((actor->flags & 0x60000) == 0)
        actor->turn_mode = 1;
    else
        actor->turn_mode = 4;
    return actor_turn_dispatch(actor, point, away, degrees * 0.017453292f);
}
