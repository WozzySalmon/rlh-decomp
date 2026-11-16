/* attach_world_position 0x192850: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * transform is attach_world_matrix's inlined scale-and-add point (batch r680's finding)).
 * Refreshes the attachment's cached
 * parent matrix and works out only the attached actor's world position.
 * The transform is the same inlined scale-and-add point as
 * attach_world_matrix's (batch r680 found the shape; the helpers below are
 * copies of that file's). */
#include "attach.h"

/* o = v scaled by s, through float locals as the original's inline does
 * (verified: the products' stores in attach_world_matrix). */
static __inline__ void attach_scale(RwV3d *o, float s, RwV3d *v)
{
    float x, y, z;

    x = s * v->x;
    y = s * v->y;
    z = s * v->z;
    o->x = x;
    o->y = y;
    o->z = z;
}

/* o = a + b, the same way (verified: the sums' stores). */
static __inline__ void attach_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x, y, z;

    x = a->x + b->x;
    y = a->y + b->y;
    z = a->z + b->z;
    o->x = x;
    o->y = y;
    o->z = z;
}

/* A point: the same, plus the parent's position. */
static __inline__ void attach_point(RwV3d *out, RwV3d *c, RwMatrix *p)
{
    RwV3d o, r, s, px, py, pz;

    attach_scale(&px, c->x, &p->right);
    attach_scale(&py, c->y, &p->up);
    attach_add(&s, &px, &py);
    attach_scale(&pz, c->z, &p->at);
    attach_add(&r, &s, &pz);
    attach_add(&o, &r, &p->pos);
    out->x = o.x;
    out->y = o.y;
    out->z = o.z;
}


void attach_world_position(Attach *attach)
{
    attach_matrix(attach);
    attach_point(&attach->world.pos, &attach->child->pos, &attach->parent_matrix);
}
