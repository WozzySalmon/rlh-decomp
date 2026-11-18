/* body_update_bounds 0x1a7700: byte for byte the original's (match_check.py: MATCH, 2026-11-17, its matrix
 * transform is body_place_from_matrix's file-local inline vector helpers (scale, add, copy, v3_xform) on pointers,
 * with the five scratch vectors in this frame).
 * The body's offset (+0xf0) is its local offset (+0xa0) turned by its frame's axes;
 * its position (+0xc0) is the actor's position (the attachment's when attached) plus that (verified arithmetic).
 */
#include "collision.h"

/* File-local vector helpers, body_place_from_actor's own (its MATCH fixes their shape: each computes all three
 * results before storing them, and the scratch vectors are the caller's frame; inferred from the match). */
static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    float x = k * v->x, y = k * v->y, z = k * v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *c)
{
    float x = a->x + c->x, y = a->y + c->y, z = a->z + c->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_xform(RwV3d *out, RwMatrix *m, RwV3d *v, RwV3d *r, RwV3d *sum, RwV3d *t1, RwV3d *t2, RwV3d *t3)
{
    v3_scale(t1, &m->right, v->x);
    v3_scale(t2, &m->up, v->y);
    v3_add(sum, t1, t2);
    v3_scale(t3, &m->at, v->z);
    v3_add(r, sum, t3);
    v3_copy(out, r);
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
    v3_add(&r, base, &b->from_actor);
    v3_copy(&b->pos, &r);
}
