/* beam_create 0x1c56d0: byte for byte the original's (match_check.py: MATCH).
 * Takes the next slot of the 32-beam ring and sets a beam from `start` to `end`: widths, a life of seconds x 30 +
 * 0.5 updates, the 0xAARRGGBB colour as floats (kept twice), the texture row (clamped to 0 or 1) and a per-update
 * alpha change of fade / 30; returns the slot. */
#include "fx.h"
#include "bitmap.h"

OWN(0x410584, int beam_next);

/* nudge: copying start and end through an inline helper before taking `beam = &beams[slot]`
 * keeps separate base pointers for start and end and matches the register allocation. */
static __inline__ void vec3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int beam_create(RwV3d *start, RwV3d *end, unsigned int colour, int row, float start_width, float end_width,
                float repeat, float seconds, float fade)
{
    int r;
    int slot;
    Beam *beam;
    int wide;
    int life;

    r = row;
    if (r < 0)
        r = 0;
    else if (r >= 2)
        r = 1;
    slot = beam_next;
    vec3_copy(&beams[slot].start, start);
    beam = &beams[slot];
    beam->start_width = start_width;
    beam->quarter_a = 0.25f;
    *(float *)&beam->zero_18 = 0.0f;
    vec3_copy(&beams[slot].end, end);
    beam->quarter_b = 0.25f;
    beam->end_width = end_width;
    *(float *)&beam->zero_38 = 0.0f;
    wide = 0;
    if ((double)end_width > 1e-6)
        wide = (double)start_width > 1e-6;
    life = (int)(seconds * 30.0f + 0.5f);
    beam->wide = wide;
    beam->life = life;
    beam->life_total = life;
    beam->colour[0] = ((unsigned char *)&colour)[2];
    beam->colour[1] = ((unsigned char *)&colour)[1];
    beam->colour[2] = ((unsigned char *)&colour)[0];
    beam->colour[3] = ((unsigned char *)&colour)[3];
    memcpy(beams[slot].colour_start, beams[slot].colour, 16);
    beam->fade = fade * (1.0f / 30.0f);
    if (bitmap_slots[66]) {
        beam->texture_raster = *(void **)bitmap_slots[66];
        beam->particle_raster = *(void **)bitmap_slots[1];
    }
    beam->repeat = repeat;
    beam->scroll = -5.0f;
    *(float *)&beam->zero_4c = 0.0f;
    *(float *)&beam->zero_58 = 0.0f;
    beam->row = (float)r * 0.5f;
    beam_next = (slot + 1) % 32;
    return slot;
}
