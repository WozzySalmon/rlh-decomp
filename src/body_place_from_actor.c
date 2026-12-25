/* body_place_from_actor 0x1a59e8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since its
 * vector steps are file-local inline helpers on pointers (each computes all three results, then stores them), with
 * the five scratch vectors in the caller's frame).
 * Places a body from its actor: the frame is the attachment's matrix, or the actor's own (+0x60); local_offset =
 * centre; from_actor and pos as body_place_from_matrix, start = pos; motion cleared; size = the actor's box size;
 * travel_start = half the size's length; offset = (0, size.y / 2, 0); wall_kind and slide_count cleared
 * (verified). */
#include "collision.h"
#include "maths.h"
#include "attach.h"

static __inline__ void v3_zero(RwV3d *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void v3_xform(RwV3d *out, RwMatrix *m, RwV3d *v, RwV3d *r, RwV3d *sum, RwV3d *t1, RwV3d *t2, RwV3d *t3)
{
    times_vec3(t1, &m->right, v->x);
    times_vec3(t2, &m->up, v->y);
    add_vec3(sum, t1, t2);
    times_vec3(t3, &m->at, v->z);
    add_vec3(r, sum, t3);
    copy_vec3(out, r);
}

void body_place_from_actor(Body *b)
{
    Actor *actor = b->actor;
    RwMatrix *m;
    RwV3d r, sum, t1, t2, t3;

    if (actor->attach) {
        m = (RwMatrix *)path_point_position(actor->attach);
        actor = b->actor;
    } else {
        m = (RwMatrix *)&actor->right;
    }
    copy_vec3(&b->local_offset, &b->centre);
    b->frame = m;
    v3_xform(&b->from_actor, m, &b->local_offset, &r, &sum, &t1, &t2, &t3);
    add_vec3(&r, &m->pos, &b->from_actor);
    copy_vec3(&b->pos, &r);
    copy_vec3(&b->start, &b->pos);
    v3_zero(&b->motion);
    copy_vec3(&r, (RwV3d *)&actor->box_size_x);
    copy_vec3(&b->size, &r);
    b->travel_start = vu0_sqrt(r.x * r.x + r.y * r.y + r.z * r.z) * 0.5f;
    sum.x = 0.0f;
    sum.z = 0.0f;
    b->wall_kind = 0;
    sum.y = r.y * 0.5f;
    b->slide_count = 0;
    copy_vec3(&b->offset, &sum);
}
