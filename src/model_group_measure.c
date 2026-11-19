/* model_group_measure 0x1be888: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the centre turn
 * loads row one into locals and writes row three and its sums in x, y, z order, which fixes the second block's
 * registers and final store order).
 * Measures a model group's box (inferred from the words). Takes the box of the clump's helper atomics, or failing
 * that the bounds chunk of the stream (returns if neither), scales it by `scale` when that is above 1e-6, then
 * stores the record's size (sup - inf, then its absolute values) and centre ((sup + inf) / 2), each turned by the
 * first three rows of the record's axis matrix. */
#include "model.h"

static __inline void turn_vector(RwV3d *v, RwV3d *r0, RwV3d *r1, RwV3d *r2)
{
    RwV3d v3, v2, v1, sum, t0, t1, t2;
    float vx, vy, vz;
    float ax, ay, az, bx, by, bz, cx, cy, cz;

    vx = v->x;
    ax = vx * r0->x;
    ay = vx * r0->y;
    az = vx * r0->z;
    t0.z = az;
    t0.x = ax;
    t0.y = ay;
    vy = v->y;
    bx = vy * r1->x;
    by = vy * r1->y;
    bz = vy * r1->z;
    t1.x = bx;
    t1.y = by;
    t1.z = bz;
    sum.x = t0.x + t1.x;
    sum.y = t0.y + t1.y;
    sum.z = t0.z + t1.z;
    vz = v->z;
    cy = vz * r2->y;
    cx = vz * r2->x;
    cz = vz * r2->z;
    t2.y = cy;
    t2.x = cx;
    t2.z = cz;
    v1.x = sum.x + t2.x;
    v1.y = sum.y + t2.y;
    v1.z = sum.z + t2.z;
    v2.x = v1.x;
    v2.y = v1.y;
    v2.z = v1.z;
    v3.x = v2.x;
    v3.y = v2.y;
    v3.z = v2.z;
    v->x = v3.x;
    v->y = v3.y;
    v->z = v3.z;
}

/* The centre's turn: the original's row-one components are loaded into locals first, and its row-three products
 * and sums are written in x, y, z order, which fixes the turn's registers and its final store order. */
static __inline void turn_vector2(RwV3d *v, RwV3d *r0, RwV3d *r1, RwV3d *r2)
{
    RwV3d v3, v2, v1, sum, t0, t1, t2;
    float vx, vy, vz;
    float ax, ay, az, bx, by, bz, cx, cy, cz;

    vx = v->x;
    {
        float ry = r0->y;
        float rx = r0->x;
        float rz = r0->z;
        az = vx * rz;
        ax = vx * rx;
        ay = vx * ry;
    }
    t0.x = ax;
    t0.z = az;
    t0.y = ay;
    vy = v->y;
    bx = vy * r1->x;
    by = vy * r1->y;
    bz = vy * r1->z;
    t1.x = bx;
    t1.y = by;
    t1.z = bz;
    sum.x = t0.x + t1.x;
    sum.y = t0.y + t1.y;
    sum.z = t0.z + t1.z;
    vz = v->z;
    cx = vz * r2->x;
    cy = vz * r2->y;
    cz = vz * r2->z;
    t2.x = cx;
    t2.z = cz;
    t2.y = cy;
    v1.x = sum.x + t2.x;
    v1.y = sum.y + t2.y;
    v1.z = sum.z + t2.z;
    v2.x = v1.x;
    v2.y = v1.y;
    v2.z = v1.z;
    v3.x = v2.x;
    v3.y = v2.y;
    v3.z = v2.z;
    v->x = v3.x;
    v->y = v3.y;
    v->z = v3.z;
}

/* The record's size and centre from the box, and the size turned (the rest is the caller's: the original's words put
 * the size's abs and the centre's turn outside, and that is what puts size in v1 and centre in v0). */
static __inline void store_size_centre(RwBBox *box, RwV3d *centre, RwV3d *size, RwV3d *right, RwV3d *up, RwV3d *at)
{
    size->x = box->sup.x - box->inf.x;
    size->y = box->sup.y - box->inf.y;
    size->z = box->sup.z - box->inf.z;
    centre->x = box->sup.x + box->inf.x;
    centre->y = box->sup.y + box->inf.y;
    centre->z = box->sup.z + box->inf.z;
    centre->x *= 0.5f;
    centre->y *= 0.5f;
    centre->z *= 0.5f;
    turn_vector(size, right, up, at);
}

void model_group_measure(ModelRecord *record, void *stream, float scale)
{
    RwBBox box;

    if (!model_box_from_atomics(record->clump, &box)) {
        if (!model_read_bounds_chunk(stream, &box))
            return;
    }
    if (scale > 1e-6) {
        box.sup.x *= scale;
        box.sup.y *= scale;
        box.sup.z *= scale;
        box.inf.x *= scale;
        box.inf.y *= scale;
        box.inf.z *= scale;
    }
    store_size_centre(&box, &record->centre, &record->size, (RwV3d *)record->frame[0], (RwV3d *)record->frame[1], (RwV3d *)record->frame[2]);
    record->size.x = __builtin_fabsf(record->size.x);
    record->size.y = __builtin_fabsf(record->size.y);
    record->size.z = __builtin_fabsf(record->size.z);
    turn_vector2(&record->centre, (RwV3d *)record->frame[0], (RwV3d *)record->frame[1], (RwV3d *)record->frame[2]);
}

/* model_scale_atomic_cb 0x1bebc8 (no export entry: the export folds it into model_group_measure's range, so it is
 * written here, right after it, and compared as part of it). RpClumpForAllAtomics callback model_group_load
 * passes with the group's scale: multiplies the bounding sphere radius of each of the atomic's geometry's morph
 * targets by *scale; always returns the atomic, so the walk goes on (verified from the words). The sphere is
 * stored back whole, as RenderWare's RpMorphTargetSetBoundingSphere does (inferred): the copy compiles to nothing,
 * but it makes the loop read the count and the array again each time, as the original's does. The original has
 * two dead words before this function (an unreachable lwc1 and a nop); match_check.py compares it at its own
 * address. */
void *model_scale_atomic_cb(void *atomic, float *scale)
{
    RpGeometry *geometry = ((RpAtomic *)atomic)->geometry;
    float by = *scale;
    int i;

    for (i = 0; i < geometry->morph_count; i++)
    {
        RpMorphTarget *target = &geometry->morphTarget[i];
        RwSphere *sphere = &target->boundingSphere;

        sphere->radius *= by;
        target->boundingSphere = *sphere;
    }
    return atomic;
}
