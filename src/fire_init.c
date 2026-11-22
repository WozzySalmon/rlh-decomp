/* fire_init 0x1b0530: byte for byte the original's (match_check.py: MATCH, 2026-11-21, FireData/FireBBox structs
 * with inlined v3_set/v3_add/v3_scale helpers and direct region->point_count loop bound).
 * Sets up a fire. With a region (FIRE_REGION) it takes the bounding box of the region's polygon points and stores
 * the box's middle in FIRE_REGION_CENTRE and the distance from there to the box's far corner in
 * FIRE_REGION_RADIUS. The original writes its box as (x, z, z) and keeps the box's z in both the y and z words of
 * the centre (verified from the disassembly: the y minimum and maximum are fed with the points' z as well); the
 * arithmetic is copied as it is. Then clears the flags and the burn time (verified). */
#include "fire.h"
#include "path.h"

/* Stays here: local view of the fire actor's data at actor +0x168 (verified offsets). */
typedef struct FireData {
    char pad_00[0x28];
    int region;          /* +0x28 FIRE_REGION (verified) */
    char pad_2c[0x24];
    int flags;           /* +0x50 FIRE_FLAGS (verified) */
    char pad_54[0x04];
    float burn_time;     /* +0x58 FIRE_BURN_TIME (verified) */
    char pad_5c[0x04];
    RwV3d centre;        /* +0x60 FIRE_REGION_CENTRE (verified) */
    float pad_6c;        /* +0x6c unused */
    float radius;        /* +0x70 FIRE_REGION_RADIUS (verified) */
} FireData;

/* Stays here: the 32-byte bounding box (min at sp+0, max at sp+16) on fire_init's stack (verified). */
typedef struct FireBBox {
    RwV3d min;
    float pad0;
    RwV3d max;
    float pad1;
} FireBBox;

static __inline__ void v3_set(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void v3_add(RwV3d *out, RwV3d *a, RwV3d *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void v3_scale(RwV3d *out, RwV3d *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

void fire_init(Actor *actor)
{
    FireData *d = (FireData *)ACTOR_DATA(actor);

    if (d->region) {
        Region *region = &region_table[d->region];
        float *point;
        FireBBox box;
        unsigned int i;

        v3_set(&box.min, 999999.0f, 999999.0f, 999999.0f);
        v3_set(&box.max, -999999.0f, -999999.0f, -999999.0f);
        point = region->points;
        for (i = 0; i < (unsigned int)region->point_count; i++, point += 2) {
            box.min.x = point[0] > box.min.x ? box.min.x : point[0];
            box.min.y = point[1] > box.min.y ? box.min.y : point[1];
            box.min.z = point[1] > box.min.z ? box.min.z : point[1];
            box.max.x = point[0] < box.max.x ? box.max.x : point[0];
            box.max.y = point[1] < box.max.y ? box.max.y : point[1];
            box.max.z = point[1] < box.max.z ? box.max.z : point[1];
        }
        v3_add(&d->centre, &box.max, &box.min);
        v3_scale(&d->centre, &d->centre, 0.5f);
        d->radius = vu0_sqrt((box.max.x - d->centre.x) * (box.max.x - d->centre.x)
                             + (box.max.z - d->centre.z) * (box.max.z - d->centre.z));
    }
    d->burn_time = 0.0f;
    d->flags = 0;
}
