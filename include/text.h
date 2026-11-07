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

#endif
