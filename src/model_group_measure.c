/* model_group_measure 0x1be888: UNCHECKED (match_check.py: NO MATCH, 149 words differ, ours 214 words, original 227 (13 are the callback merged in after the function, from +0x340); the code is the same computation with the same stack layout, but the scheduling of the turned-vector temporaries and the size and centre pointers' registers differ). measures a model group's box (inferred from the words). Takes the box of the clump's helper atomics, or failing that the bounds chunk of the stream (returns if neither), scales it by `scale` when that is above 1e-6, then stores the record's size (sup - inf, then its absolute values) and centre ((sup + inf) / 2), each turned by the first three rows of the record's axis matrix. */
#include "model.h"

static __inline float fabs_f(float x)   /* abs.s, as actor_integrate does */
{
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static __inline void turn_vector(RwV3d *v, RwV3d *r0, RwV3d *r1, RwV3d *r2)
{
    RwV3d v3, v2, v1, sum, t0, t1, t2;

    t0.z = v->x * r0->z;
    t0.y = v->x * r0->y;
    t0.x = v->x * r0->x;
    t1.z = v->y * r1->z;
    t1.y = v->y * r1->y;
    t1.x = v->y * r1->x;
    sum.x = t0.x + t1.x;
    sum.y = t0.y + t1.y;
    sum.z = t0.z + t1.z;
    t2.z = v->z * r2->z;
    t2.y = v->z * r2->y;
    t2.x = v->z * r2->x;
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

static __inline void store_turned(RwBBox *box, RwV3d *centre, RwV3d *size, RwV3d *right, RwV3d *up, RwV3d *at)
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
    size->x = fabs_f(size->x);
    size->y = fabs_f(size->y);
    size->z = fabs_f(size->z);
    turn_vector(centre, right, up, at);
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
    store_turned(&box, &record->centre, &record->size, (RwV3d *)record->frame[0], (RwV3d *)record->frame[1], (RwV3d *)record->frame[2]);
}
