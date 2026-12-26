/* attach_world_matrix 0x1924f0: The attached actor's world matrix: its three axes and position carried through the
 * cached parent matrix, into the attachment's world matrix (only the xyz words are written). The original inlines the
 * transform as a scale plus two adds over 16-byte-strided stack vectors, each result written through three float
 * locals before its three stores; the position's transform is a second copy of it that adds the parent's position
 * vector (inferred from the words; verified: match_check.py).
 * Written this way to match: the transform is an inlined scale and two adds, each result written through three float
 * locals before its stores, and the position's own copy of it adds the parent's position vector. */
#include "attach.h"

/* A direction: its three products through the parent's matrix, added. */
static __inline__ void attach_direction(RwV3d *out, RwV3d *c, RwMatrix *p)
{
    RwV3d r, s, px, py, pz;

    times_vec3(&px, &p->right, c->x);
    times_vec3(&py, &p->up, c->y);
    add_vec3(&s, &px, &py);
    times_vec3(&pz, &p->at, c->z);
    add_vec3(&r, &s, &pz);
    out->x = r.x;
    out->y = r.y;
    out->z = r.z;
}

void attach_world_matrix(Attach *attach)
{
    attach_matrix(attach);
    attach_direction(&attach->world.right, &attach->child->right, &attach->parent_matrix);
    attach_direction(&attach->world.up, &attach->child->up, &attach->parent_matrix);
    attach_direction(&attach->world.at, &attach->child->forward, &attach->parent_matrix);
    attach_point(&attach->world.pos, &attach->child->pos, &attach->parent_matrix);
}
