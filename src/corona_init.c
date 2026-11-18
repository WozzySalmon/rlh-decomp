/* corona_init 0x1ae740: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the corona count
 * store is written through a void ** (same bits), giving it a different alias set; with the active flag stored
 * first, sched2 then issues li a0,1 before addiu t0,t0,1).
 * Makes a corona (light flare) for an actor (verified from the words; roles inferred from the port's notes): sets up the pool on first use, takes a run of points from the
 * level's point set named by the actor's data (alloc_points), fills the next pool entry with the size, colour (alpha clamped to 0..255), point count and run, loads corona.bmp
 * into bitmap slot 52 when it is missing, copies the point set's positions into the run and marks the corona active. */
#include "corona.h"
#include "bitmap.h"
#include "path.h"
#include "spline.h"

OWN(0x410320, int corona_count);
OWN(0x410328, int corona_ready);

#define data ((CoronaData *)actor)

void corona_init(Actor *actor)
{
    /* nudge: the original keeps the corona in s1; the data block takes the parameter's register s0 */
    register Corona *corona asm("$17");
    /* nudge: the original's byte offset of the pool entry sits in v1 (set and used with no call between) */
    register int offset asm("$3");
    unsigned int type;
    CoronaColour colour;
    int count;
    int first;
    int i;
    float *src;
    CoronaPoint *dst;
    Spline *sp;
    void *pts;
    int step32;
    int step16;
    int index;
    int prod;
    int active;
    int total;
    /* nudge: the original keeps the 28-byte stride in v0 */
    register int stride asm("$2");
    /* nudge: the original holds the point-run pointer in t3 across the loop */
    register CoronaPoint *points asm("$11");
    /* nudge: the original's final address is in v1 and its flag value in a0 */
    register Corona *last asm("$3");

    if (!corona_ready)
        corona_reset();
    if (corona_count >= CORONA_MAX)
        return;
    actor = (Actor *)CORONA_DATA(actor);
    type = data->point_set;
    if (type >= 512)
        return;
    count = camera_spline_table[type].count;
    if (count == 0)
        return;
    first = corona_alloc_points(&count);
    if (first < 0)
        return;
    offset = corona_count * sizeof(Corona);
    corona = (Corona *)((char *)coronas + offset);
    data->index = corona_count;
    /* nudge: the original loads the whole colour word for the red channel, and the bytes for green and blue */
    colour.r = *(volatile unsigned int *)&data->colour >> 16;
    corona->size = data->size;
    colour.b = ((unsigned char *)&data->colour)[0];
    colour.g = ((unsigned char *)&data->colour)[1];
    if (data->alpha < 0)
        data->alpha = 0;
    else if (data->alpha > 255)
        data->alpha = 255;
    colour.alpha = data->alpha;
    corona->colour = colour;
    corona->points = &corona_points[first];
    corona->count = count;
    if (bitmap_slots[52] == 0)
        bitmap_slot_load_default("corona.bmp", "coronaMask.bmp", 52);
    if (bitmap_slots[52] == 0)
        return;
    /* nudge: keep the points load before the texture stores, as in the original */
    corona->texture_word = *(int *)bitmap_slots[52];
    i = 0;
    /* nudge: the output reads the points pointer the input supplies; no instruction is emitted, and the
     * points load stays here, as in the original. */
    asm volatile("" : "=r"(points) : "0"(corona->points));
    corona->texture = bitmap_slots[52];
    if (count > 0) {
        i = 0;
        do {
            sp = (Spline *)((unsigned int)(type * sizeof(Spline)) + (unsigned int)camera_spline_table);
            step32 = i * 32;
            pts = sp->points;
            step16 = i * 16;
            dst = (CoronaPoint *)((CoronaPoint *)((unsigned int)step16 + (unsigned int)points));
            src = (float *)((float *)((unsigned int)step32 + (unsigned int)pts));
            dst->x = src[0];
            dst->y = src[1];
            dst->z = src[2];
        } while (++i < count);
    }
    index = data->index;
    total = corona_count;
    stride = 28;
    prod = index * stride;
    coronas[index].active = 1;
    /* nudge: the pointer spelling gives the count store its own alias set. Without it the count increment
     * outranks the flag constant in sched2 and the two constants are emitted in the wrong order. */
    *(void **)&corona_count = (void *)(long)(total + 1);

}
#undef data
