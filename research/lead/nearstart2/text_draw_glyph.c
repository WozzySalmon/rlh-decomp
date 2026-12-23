/* text_draw_glyph 0x1b1178: UNCHECKED (match_check.py: NO MATCH, 266 words differ, ours 317 words, original 315; the frame, the saved registers and the head to +0x60 now match, but the registers of the loop's invariants (the original holds the source pixels in t9, the source stride in t7 and the destination stride in t8 where ours permutes them and reloads the destination stride per pixel), the scheduling of the load/convert sequence and of the pixel channels, the switch's duplicated glyph prelude, and the last call's int-to-char conversion (the original's value is already a char; ours adds sll/sra, 4 words) still differ).
 *
 * Draws one character into the target raster with alpha blending and advances the pen: a space just advances the pen x by 8. Otherwise the
 * glyph (character - 33) of the current font is copied from the font texture (bitmap_slots[25], the texture table at 0x3c1060; RwRasterLock'ed for reading) into the target (locked for writing)
 * at the pen position: for each pixel of the glyph's width x height, the source pixel's alpha / 255 blends its colour with the destination's, per channel,
 * clamped, on a 15-bit (format 0x100, 2 bytes) or 24/32-bit (0x600 / 0x500, 3 or 4 bytes) target; a pixel of alpha 0 is skipped. Then the pen x
 * advances by text_code_advance and both rasters are unlocked. Verified from the words; the 15-bit pixel is 1:5:5:5 with the top bit set on write. */

#include "text.h"
#include "renderware.h"
#include "burst.h"
#include "bitmap.h"

OWN(0x410408, Font *font_table);
OWN(0x410410, unsigned char font_current);

void text_draw_glyph(char c, void *raster)
{
    RwRasterInfo *dest = raster;
    RwRasterInfo *source;
    unsigned char *dest_pixels, *source_pixels;
    signed char index = c;
    register int bytes asm("$17");   /* pinned to s1: the original holds the pixel size there from the top; nothing else gives that */
    Glyph *glyph;
    int x, y, origin_x, origin_y;
    unsigned char *s, *d;
    unsigned char out[3];

    bytes = 0;
    if (index == ' ') {
        text_pen_x = text_pen_x + 8;
        return;
    }
    index = index - 33;
    source = (RwRasterInfo *)*(void **)bitmap_slots[text_font_texture(index)];
    dest_pixels = RwRasterLock(dest, 0, 1);
    source_pixels = RwRasterLock(source, 0, 2);
    {
    int dest_stride = dest->stride;
    int source_stride = source->stride;
    int w = source->width;
    int h = source->height;
    int format = dest->format_high << 8;
    format &= 0xf00;
    switch (format) {
    case 0x500:
        bytes = 4;
        break;
    case 0x600:
        bytes = 3;
        break;
    case 0x100:
        bytes = 2;
        break;
    }
    glyph = &font_table[font_current].glyphs[index];
    origin_x = (int)(glyph->u0 * w);
    origin_y = (int)(glyph->v0 * h);
    for (y = 0; y < glyph->height; y++) {
        for (x = 0; x < glyph->width; x++) {
            float alpha, inverse, v;
            s = source_pixels + ((origin_y + y) * source_stride + (origin_x + x) * 4);
            d = dest_pixels + ((text_pen_y + y) * dest_stride + (text_pen_x + x) * bytes);
            alpha = s[3] / 255.0f;
            inverse = 1.0f - alpha;

            if (alpha == 0.0f)
                continue;
            if (bytes == 2) {
                v = (s[0] >> 3) * alpha + (((*(unsigned short *)d) & 0x7c00) >> 10) * inverse;
                out[0] = v < 31.0f ? (int)v : 31;
                v = (s[1] >> 3) * alpha + (((*(unsigned short *)d) & 0x3e0) >> 5) * inverse;
                out[1] = v < 31.0f ? (int)v : 31;
                v = (s[2] >> 3) * alpha + ((*(unsigned short *)d) & 0x1f) * inverse;
                out[2] = v < 31.0f ? (int)v : 31;
                *(unsigned short *)d = 0x8000 | ((out[0] << 10) & 0x7c00) | ((out[1] << 5) & 0x3e0) | (out[2] & 0x1f);
            } else {
                v = s[0] * alpha + d[0] * inverse;
                out[0] = v < 255.0f ? (int)v : 255;
                v = s[1] * alpha + d[1] * inverse;
                out[1] = v < 255.0f ? (int)v : 255;
                v = s[2] * alpha + d[2] * inverse;
                out[2] = v < 255.0f ? (int)v : 255;
                d[0] = out[0];
                d[1] = out[1];
                d[2] = out[2];
            }
        }
    }
    }
    text_pen_x = text_pen_x + text_code_advance(index);
    RwRasterUnlock(source);
    RwRasterUnlock(dest);
}
