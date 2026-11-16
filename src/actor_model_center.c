/* actor_model_center 0x194a18: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the position
 * pointer is pinned to v1 (unpinned, GCC keeps the call's result in v0 and branches around the else) and the
 * matrix pointer m is reused for the box centre's address, which gives the centre's x folded off the actor and v0
 * for its address).
 * The centre of the actor's model box: its
 * position plus the box centre (+0x120), minus it instead when the actor
 * is upside down (its matrix's up axis points down) (verified). */
#include "path.h"

void actor_model_center(Actor *actor, RwV3d *out)
{
    RwV3d *m;
    register RwV3d *pos asm("$3");   /* nudge: the original keeps the position pointer in v1, so the call's result is copied there */
    float *rows;                     /* (v0 holds it instead and no copy is needed unless this is pinned) */
    float cx;                        /* the box centre's x, read before the centre's address is taken: the original loads it folded off the actor */

    m = actor->attach ? path_point_position(actor->attach) : (RwV3d *)ACTOR_MATRIX(actor);
    rows = (float *)m;   /* the matrix rows are 16 bytes apart: the up axis' y is the float at +0x14 (verified) */
    if (0.0f <= rows[5]) {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        cx = ACTOR_BOX_CENTRE(actor).x;
        out->x = pos->x + cx;
        m = &ACTOR_BOX_CENTRE(actor);   /* the original reuses the matrix pointer's register (v0) for the centre's address */
        out->y = pos->y + m->y;
        out->z = pos->z + m->z;
    } else {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        cx = ACTOR_BOX_CENTRE(actor).x;
        out->x = pos->x - cx;
        m = &ACTOR_BOX_CENTRE(actor);
        out->y = pos->y - m->y;
        out->z = pos->z - m->z;
    }
}
