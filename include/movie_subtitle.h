/* movie_subtitle.h: the movie player's subtitle text drawing (0x1618a0-0x162798): a table of fonts uploaded to the
 * GS and a routine that builds the GIF packet for a line of text. Labels: verified, inferred, open. */
#ifndef MOVIE_SUBTITLE_H
#define MOVIE_SUBTITLE_H
#include "rlh.h"

/* One slot of the subtitle font table (movie_subtitle_fonts, 63 slots of 36 bytes; verified: the stride and the
 * count of movie_subtitle_init's loop). */
/* One glyph of a font (32 bytes; verified: the stride and the fields movie_subtitle_draw_text_line reads). */
typedef struct SubtitleGlyph {
    unsigned short u0;       /* +0x00 texture coordinates of the glyph's corners (verified: copied to the UV registers) */
    unsigned short v0;       /* +0x02 */
    unsigned short u1;       /* +0x04 */
    unsigned short v1;       /* +0x06 */
    short x0;                /* +0x08 offset of the first corner, scaled by the text's x scale (verified) */
    short y0;                /* +0x0a offset of the first corner, scaled by the y scale (verified) */
    short x1;                /* +0x0c offset of the second corner (verified) */
    short y1;                /* +0x0e (verified) */
    char unknown_10[8];      /* +0x10 nothing reads it (verified: by name) */
    short advance;           /* +0x18 the pen's advance after the glyph, scaled by the x scale (verified) */
    char unknown_1a[6];      /* +0x1a nothing reads it (verified: by name) */
} SubtitleGlyph;

/* The block a font slot's glyph pointer points at: 256 glyphs (indexed by the character as a signed char), then a pointer
 * to the kerning table, 224 x 224 signed bytes indexed by (previous - 32) * 224 + (character - 32) (verified), which is
 * missing (NULL) when the slot's `flat` flag is set. */
typedef struct SubtitleGlyphTable {
    SubtitleGlyph glyph[256];   /* +0x0000 */
    signed char *kerning;       /* +0x2000 (verified) */
} SubtitleGlyphTable;

typedef struct SubtitleFont {
    SubtitleGlyphTable *glyphs;   /* +0x00 the glyph block, 64-aligned (mem_alloc_aligned_tracked 8208; verified); NULL when free */
    int closed;         /* +0x04 1 = not open (movie_subtitle_init sets all to 1), movie_subtitle_font_load sets 0 (verified) */
    int tbp;            /* +0x08 the font_load caller's fourth argument, the GS texture base block (inferred: it is printed as tbp0) */
    int width_blocks;   /* +0x0c the image width / 64 (verified) */
    int log2_width;     /* +0x10 ceil_log2(image width) (verified) */
    int log2_height;    /* +0x14 ceil_log2(image height) (verified) */
    int point_size;     /* +0x18 the header's third word, with its 0x40000000 bit removed (printed as pointsize; verified) */
    int space_width;    /* +0x1c font_load's third argument, 182; the draw routine advances the pen by it, scaled, for a space or control character (verified: the use; the value's meaning inferred) */
    int flat;           /* +0x20 1 when the header's 0x40000000 bit was set (verified); the draw routine then skips the advance table */
} SubtitleFont;
/* A subtitle font file (consfont.fnt, test.fnt): a 16-byte header, `data_size` bytes of image data for the GS (uploaded
 * as a PSMT4 image, 4 bits per pixel), then the 8192-byte glyph table and, unless the header's 0x40000000 bit is set,
 * a 0xc400-byte second table (verified: font_load's copies). */
typedef struct SubtitleFontFile {
    int width;          /* +0x00 the image width in pixels (verified) */
    int height;         /* +0x04 the image height (verified) */
    int point_size;     /* +0x08 the point size; bit 0x40000000 set = no second table (verified) */
    int data_size;      /* +0x0c the image data's size in bytes (verified) */
    char data[1];       /* +0x10 the image data (verified: it is the DMA source); the tables follow it */
} SubtitleFontFile;

extern SubtitleFont movie_subtitle_fonts[63] AT_ABS(0x41d5f0);   /* verified: addresses of the loads and stores */

extern int movie_subtitle_display_base AT(0x411238);   /* movie_subtitle_init's first argument, kept (inferred) */
extern int movie_subtitle_screen_width AT(0x41123c);   /* movie_subtitle_init's second argument (inferred) */
extern int movie_subtitle_screen_height AT(0x411240);  /* movie_subtitle_init's third argument (inferred) */
extern int movie_subtitle_font AT(0x411244);           /* the font the next text uses (verified: set_font) */
extern unsigned long movie_subtitle_colour AT(0x411248);   /* the colour of the next text (verified: set_colour) */
extern float movie_subtitle_scale_x AT(0x40fb54);      /* verified: set_scale */
extern float movie_subtitle_scale_y AT(0x40fb58);      /* verified: set_scale */
extern int movie_subtitle_vshift AT(0x40fb5c);         /* movie_subtitle_init's fourth argument; the draw routine shifts the scaled y by it (inferred) */

int sceGsSetDefLoadImage(void *lp, short tbp, short tbw, short psm, short x, short y, short w, short h);   /* 0x276ad8: Sony's; named in the export */
int sceGsExecLoadImage(void *lp, void *srcaddr);   /* 0x276e00: Sony's; named in the export */
/* One vertex of a glyph's sprite in the packet (16 bytes: a UV register and an XYZ2 register; verified). */
typedef struct SubtitleVertex {
    unsigned short u;        /* +0x00 */
    unsigned short v;        /* +0x02 */
    int pad_04;              /* +0x04 the upper half of the GS UV register's 64 bits, unused (inferred) */
    short x;                 /* +0x08 (12.4 fixed point: the draw routine's units are sixteenths of a pixel) */
    short y;                 /* +0x0a */
    int z;                   /* +0x0c always 1 here (verified) */
} SubtitleVertex;

/* Builds the GS packet that draws one line of text at (x, y) from `packet` (an address) and returns the address after it
 * (verified: the stores; movie_subtitle_printf passes the result of the first line as the packet of the second). With
 * `flag` 0 it only measures and returns 0. The packet is a header of ten quadwords (the scissor clipped to the box
 * x .. x + box_width, y .. y + box_height and the screen, test, alpha, tex1 and prim registers, TEX0 of the font and
 * the colour), a REGLIST giftag, two vertices per glyph, and a trailer that restores the scissor. `align` is 'L', 'C',
 * 'R' (shift the line by the box's remaining width, or half of it) or 'J' (spread the gaps), anything else leaves it
 * as drawn (verified). out_a and out_b are not used (verified). */
unsigned int movie_subtitle_draw_text_line(unsigned int packet, int x, int y, int box_width, int box_height,
                                           int colour, signed char align, int font, float scale_x, float scale_y,
                                           const char *text, int *out_a, int *out_b, int flag);   /* 0x161dd0 */
#endif
