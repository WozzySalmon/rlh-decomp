/* actor_distance_xz 0x1922a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The flat (x and z) distance between two actors: the square root of dx squared plus dz squared between their
 * positions, each the attached path point's position (actor_target_position) when the actor has an attachment,
 * else Actor.pos (verified from the disassembly; the original re-evaluates the choice for each axis). */
#include "path.h"
#include "system.h"

#define ACTOR_WORLD_POS(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

float actor_distance_xz(Actor *a, Actor *b)
{
    float dx = ACTOR_WORLD_POS(a)->x - ACTOR_WORLD_POS(b)->x;
    float dz = ACTOR_WORLD_POS(a)->z - ACTOR_WORLD_POS(b)->z;

    return sqrtf(dx * dx + dz * dz);
}
