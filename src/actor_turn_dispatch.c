/* actor_turn_dispatch 0x18cb00: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Turns flat (yaw only) when turn_mode bit 0 is set, else full 3D; the arguments pass through (verified). */
#include "npc.h"

int actor_turn_dispatch(Actor *actor, RwV3d *point, int away, float radians)
{
    if (actor->turn_mode & 1)
        return actor_turn_flat(actor, point, away, radians);
    return actor_turn_full(actor, point, away, radians);
}
