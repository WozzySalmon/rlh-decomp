/* beam_create 0x1c56d0: takes the next slot of the 32-beam ring and sets a beam from `start` to `end`: widths, a
 * life of seconds x 30 + 0.5 updates, the 0xAARRGGBB colour as floats (kept twice), the texture row (clamped to 0
 * or 1) and a per-update alpha change of fade / 30; returns the slot. */
#include "fx.h"

int beam_create(RwV3d *start, RwV3d *end, unsigned int colour, int row, float start_width, float end_width, float repeat, float seconds, float fade)
{
    int slot = beam_next;
    Beam *beam = &beams[slot];
    int wide = 0;
    int life, i;

    if (row < 0)
        row = 0;
    else if (row >= 2)
        row = 1;
    beam->start = *start;
    beam->start_width = start_width;
    beam->quarter_a = 0.25f;
    beam->zero_18 = 0;
    beam->end = *end;
    beam->end_width = end_width;
    beam->quarter_b = 0.25f;
    beam->zero_38 = 0;
    if ((double)end_width > 1e-6)
        wide = (double)start_width > 1e-6;
    life = (int)(seconds * 30.0f + 0.5f);
    beam->colour[0] = (float)((colour >> 16) & 0xff);
    beam->colour[1] = (float)((colour >> 8) & 0xff);
    beam->colour[2] = (float)(colour & 0xff);
    beam->colour[3] = (float)(colour >> 24);
    beam->wide = wide;
    beam->life_total = life;
    beam->life = life;
    for (i = 0; i < 4; i++)
        beam->colour_start[i] = beam->colour[i];
    beam->fade = fade * (1.0f / 30.0f);
    if (beam_texture) {
        beam->texture_raster = *beam_texture;
        beam->particle_raster = *particle_texture;
    }
    beam_next = (slot + 1) % 32;
    beam->row = (float)row * 0.5f;
    beam->repeat = repeat;
    beam->scroll = -5.0f;
    beam->zero_4c = 0;
    beam->zero_58 = 0;
    return slot;
}
