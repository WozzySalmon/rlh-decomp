/* fire_init 0x1b0530: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the box is one
 * float[8] on the stack (min at 0, max at 16) with the kind's record read off one base (actor+0x168) for every
 * field, a pointer into the box for two of its starting stores, and compiler nudges: volatile ordering of the
 * count and starting stores, float register pins, one memory barrier before the radius).
 * Sets up a fire. With a region (FIRE_REGION) it takes the bounding box of the region's polygon points and stores
 * the box's middle in FIRE_REGION_CENTRE and the distance from there to the box's far corner in
 * FIRE_REGION_RADIUS. The original writes its box as (x, z, z) and keeps the box's z in both the y and z words of
 * the centre (verified from the disassembly: the y minimum and maximum are fed with the points' z as well); the
 * arithmetic is copied as it is. Then clears the flags and the burn time (verified). */
#include "fire.h"
#include "path.h"

void fire_init(Actor *actor)
{
    /* d is the kind's record (the original reads every field off one base at actor+0x168): +40 FIRE_REGION, +80 FIRE_FLAGS, +88 FIRE_BURN_TIME, +96/+100/+104 FIRE_REGION_CENTRE (x, y, z), +112 FIRE_REGION_RADIUS. The centre's y and z go through `centre` (actor+0x1c8), as the original does. */
    char *d = ACTOR_DATA(actor);

    if (*(int *)(d + 40)) {
        Region *region = &region_table[*(int *)(d + 40)];
        /* nudge: volatile reads and stores here fix the order the original schedules them in (count first, the two stores through mx, then the points pointer last in the branch delay slot); no instruction changes */
        unsigned int count = *(volatile unsigned int *)&region->point_count;
        float *point;
        float box[8]; /* 0..2 the minimum (x, y, z), 4..6 the maximum, 3 and 7 unused */
        unsigned int i;
        float *mx;
        RwV3d *centre;
        /* nudge: float pins ($f0-$f3) give the original's registers; no call lies between their set and use (vu0_sqrt is inline) */
        register float ly asm("$f3");
        register float hy asm("$f0");
        register float vy asm("$f1");
        register float vz asm("$f2");

        box[0] = 999999.0f;
        box[1] = 999999.0f;
        box[2] = 999999.0f;
        box[4] = -999999.0f;
        mx = &box[4];
        *(volatile float *)&mx[2] = -999999.0f;
        *(volatile float *)&mx[1] = -999999.0f;
        point = region->points;
        for (i = 0; i < count; i++, point += 2) {
            box[0] = point[0] > box[0] ? box[0] : point[0];
            box[1] = point[1] > box[1] ? box[1] : point[1];
            box[2] = point[1] > box[2] ? box[2] : point[1];
            box[4] = point[0] < box[4] ? box[4] : point[0];
            box[5] = point[1] < box[5] ? box[5] : point[1];
            box[6] = point[1] < box[6] ? box[6] : point[1];
        }
        centre = &FIRE_REGION_CENTRE(actor);
        *(float *)(d + 96) = box[4] + box[0];
        ly = box[1];
        hy = box[5];
        centre->y = hy + ly;
        centre->z = box[6] + box[2];
        *(float *)(d + 96) = *(float *)(d + 96) * 0.5f;
        vy = centre->y;
        vz = centre->z;
        centre->y = vy * 0.5f;
        centre->z = vz * 0.5f;
        asm volatile("" ::: "memory"); /* nudge: the original reloads the box after the centre stores */
        *(float *)(d + 112) = vu0_sqrt((box[4] - *(float *)(d + 96)) * (box[4] - *(float *)(d + 96)) + (box[6] - *(float *)(d + 104)) * (box[6] - *(float *)(d + 104)));
    }
    *(float *)(d + 88) = 0;
    *(int *)(d + 80) = 0;
}
