/* movie_subtitle_draw_text_line 0x161dd0: UNCHECKED (match_check.py: NO MATCH, 301 words differ, ours 428 words,
 * original 428; the original's frame layout and register assignment: our four volatile locals take the frame's
 * first 16 bytes where the original spills box width, colour, alignment and font there, so every slot offset and
 * most registers differ, and the header block's store schedule follows from that).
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
 * between the characters (a gap is also added for each space, which has no vertices), 'L' or anything else leaves
 * them. Finally fills in the giftag (NLOOP = glyph count, REGLIST UV, XYZ2, UV, XYZ2), appends a trailer
 * that restores the full scissor and returns the packet's end address. Returns 0 when `flag` is 0. */
#include "movie_subtitle.h"
#include "system.h"

OWN(0x40fb5c, int movie_subtitle_vshift);

unsigned int movie_subtitle_draw_text_line(unsigned int packet, int x, int y, int box_width, int box_height,
                                           int colour, signed char align, int font, float scale_x, float scale_y,
                                           const char *text, int *out_a, int *out_b, int flag)
{
    register unsigned long *pk asm("$20") = (unsigned long *)packet;  /* nudge: the original keeps the packet in s4 */
    /* nudge (batch r1679): the original keeps the line height, the previous and the current character and the
     * alignment shift in its frame and re-reads them, where a plain local of ours sits in a register; these four
     * `volatile`s give that frame traffic (they change no result). The original's slots sit lower in its frame
     * (its glyph, vertex and cursor values hold every saved register). These `volatile`s and the four register
     * pins are the closest shape found (392 words differing -> 301; cmp.py). Deleting any one of the `volatile`s
     * puts a reload spill slot one step lower and loses 12 to 80 words (batch r1867 swept all 32 combinations). */
    volatile int line_height = (int)((float)((movie_subtitle_fonts[font].point_size + 6) << 4) * scale_y) >> movie_subtitle_vshift;
    int first = 0;
    int quad;
    register int pen asm("$21") = 0;  /* nudge: the original keeps the pen in s5 */
    volatile int prev = 0;
    int count = 0;
    register int i asm("$19");  /* nudge: the original keeps the loop counter in s3 */
    register const char *c asm("$17");  /* nudge: original keeps the text cursor in s1 */
    volatile SubtitleVertex *vtx;
    int y_base;
    volatile int shift;

    if (flag) {
        int x1 = x + box_width;
        int y1 = y + box_height;
        int sw = movie_subtitle_screen_width - 1;
        int sh = movie_subtitle_screen_height - 1;

        if (y1 > sh)
            y1 = sh;
        if (x1 > sw)
            x1 = sw;
        pk[0] = 0x1000000000000005UL;
        pk[1] = 14;
        pk[2] = (x > -1 ? x : 0) | ((long)x1 << 16) | ((long)(y > -1 ? y : 0) << 32) | ((long)y1 << 48);
        pk[3] = 64;
        pk[4] = 0x20000;
        pk[5] = 71;
        pk[6] = 68;
        pk[7] = 66;
        pk[8] = 352;
        pk[9] = 20;
        pk[10] = 342;
        pk[11] = 0;
        pk[12] = 0x1000000000000001UL;
        pk[13] = 14;
        pk[14] = ((long)movie_subtitle_fonts[font].tbp | (1UL << 61) | ((long)movie_subtitle_fonts[font].width_blocks << 14) | (1UL << 34) | ((long)movie_subtitle_fonts[font].log2_width << 26)
                  | 0x1400000 | ((long)movie_subtitle_fonts[font].log2_height << 30) | ((long)movie_subtitle_display_base << 37));
        pk[15] = 6;
        pk[16] = 0x1000000000000001UL;
        pk[17] = 14;
        pk[18] = colour;
        pk[19] = 1;
        y += 1936;
        x += 1728;
        y <<= 4;
        x <<= 4;
        first = 10;
    }
    quad = first + 1;
    vtx = (SubtitleVertex *)(quad * 16 + packet);
    y_base = y + line_height;
    c = text;
    for (i = 0; i < strlen(text); i++) {
        volatile int cur = (unsigned char)*c;   /* nudge: spilled and re-read in the original, see above */
        int prevc = prev;
        signed char ch = *c;

        prev = cur;
        if (prevc >= 33 && cur >= 33 && movie_subtitle_fonts[font].flat == 0)
            pen += (int)((float)movie_subtitle_fonts[font].glyphs->kerning[(prevc - 32) * 224 + (cur - 32)] * scale_x);
        if (cur >= 33) {
            if (flag) {
                quad += 2;
                count++;
                /* nudge: the original reloads the glyph block pointer before every glyph field, so these reads
                 * are volatile (they read the same value) */
                vtx->u = (*(SubtitleGlyphTable * volatile *)&movie_subtitle_fonts[font].glyphs)->glyph[ch].u0;
                vtx->v = (*(SubtitleGlyphTable * volatile *)&movie_subtitle_fonts[font].glyphs)->glyph[ch].v0;
                vtx->x = x + pen + (int)((float)(*(SubtitleGlyphTable * volatile *)&movie_subtitle_fonts[font].glyphs)->glyph[ch].x0 * scale_x);
                vtx->z = 1;
                vtx->y = y_base + ((int)((float)(*(SubtitleGlyphTable * volatile *)&movie_subtitle_fonts[font].glyphs)->glyph[ch].y0 * scale_y) >> movie_subtitle_vshift);
                vtx++;
                vtx->u = (*(SubtitleGlyphTable * volatile *)&movie_subtitle_fonts[font].glyphs)->glyph[ch].u1;
                vtx->v = (*(SubtitleGlyphTable * volatile *)&movie_subtitle_fonts[font].glyphs)->glyph[ch].v1;
                vtx->x = x + pen + (int)((float)(*(SubtitleGlyphTable * volatile *)&movie_subtitle_fonts[font].glyphs)->glyph[ch].x1 * scale_x);
                vtx->z = 1;
                vtx->y = y_base + ((int)((float)(*(SubtitleGlyphTable * volatile *)&movie_subtitle_fonts[font].glyphs)->glyph[ch].y1 * scale_y) >> movie_subtitle_vshift);
                vtx++;
            }
            pen += (int)((float)movie_subtitle_fonts[font].glyphs->glyph[ch].advance * scale_x);
        } else {
            pen += (int)((float)movie_subtitle_fonts[font].space_width * scale_x);
        }
        c++;
    }
    if (flag) {
        vtx = (SubtitleVertex *)((first + 1) * 16 + packet);
        if (align == 'L') {
        } else if (align == 'C' || align == 'R') {
            shift = box_width * 16 - pen;
            if (align == 'C')
                shift >>= 1;
            for (i = 0; i < count; i++) {
                vtx[0].x += shift;
                vtx[1].x += shift;
                vtx += 2;
            }
        } else if (align == 'J') {
            if (strlen(text) >= 2) {
                unsigned int gap = (unsigned int)(box_width * 16 - pen) / (strlen(text) - 1);
                int acc = 0;

                for (i = 0; i < strlen(text); i++) {
                    if (text[i] >= 33) {
                        vtx[0].x += acc;
                        vtx[1].x += acc;
                        vtx += 2;
                    }
                    acc += gap;
                }
            }
        }
    }
    if (flag) {
        pk = (unsigned long *)(first * 16 + packet);
        pk[0] = (unsigned long)(unsigned int)count | 0x8800UL << 47;
        pk[1] = 21331;
        pk = (unsigned long *)(quad * 16 + packet);
        pk[0] = 0x1000000000008001UL;
        pk[1] = 14;
        quad++;
        pk = (unsigned long *)(quad * 16 + packet);
        pk[0] = (((0xdf80UL << 32) | 0xff80) << 9);
        pk[1] = 64;
        quad++;
        return packet + quad * 16;
    }
    return 0;
}
