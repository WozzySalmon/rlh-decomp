/* corona_init 0x1ae740: UNCHECKED (match_check.py: NO MATCH, 44 words differ, ours 125 words, original 125; the colour block's statement order, the count local's register, the copy loop's source and destination registers, and the last block's order and registers still differ).
 * Makes a corona (light flare) for an actor (verified from the words; roles inferred from the port's notes): sets up the pool on first use, takes a run of points from the
 * level's point set named by the actor's data (alloc_points), fills the next pool entry with the size, colour (alpha clamped to 0..255), point count and run, loads corona.bmp
 * into bitmap slot 52 when it is missing, copies the point set's positions into the run and marks the corona active. */
#include "corona.h"
#include "bitmap.h"
#include "path.h"
#include "spline.h"

OWN(0x410320, int corona_count);
OWN(0x410328, int corona_ready);

void corona_init(Actor *actor)
{
    CoronaData *data;
    /* nudge: with the corona pointer in $17 the data block stays in the parameter's own register ($16) as the
     * original's does */
    register Corona *corona asm("$17");
    unsigned int type;
    CoronaColour colour;
    int count;
    int first;
    int i;
    float *src;
    CoronaPoint *dst;

    if (!corona_ready)
        corona_reset();
    if (corona_count >= CORONA_MAX)
        return;
    data = CORONA_DATA(actor);
    type = data->point_set;
    if (type >= 512)
        return;
    count = camera_spline_table[type].count;
    if (count == 0)
        return;
    first = corona_alloc_points(&count);
    if (first < 0)
        return;
    corona = &coronas[corona_count];
    /* nudge: the original reads the colour word whole for r (not a halfword) and the other two channels as bytes,
     * in this statement order, with the index store between them */
    colour.r = *(volatile unsigned int *)&data->colour >> 16;
    colour.b = ((unsigned char *)&data->colour)[0];
    data->index = corona_count;
    corona->size = data->size;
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
    corona->texture_word = *(int *)bitmap_slots[52];
    corona->texture = bitmap_slots[52];
    for (i = 0; i < count; i++) {
        src = (float *)((char *)camera_spline_table[type].points + i * 32);
        dst = &corona->points[i];
        dst->x = src[0];
        dst->y = src[1];
        dst->z = src[2];
    }
    corona_count++;
    coronas[data->index].active = 1;
}
