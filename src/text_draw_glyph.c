/* text_draw_glyph 0x1b1178: UNCHECKED (match_check.py: NO MATCH, 84 words differ, ours 313 words, original 315;
 * 25 aligned. 2026-11-21: the two clamped channels as short (was 129 words as unsigned short and unsigned char;
 * an int is worse). Left: the original has no extension at all after the conversion where ours sign-extends, it
 * keeps a jump at the end of each of those clamps' then arms, and the 31.0f / 255.0f limit is loaded again only
 * on a clamp's else path, so ours is 2 words short;
 * 2026-11-20: was a forced match, its two register pins and five empty asms dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: pinning the 15-bit blue clamp to a1 and the 24-bit channel-2 clamp to v1,
 * folding the top bit into the red term of the 15-bit pack, and tying the green channel's source byte load before
 * its sum.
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
    int bytes;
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
            float alpha, inverse, lim1, lim2;
            s = source_pixels + ((origin_y + y) * source_stride + (origin_x + x) * 4);
            d = dest_pixels + ((text_pen_y + y) * dest_stride + (text_pen_x + x) * bytes);
            alpha = s[3] / 255.0f;
            inverse = 1.0f - alpha;

            if (alpha == 0.0f)
                continue;
            if (bytes == 2) {
                float r, g, b;
                short blue;   /* the clamped blue, 0..31 (its type is open: the original has no extension after the conversion) */
                r = (s[0] >> 3) * alpha + (((*(unsigned short *)d) & 0x7c00) >> 10) * inverse;
                out[0] = r < 31.0f ? (int)r : 31;
                lim1 = 31.0f;
                g = (s[1] >> 3) * alpha + (((*(unsigned short *)d) & 0x3e0) >> 5) * inverse;
                out[1] = g < lim1 ? (int)g : 31;
                lim2 = 31.0f;
                b = (s[2] >> 3) * alpha + ((*(unsigned short *)d) & 0x1f) * inverse;
                if (b < lim2) blue = (int)b; else blue = 31;
                out[2] = blue;
                *(unsigned short *)d = (((out[0] << 10) & 0x7c00) + 0x8000U) | ((out[1] << 5) & 0x3e0) | (blue & 0x1f);
            } else {
                float r, g, b;
                short b2;   /* the clamped third channel, 0..255 (type open, as blue above) */
                int sv;
                r = s[0] * alpha + d[0] * inverse;
                out[0] = r < 255.0f ? (int)r : 255;
                lim1 = 255.0f;
                sv = s[1]; 
                g = sv * alpha + d[1] * inverse;
                lim2 = lim1;
                if (g < lim1) out[1] = (int)g;
                else {
                    out[1] = 255;
                    lim2 = 255.0f;
                }
                b = s[2] * alpha + d[2] * inverse;
                if (b < lim2) b2 = (int)b; else b2 = 255;
                out[2] = b2;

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
