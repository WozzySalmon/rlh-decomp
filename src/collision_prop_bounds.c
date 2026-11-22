/* collision_prop_bounds 0x1a7260: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 *
 * Debug draw: refreshes the body's bounds, copies its frame's right, up and at rows through temporaries (0x10
 * apart on the stack), puts the body's position plus (0, size.y / 2, 0) as the centre row, and draws the oriented
 * box (debug_draw_box) with the body's size (+0x70) (verified: the words; the argument roles are inferred). */
#include "collision.h"
#include "system.h"

static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *c)
{
    float x = a->x + c->x, y = a->y + c->y, z = a->z + c->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_set(RwV3d *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

void collision_prop_bounds(Body *body)
{
    RwMatrix out;
    RwV3d right, up, at, centre, half;
    RwMatrix *m;
    RwV3d *p_up;
    RwV3d *p_at;
    RwV3d *p_pos;

    body_update_bounds(body);
    m = body->frame;
    /* nudge: row pointers keep the writes to out.up, out.at and out.pos through a2, a3 and t0 */
    p_up = &out.up;
    p_at = &out.at;
    p_pos = &out.pos;
    v3_set(&right, m->right.x, m->right.y, m->right.z);
    v3_set(&up, m->up.x, m->up.y, m->up.z);
    v3_set(&at, m->at.x, m->at.y, m->at.z);
    v3_set(&half, 0.0f, body->size.y * 0.5f, 0.0f);
    v3_add(&centre, &body->pos, &half);
    v3_copy(&out.right, &right);
    v3_copy(p_up, &up);
    v3_copy(p_at, &at);
    v3_copy(p_pos, &centre);
    debug_draw_box(&out, &body->size);
}
