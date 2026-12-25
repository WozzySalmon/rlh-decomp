/* actor_slide_step 0x198800: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the velocity
 * update is a file-local inline taking two vector pointers, which keeps the original's product reload of d.z).
 * Adds a step along the actor's negated right axis (the path point's first row, when
 * attached) to its per-update velocity (+0xf0). */
#include "npc.h"

void actor_slide_step(Actor *actor, float step)
{
    RwV3d d, dir;
    RwV3d *p;

    /* The direction is the negated axis: each arm negates through three float
     * locals of its own, so the arm's loads batch as the original's do. */
    if (actor->attach) {
        float nx, ny, nz;
        p = path_point_position(actor->attach);
        nx = p->x;
        ny = p->y;
        nz = p->z;
        dir.x = -nx;
        dir.y = -ny;
        dir.z = -nz;
    } else {
        float nx, ny, nz;
        p = &actor->right;
        nx = p->x;
        ny = p->y;
        nz = p->z;
        dir.x = -nx;
        dir.y = -ny;
        dir.z = -nz;
    }
    d.x = step * dir.x;
    d.y = step * dir.y;
    d.z = step * dir.z;
    inc_vec3(&actor->velocity, &d);
}
