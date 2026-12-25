/* body_place_from_matrix 0x1a5c28: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since its
 * matrix transform is body_place_from_actor's file-local inline vector helpers (scale, add, copy, v3_xform) on
 * pointers, with the five scratch vectors in this frame).
 * Places a body from its frame: from_actor = local_offset turned by the frame's
 * rows, pos = the frame's position + from_actor, and ref_pos = pos (verified). */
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

void body_place_from_matrix(Body *b)
{
    RwMatrix *m = b->frame;
    RwV3d r, sum, t1, t2, t3;

    v3_xform(&b->from_actor, m, &b->local_offset, &r, &sum, &t1, &t2, &t3);
    add_vec3(&r, &m->pos, &b->from_actor);
    copy_vec3(&b->pos, &r);
    copy_vec3(&b->ref_pos, &b->pos);
}
