/* text_draw_glyph 0x1b1178: UNCHECKED (match_check.py: NO MATCH, 311 words differ, ours 302 words, original 315; a first translation only, three check runs: the original keeps one more value in a saved register (s4 = the destination pixels) and the stack frame is 112 bytes, ours 96, so every later word is off).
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

int text_code_advance(char c);

void text_draw_glyph(char c, void *raster)
{
    RwRasterInfo *dest = raster;
    RwRasterInfo *source;
    unsigned char *dest_pixels, *source_pixels;
    int bytes = 0;
    int index = c;
    Glyph *glyph;
    int x, y, origin_x, origin_y, format;
    float width_f, height_f;
    unsigned char out[3];

    if (index == ' ') {
        text_pen_x = text_pen_x + 8;
        return;
    }
    index = (char)(index - 33);
    source = (RwRasterInfo *)*(void **)bitmap_slots[text_font_texture(index)];
    dest_pixels = RwRasterLock(dest, 0, 1);
    source_pixels = RwRasterLock(source, 0, 2);
    format = (dest->format_high << 8) & 0xf00;
    if (format == 0x500)
        bytes = 4;
    else if (format == 0x600)
        bytes = 3;
    else if (format == 0x100)
        bytes = 2;
    glyph = &font_table[font_current].glyphs[index];
    width_f = source->width;
    height_f = source->height;
    origin_x = (int)(glyph->u0 * width_f);
    origin_y = (int)(glyph->v0 * height_f);
    for (y = 0; y < glyph->height; y++) {
        for (x = 0; x < glyph->width; x++) {
            unsigned char *s = source_pixels + (origin_y + y) * source->stride + (origin_x + x) * 4;
            unsigned char *d = dest_pixels + (text_pen_y + y) * dest->stride + (text_pen_x + x) * bytes;
            float alpha = s[3] / 255.0f;
            float inverse = 1.0f - alpha;
            float v;

            if (alpha == 0.0f)
                continue;
            if (bytes == 2) {
                unsigned short pixel = *(unsigned short *)d;

                v = (s[0] >> 3) * alpha + ((pixel & 0x7c00) >> 10) * inverse;
                out[0] = v < 31.0f ? (int)v : 31;
                v = (s[1] >> 3) * alpha + ((pixel & 0x3e0) >> 5) * inverse;
                out[1] = v < 31.0f ? (int)v : 31;
                v = (s[2] >> 3) * alpha + (pixel & 0x1f) * inverse;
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
    text_pen_x = text_pen_x + text_code_advance(index);
    RwRasterUnlock(source);
    RwRasterUnlock(dest);
}
