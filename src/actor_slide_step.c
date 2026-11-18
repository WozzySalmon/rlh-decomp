/* actor_slide_step 0x198800: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the velocity
 * update is a file-local inline taking two vector pointers, which keeps the original's product reload of d.z).
 * Adds a step along the actor's negated right axis (the path point's first row, when
 * attached) to its per-update velocity (+0xf0). */
#include "npc.h"

/* The velocity update: three adds through two vector pointers. Written as a file-local inline taking pointers
 * (inferred: with the components read back through the struct in the caller, this compiler forwards them and
 * drops the third product's reload the original has). */
static __inline__ void slide_add(RwV3d *v, RwV3d *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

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
    slide_add(&actor->velocity, &d);
}
