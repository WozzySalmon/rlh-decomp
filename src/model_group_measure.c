/* model_group_measure 0x1be888: UNCHECKED (match_check.py: NO MATCH, 114 words differ, ours 206 words, original
 * 227 (its last 21 words are two dead words after the return and the callback merged in from +0x340); every word
 * up to +0x15c matches, the size and centre stores and the size's turn; then the turned-vector blocks' loads,
 * multiplies and copy stores are scheduled and allocated to other registers (the original keeps r1->x, the
 * vector's y and z and its three copies in fewer registers)).
 * Measures a model group's box (inferred from the words). Takes the box of the clump's helper atomics, or failing
 * that the bounds chunk of the stream (returns if neither), scales it by `scale` when that is above 1e-6, then
 * stores the record's size (sup - inf, then its absolute values) and centre ((sup + inf) / 2), each turned by the
 * first three rows of the record's axis matrix. */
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
    float vx, vy, vz;

    vx = v->x;
    t0.z = vx * r0->z;
    t0.x = vx * r0->x;
    t0.y = vx * r0->y;
    vy = v->y;
    t1.x = vy * r1->x;
    t1.z = vy * r1->z;
    t1.y = vy * r1->y;
    sum.x = t0.x + t1.x;
    sum.y = t0.y + t1.y;
    sum.z = t0.z + t1.z;
    vz = v->z;
    t2.z = vz * r2->z;
    t2.y = vz * r2->y;
    t2.x = vz * r2->x;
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
    record->size.x = fabs_f(record->size.x);
    record->size.y = fabs_f(record->size.y);
    record->size.z = fabs_f(record->size.z);
    turn_vector(&record->centre, (RwV3d *)record->frame[0], (RwV3d *)record->frame[1], (RwV3d *)record->frame[2]);
}
