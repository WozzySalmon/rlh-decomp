/* body_update_bounds 0x1a7700: byte for byte the original's (match_check.py: MATCH, 2026-11-17, its matrix
 * transform is body_place_from_matrix's file-local inline vector helpers (scale, add, copy, v3_xform) on pointers,
 * with the five scratch vectors in this frame).
 * The body's offset (+0xf0) is its local offset (+0xa0) turned by its frame's axes;
 * its position (+0xc0) is the actor's position (the attachment's when attached) plus that (verified arithmetic).
 */
#include "collision.h"

static __inline__ void v3_xform(RwV3d *out, RwMatrix *m, RwV3d *v, RwV3d *r, RwV3d *sum, RwV3d *t1, RwV3d *t2, RwV3d *t3)
{
    times_vec3(t1, &m->right, v->x);
    times_vec3(t2, &m->up, v->y);
    add_vec3(sum, t1, t2);
    times_vec3(t3, &m->at, v->z);
    add_vec3(r, sum, t3);
    copy_vec3(out, r);
}

void body_update_bounds(Body *b)
{
    Actor *actor = b->actor;
    RwMatrix *m = b->frame;
    RwV3d r, sum, t1, t2, t3;
    RwV3d *base;

    v3_xform(&b->from_actor, m, &b->local_offset, &r, &sum, &t1, &t2, &t3);
    if (actor->attach)
        base = actor_target_position(actor->attach);
    else
        base = &actor->pos;
    add_vec3(&r, base, &b->from_actor);
    copy_vec3(&b->pos, &r);
}
