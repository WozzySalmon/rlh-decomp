/* movie_subtitle_draw_text_line 0x161dd0: MATCH (match_check.py).
 * nudge: x_field holds SCISSOR's left edge and then TEX0's width, so its register is not a one-use one and the first `or`
 * takes the other operand's (verified in the compiler's dumps; that the original shared one variable there is inferred.
 * Found by GPT-6.3 Astra, 2026-12-25).
 * Builds the GS packet for one line of subtitle text (verified: disassembly; roles inferred, see the prototype's
 * comment in movie_subtitle.h). Units are sixteenths of a pixel. With `flag` set it first writes a ten-quadword
 * header: the scissor (the box x .. x + box_width, y .. y + box_height, clipped to 0 and the screen's size),
 * test, alpha, tex1 and prim settings, the font's TEX0 (texture block, width, log2 size, PSMT4, palette at the display
 * base) and the colour in RGBAQ, then leaves a quadword for the REGLIST giftag. Then for each character: after one
 * that is not a control or space (code above 32) and before another, adds the kerning-table entry scaled by the x
 * scale to the pen (unless the font has no table); a code of 32 or less advances the pen by the font's space width;
 * any other draws a glyph (when `flag` is set: two vertices, UV and XYZ2, at the pen plus the glyph's scaled offsets,
 * y shifted down by the vshift) and advances by the glyph's scaled advance. Then (flag set) aligns the glyphs:
 * 'C' and 'R' shift them by half or all of the box's remaining width, 'J' spreads the remaining width over the gaps
 * between the characters (character i moves by i gaps; a space counts but has no vertices), 'L' or anything else
 * leaves them. Finally fills in the giftag (NLOOP = glyph count, REGLIST UV, XYZ2, UV, XYZ2), appends a trailer
 * that restores the full scissor and returns the packet's end address. Returns 0 when `flag` is 0. */
#include "movie_subtitle.h"
#include "system.h"

OWN(0x40fb5c, int movie_subtitle_vshift);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* The font's glyph block seen as half glyphs of 16 bytes: glyph c is halves c * 2 (corners) and c * 2 + 1 (whose x0 is
 * the advance), as the original indexes it (verified). */
typedef struct GlyphHalf {
    unsigned short u0, v0, u1, v1;
    short x0, y0, x1, y1;
} GlyphHalf;
typedef struct GlyphTable {
    GlyphHalf half[512];
    signed char *kerning;
} GlyphTable;
#define GLYPHS ((GlyphTable *)movie_subtitle_fonts[font].glyphs)->half
/* A quadword of the packet, written as the two registers, or in parts for a vertex (inferred: the original's reloads
 * after each store fit a union). */
typedef union Quad {
    unsigned long d[2];
    int w[4];
    unsigned short u[8];
    short h[8];
} Quad;
#define QUADS ((Quad *)packet)
#define QUAD_AT(k) ((Quad *)((k) * 16 + packet))

/* the GS registers SCISSOR_1 and TEX0_1 */
static __inline__ unsigned long scissor(long y1, long x1, long y0, long x0)
{
    long a = x0 | (y1 << 48);
    long b = (y0 << 32) | (x1 << 16);

    return a | b;
}

static __inline__ unsigned long tex0(long tbp, long tbw, long psm, long tw, long th, long tcc, long cbp, long cld)
{
    return tbp | (psm << 20) | (tw << 26) | (tbw << 14) | (th << 30) | (tcc << 34) | (cbp << 37) | (cld << 61);
}

unsigned int movie_subtitle_draw_text_line(unsigned int packet, int x, int y, int box_width, int box_height,
                                           int colour, signed char align, int font, float scale_x, float scale_y,
                                           const char *text, int *out_a, int *out_b, int flag)
{
    Quad *vertex;
    const char *c;
    int baseline;
    int spare;
    unsigned int i;
    int first;
    unsigned int count = 0;
    unsigned int previous;
    unsigned int current = 0;
    int quad = 0;
    int pen = 0;
    int height = (int)((float)((movie_subtitle_fonts[font].point_size + 6) << 4) * scale_y) >> movie_subtitle_vshift;

    if (flag) {
        long x_field, tbp, tbw;
        int left = x >= 0 ? x : 0;
        int right = MIN(movie_subtitle_screen_width - 1, x + box_width);
        int top = y >= 0 ? y : 0;
        int bottom = MIN(movie_subtitle_screen_height - 1, y + box_height);

        QUADS[0].d[0] = 0x1000000000000005UL;
        QUADS[0].d[1] = 14;
        x_field = left;
        QUADS[1].d[0] = scissor(bottom, right, top, x_field);
        QUADS[1].d[1] = 64;
        QUADS[2].d[0] = 0x20000;
        QUADS[2].d[1] = 71;
        QUADS[3].d[0] = 68;
        QUADS[3].d[1] = 66;
        QUADS[4].d[0] = 352;
        QUADS[4].d[1] = 20;
        QUADS[5].d[0] = 342;
        QUADS[5].d[1] = 0;
        QUADS[6].d[0] = 0x1000000000000001UL;
        QUADS[6].d[1] = 14;
        tbp = movie_subtitle_fonts[font].tbp;
        tbw = movie_subtitle_fonts[font].width_blocks;
        x_field = movie_subtitle_fonts[font].log2_width;
        QUADS[7].d[0] = tex0(tbp, tbw, 20, x_field, movie_subtitle_fonts[font].log2_height, 1, movie_subtitle_display_base, 1);
        QUADS[7].d[1] = 6;
        QUADS[8].d[0] = 0x1000000000000001UL;
        QUADS[8].d[1] = 14;
        QUADS[9].d[0] = colour;
        QUADS[9].d[1] = 1;
        x = (x + 1728) << 4;
        y = (y + 1936) << 4;
        quad = 10;
    }
    first = quad;
    quad++;
    vertex = QUAD_AT(quad);
    baseline = y + height;
    c = text;
    for (i = 0; i < strlen(text); i++) {
        int glyph = *c * 2;

        previous = current;
        current = *(unsigned char *)c;
        if (previous > 32 && current > 32 && !movie_subtitle_fonts[font].flat)
            pen += (int)((float)movie_subtitle_fonts[font].glyphs->kerning[(previous - 32) * 224 + (current - 32)] * scale_x);
        if (current > 32) {
            if (flag) {
                quad += 2;
                count++;
                vertex->u[0] = GLYPHS[glyph].u0;
                vertex->u[1] = GLYPHS[glyph].v0;
                vertex->h[4] = x + pen + (int)((float)GLYPHS[glyph].x0 * scale_x);
                vertex->h[5] = baseline + ((int)((float)GLYPHS[glyph].y0 * scale_y) >> movie_subtitle_vshift);
                vertex->w[3] = 1;
                vertex++;
                vertex->u[0] = GLYPHS[glyph].u1;
                vertex->u[1] = GLYPHS[glyph].v1;
                vertex->h[4] = x + pen + (int)((float)GLYPHS[glyph].x1 * scale_x);
                vertex->h[5] = baseline + ((int)((float)GLYPHS[glyph].y1 * scale_y) >> movie_subtitle_vshift);
                vertex->w[3] = 1;
                vertex++;
            }
            pen += (int)((float)GLYPHS[glyph + 1].x0 * scale_x);
        } else {
            pen += (int)((float)movie_subtitle_fonts[font].space_width * scale_x);
        }
        c++;
    }
    if (flag) {
        if (align == 'L') {
        } else if (align == 'C' || align == 'R') {
            spare = box_width * 16 - pen;
            if (align == 'C')
                spare >>= 1;
            for (i = 0; i < count; i++) {
                QUAD_AT(first + 1 + i * 2)->h[4] += spare;
                QUAD_AT(first + 2 + i * 2)->h[4] += spare;
            }
        } else if (align == 'J') {
            if (strlen(text) >= 2) {
                int shift;
                int k = 0;

                spare = (unsigned int)(box_width * 16 - pen) / (strlen(text) - 1);
                for (i = 0; i < strlen(text); i++) {
                    if (text[i] > 32) {
                        QUAD_AT(first + 1 + k * 2)->h[4] += spare * i;
                        QUAD_AT(first + 2 + k * 2)->h[4] += spare * i;
                        k++;
                    }
                }
            }
        }
    }
    if (flag) {
        QUAD_AT(first)->d[0] = (unsigned long)count | (0x8800UL << 47);
        QUAD_AT(first)->d[1] = 21331;
        QUAD_AT(quad)->d[0] = 0x1000000000008001UL;
        QUAD_AT(quad)->d[1] = 14;
        quad++;
        QUAD_AT(quad)->d[0] = ((0xdf80UL << 32) | 0xff80) << 9;
        QUAD_AT(quad)->d[1] = 64;
        quad++;
        return packet + quad * 16;
    }
    return 0;
}
