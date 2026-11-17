/* beam_create 0x1c56d0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, an identity asm tie on the end-field base with the beam base as an input holds the end address add until after the start address add). Takes the next slot of the 32-beam ring and sets a beam from `start` to `end`: widths, a life of seconds x 30 + 0.5 updates, the 0xAARRGGBB colour as floats (kept twice), the texture row (clamped to 0 or 1) and a per-update alpha change of fade / 30; returns the slot. */
#include "fx.h"
#include "bitmap.h"

OWN(0x410584, int beam_next);

int beam_create(RwV3d *start, RwV3d *end, unsigned int colour, int row, float start_width, float end_width, float repeat, float seconds, float fade)
{
    register int r asm("$17");   /* nudge: the original keeps the texture row in s1 */
    int slot;
    Beam *beam;
    RwV3d *dst;
    int wide;
    int life;
    register float sx asm("$f0");
    register float c0 asm("$f4");
    register float c1 asm("$f5");
    int off;
    RwV3d *sp;
    char *end_base;

    r = row;
    if (r < 0)
        r = 0;
    else if (r >= 2)
        r = 1;
    slot = beam_next;
    /* nudge: the offset copy gives the daddu v0,s2,zero and the second address add */
    asm("" : "=r"(off) : "0"(slot * 800));
    beam = &beams[slot];
    sp = (RwV3d *)((char *)beams + off);
    sx = start->x;
    sp->x = sx;
    sp->y = start->y;
    sp->z = start->z;
    beam->start_width = start_width;
    beam->quarter_a = 0.25f;
    *(float *)&beam->zero_18 = 0.0f;
    end_base = (char *)&beams[0].end;
    /* nudge: the beam-base input holds the end address add until after the start address add */
    asm("" : "=r"(end_base) : "0"(end_base), "r"(beam));
    dst = (RwV3d *)(slot * 800 + (int)end_base);
    dst->x = end->x;
    dst->y = end->y;
    dst->z = end->z;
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
    c0 = ((unsigned char *)&colour)[2];
    c1 = ((unsigned char *)&colour)[1];
    beam->colour[0] = c0;
    beam->colour[1] = c1;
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
