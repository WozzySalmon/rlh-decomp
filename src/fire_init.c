/* fire_init 0x1b0530: UNCHECKED (match_check.py: NO MATCH, 41 words differ, ours 120 words, original 122; the
 * centre sums load their stack words into different float registers and roll them differently in the radius
 * block, and the original has two assembler nops ours lacks).
 * The forced match's notes:
 * the box is one float[8] on the stack (min at 0, max at 16) with the kind's record read off one base
 * (actor+0x168) for every field, a pointer into the box for two of its starting stores, and compiler nudges:
 * volatile ordering of the count and starting stores, float register pins, one memory barrier before the radius.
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
        unsigned int count = *(unsigned int *)&region->point_count;
        float *point;
        float box[8]; /* 0..2 the minimum (x, y, z), 4..6 the maximum, 3 and 7 unused */
        unsigned int i;
        float *mx;
        RwV3d *centre;
        float ly;
        float hy;
        float vy;
        float vz;

        box[0] = 999999.0f;
        box[1] = 999999.0f;
        box[2] = 999999.0f;
        box[4] = -999999.0f;
        mx = &box[4];
        mx[1] = -999999.0f;
        mx[2] = -999999.0f;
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
        ly = box[1];
        hy = box[5];
        *(float *)(d + 96) = box[4] + box[0];
        centre->z = box[6] + box[2];
        centre->y = ly + hy;
        *(float *)(d + 96) = *(float *)(d + 96) * 0.5f;
        vy = centre->y;
        vz = centre->z;
        centre->y = vy * 0.5f;
        centre->z = vz * 0.5f;
        *(float *)(d + 112) = vu0_sqrt((box[4] - *(float *)(d + 96)) * (box[4] - *(float *)(d + 96)) + (box[6] - *(float *)(d + 104)) * (box[6] - *(float *)(d + 104)));
    }
    *(float *)(d + 88) = 0;
    *(int *)(d + 80) = 0;
}
