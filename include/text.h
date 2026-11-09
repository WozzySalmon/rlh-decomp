/* text.h: the font records and the string measuring the text layout uses
 * (the port's findings.md: glyph records from the level file, fonts 0x191c
 * apart). Offsets from the disassembly (verified); roles inferred. */
#ifndef TEXT_H
#define TEXT_H
#include "rlh.h"

/* A glyph record, 0x20 bytes: the port reads u0, v0, u1, v1 as floats and
 * the four sizes as ints. The measuring code reads the width's low byte only
 * (lbu), which an int read masked with 0xff gives too. */
typedef struct Glyph {
    float u0, v0, u1, v1;        /* +0x00 texture rectangle (the port's notes) */
    int width;                   /* +0x10 advance width in pixels before the +1 (verified use) */
    int height;                  /* +0x14 (the port's notes; unused here) */
    int width2;                  /* +0x18 */
    int height2;                 /* +0x1c */
} Glyph;

/* A font, 0x191c bytes: a header, then 200 glyphs indexed by the signed
 * character (so a negative character reaches before the array: verified,
 * text_code_advance sign-extends it). */
typedef struct Font {
    char unknown_00[0x10];
    int line_height;             /* +0x10 pixels (its low byte is read; verified use) */
    char unknown_14[0x08];
    Glyph glyphs[200];           /* +0x1c */
} Font;

extern Font *font_table AT(0x410408);         /* the fonts, 0x191c apart (verified) */
extern unsigned char font_current AT(0x410410);   /* the font in use (verified) */

int text_code_advance(char c);                    /* 0x1b0ff0: the advance of one character, width + 1 (low byte) */
int text_line_height(void);                       /* 0x1b1028: the current font's line height + 1 */
char *text_measure_words(char *text, unsigned short *width, int measure_trailing_spaces, float scale);   /* 0x1b1ab0 */
char *text_layout_measure(char *text, unsigned short limit, unsigned short *width, float scale);        /* 0x1b1f30 */
int text_measure_height(char *text, unsigned short width);   /* 0x1b22b0 */

/* The language's text lines: a table of 0x3c-byte records, found by id
 * (inner_thought_find) and counted (language_get). Offsets verified from
 * inner_thought_find; roles inferred. */
typedef struct TextLine {
    char *text;                  /* +0x00 the line's text (verified: returned) */
    char unknown_04[0x04];
    int id;                      /* +0x08 the id the line is looked up by (verified) */
    char unknown_0c[0x30];
} TextLine;
extern TextLine *text_lines AT(0x4109ac);        /* text_line_count of them; 0 until loaded (verified) */
extern int text_line_count AT(0x4109dc);
int language_get(void);                          /* 0x1eb5e8: the export's name; it returns the number of text lines (text_line_count), not a language (verified: src/language_get.c) */
char *inner_thought_find(int id);                /* 0x1eb5a0: the export's name; it returns the text of the line with that id, 0 if none (verified: src/inner_thought_find.c) */

void text_set_clip(int x, int y, int height, int width);     /* 0x1b10f0 (argument order from matanim_text_draw: 0, 0, the raster's height, width; open) */
void text_from_fb_x(int x, int y);                          /* 0x1b10b0 (the export's name; takes the text's x and y; open) */
char *text_layout(char *text, int a1, int mode, int a3, void *raster, float scale);   /* 0x1b2078 (arguments from matanim_text_draw; open). The scale is last: EABI gives it f12 in any position, but the order of the argument moves before a call shows it (verified 2026-11-09: five screens matched only through a float-last cast) */

/* ---- the text drawing state and routines (batch 11 of the matching run) ---- */
extern short text_clip_left AT(0x4103fa);      /* the clip rectangle's left edge, set by text_set_clip (0.8 of its x argument, in pixels; verified from text_set_clip's stores) */
extern short text_clip_right AT(0x4103fe);     /* the clip rectangle's right edge (verified: text_set_clip) */
extern short text_pen_x AT(0x410438);          /* where the next glyph is drawn: x, set by text_from_fb_x (verified) */
extern short text_pen_y AT(0x41043a);          /* y (verified: text_from_fb_x) */
int text_font_texture(int glyph);                          /* 0x1b1050: which font texture holds the glyph; always 25 (verified: it is a constant) */
void text_draw_glyph(char c, void *raster);    /* 0x1b1178: draws one character into the raster and advances the pen; a space just advances by 8 (the arguments are inferred from text_draw_aligned's call) */
void text_layout_lines(char c, int a1, float scale);   /* 0x1b1668: called here with the character, 1 and scale 1.0 (its other arguments are open) */
void text_draw_aligned(char *text, void *raster, int mode);   /* 0x1b1d60: draws one line: mode 0 at the pen, 1 ending at it, 2 centred on it, 3 from the clip's left, 4 centred in the clip, 5 ending at the clip's right; with no raster it only advances the pen (inferred); then moves the pen down a line (verified) */
/* The default text colour, 4 bytes (r, g, b, a), that text_set_colour selects for a null colour (verified: the bytes
 * text_draw_menu_string and text_draw_hud_string copy to a local). */
typedef struct TextColour { unsigned char r, g, b, a; } TextColour;
extern TextColour text_default_colour AT_ABS(0x410420);
#endif
