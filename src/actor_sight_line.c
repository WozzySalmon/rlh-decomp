/* actor_sight_line 0x196a98: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * takes the model centres of two actors and runs the collision line test between them (inferred). */
#include "path.h"
#include "collision.h"

int actor_sight_line(Actor *a, Actor *b)
{
    RwV3d from;
    RwV3d to;

    actor_model_center(a, &from);
    actor_model_center(b, &to);
    return collision_line_clear(&from, &to);
}
