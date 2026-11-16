/* attach_world_matrix 0x1924f0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * transform is an inlined scale and two adds, each result written through three float locals before its stores,
 * and the position's own copy of it adds the parent's position vector).
 * The attached actor's world matrix: its three axes and position carried
 * through the cached parent matrix, into the attachment's world matrix
 * (only the xyz words are written). The original inlines the transform as
 * a scale plus two adds over 16-byte-strided stack vectors, each result
 * written through three float locals before its three stores; the
 * position's transform is a second copy of it that adds the parent's
 * position vector (inferred from the words; verified: match_check.py). */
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

/* A direction: its three products through the parent's matrix, added. */
static __inline__ void attach_direction(RwV3d *out, RwV3d *c, RwMatrix *p)
{
    RwV3d r, s, px, py, pz;

    attach_scale(&px, c->x, &p->right);
    attach_scale(&py, c->y, &p->up);
    attach_add(&s, &px, &py);
    attach_scale(&pz, c->z, &p->at);
    attach_add(&r, &s, &pz);
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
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

void attach_world_matrix(Attach *attach)
{
    attach_matrix(attach);
    attach_direction(&attach->world.right, &attach->child->right, &attach->parent_matrix);
    attach_direction(&attach->world.up, &attach->child->up, &attach->parent_matrix);
    attach_direction(&attach->world.at, &attach->child->forward, &attach->parent_matrix);
    attach_point(&attach->world.pos, &attach->child->pos, &attach->parent_matrix);
}
