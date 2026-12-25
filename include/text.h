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
    char unknown_00[0x10];       /* +0x00 nothing in the game's code reads it (inferred: the text_* files read
                                  * line_height and glyphs) */
    int line_height;             /* +0x10 pixels (its low byte is read; verified use) */
    char unknown_14[0x08];       /* +0x14 nothing in the game's code reads it (inferred, as +0x00) */
    Glyph glyphs[200];           /* +0x1c */
} Font;

extern Font *font_table AT(0x410408);         /* the fonts, 0x191c apart (verified) */
extern unsigned char font_current AT(0x410410);   /* the font in use (verified) */

int text_code_advance(char c);                    /* 0x1b0ff0: the advance of one character, width + 1 (low byte) */
int text_line_height(void);                       /* 0x1b1028: the current font's line height + 1 */
char *text_measure_words(char *text, unsigned short *width, int measure_trailing_spaces, float scale);   /* 0x1b1ab0 */
char *text_layout_measure(char *text, unsigned short limit, unsigned short *width, float scale);        /* 0x1b1f30 */
int text_measure_height(char *text, int width);   /* 0x1b22b0 */
/* A 2-short screen position: the text pen's x (in text units) and y (in framebuffer units), the 4 bytes at
 * text_pen (verified: text_layout copies the pair as one 4-byte object and text_align_width is handed it by
 * value, spilling it at entry, so the first parameter is this record, not a short). */
typedef struct { short x, y; } TextPos;
int text_align_width(TextPos pos, int mode);   /* 0x1b1fd8: the width a line starting at pos.x has under the
                                                 * alignment mode: 0 to the clip's right edge, 1 back to its left
                                                 * edge, 2 twice the nearer side, any other the clip's whole width (verified) */

/* The language's text lines: a table of 0x3c-byte records, found by id
 * (inner_thought_find) and counted (language_get). Offsets verified from
 * inner_thought_find; roles inferred. */
typedef struct TextLine {
    char *text;                  /* +0x00 the line's text (verified: returned) */
    char unknown_04[0x04];       /* +0x04 nothing in the game's code reads it (verified: inner_thought_find,
                                  * level_data_load) */
    int id;                      /* +0x08 the id the line is looked up by (verified) */
    char unknown_0c[0x30];       /* +0x0c nothing in the game's code reads it (verified, as +0x04) */
} TextLine;
extern TextLine *text_lines AT(0x4109ac);        /* text_line_count of them; 0 until loaded (verified) */
extern int text_line_count AT(0x4109dc);
int language_get(void);                          /* 0x1eb5e8: the export's name; it returns the number of text lines (text_line_count), not a language (verified: src/language_get.c) */
char *inner_thought_find(int id);                /* 0x1eb5a0: the export's name; it returns the text of the line with that id, 0 if none (verified: src/inner_thought_find.c) */

void text_set_clip(int x, int y, int height, int width);     /* 0x1b10f0 (argument order from matanim_text_draw: 0, 0, the raster's height, width; open) */
void text_from_fb_x(short x, short y);                        /* 0x1b10b0 (the export's name; takes the text's x and y; open) */
char *text_layout(char *text, int a1, int mode, int a3, void *raster, float scale);   /* 0x1b2078 (arguments from matanim_text_draw; open). The scale is last: EABI gives it f12 in any position, but the order of the argument moves before a call shows it (verified 2026-11-09: five screens matched only through a float-last cast) */

/* ---- the text drawing state and routines (batch 11 of the matching run) ---- */
extern short text_clip_left AT(0x4103fa);      /* the clip rectangle's left edge, set by text_set_clip (0.8 of its x argument, in pixels; verified from text_set_clip's stores) */
extern short text_clip_right AT(0x4103fe);     /* the clip rectangle's right edge (verified: text_set_clip) */
/* The rest of the clip's two 8-byte records, each {top, left, bottom, right} shorts. The original reaches a
 * record's first short gp-relative (its own) and its other words from built addresses (verified: the access
 * forms in text_set_clip 0x1b10f0 and text_layout_lines 0x1b1668), so each word is declared on its own. */
extern short text_clip_top AT(0x4103f8);           /* the record's top edge, a framebuffer y: text_set_clip's first argument, stored raw; text_layout sets the pen's y to it (verified) */
extern short text_clip_bottom AT(0x4103fc);        /* the record's bottom edge: the y past which text_layout stops drawing, text_set_clip's third argument (verified) */
extern short text_clip_saved_top AT(0x410400);     /* the copy text_set_clip keeps: its top edge (verified) */
extern short text_clip_saved_left AT(0x410402);    /* the copy's left edge (verified) */
extern short text_clip_saved_bottom AT(0x410404);  /* the copy's bottom edge (verified) */
extern short text_clip_saved_right AT(0x410406);   /* the copy's right edge (verified) */
typedef struct TextClipState { short top, left, bottom, right; } TextClipState;  /* one 8-byte clip record (inferred from the 8-byte copy) */
extern TextClipState text_clip_saved AT(0x410400);  /* the four text_clip_saved_ edges above as one record (a second name for the same
 * 8 bytes, as automap_floor_table over automap_floors): text_layout_lines reads top as its own gp data and the other
 * three through the record (verified: its MATCH, r1644) */
extern TextClipState text_clip AT(0x4103f8);  /* the live clip rectangle's four edges above as one record (a second name, as
 * text_clip_saved): text_draw_run and text_align_width read left and right through it (verified: their MATCH) */
extern TextPos text_pen AT(0x410438);         /* where the next glyph is drawn, set by text_from_fb_x (verified). One record, not two
                                               * shorts (inferred: its y, a small record's second field, is never moved into a
                                               * branch's delay slot, which the compiler does with a small variable of its own) */
extern int text_held_pending AT(0x410424);     /* 1 between a '\\' and the character after it: the next character is a pad code (verified: text_layout_lines' state machine) */
extern int text_held_scheme AT(0x410428);      /* 1 after "\\_": the next character is a digit whose pad code comes from the control scheme's table (verified: text_layout_lines) */
extern int text_held_active AT(0x41042c);      /* 1 while a glyph drawn next gets the held colour, cleared by that draw (verified: text_layout_lines) */
/* The character-to-glyph table, 256 bytes: glyph_codes[c] is the glyph index the font draws the character c
 * with (the icon pad codes 1 to 7 and 10 map to glyphs 136 to 143; verified from text_layout_lines' use). */
extern unsigned char glyph_codes[] AT_ABS(0x350798);
/* One pad-button row of a control scheme's text table: the character a `\_N` sequence maps its digit to.
 * The three tables at 0x350898, 0x3508b8 and 0x3508d8 hold 8 four-byte rows each (the codes 10 and 1 to 7; the
 * second scheme swaps rows 2 and 3, the Square/Circle swap; verified data and use in text_layout_lines). */
typedef struct PadGlyphRow { signed char glyph; char unknown_01[3]; } PadGlyphRow;
extern PadGlyphRow *pad_glyph_rows[] AT_ABS(0x3508f8);   /* one table per control_scheme value 0 to 2 (verified) */
int text_font_texture(int glyph);                          /* 0x1b1050: which font texture holds the glyph; always 25 (verified: it is a constant) */
void text_draw_glyph(char c, void *raster);    /* 0x1b1178: draws one character into the raster and advances the pen; a space just advances by 8 (the arguments are inferred from text_draw_aligned's call) */
void text_layout_lines(char c, int a1, float scale);   /* 0x1b1668: called here with the character, 1 and scale 1.0 (its other arguments are open) */
void text_draw_aligned(char *text, void *raster, int mode);   /* 0x1b1d60: draws one line: mode 0 at the pen, 1 ending at it, 2 centred on it, 3 from the clip's left, 4 centred in the clip, 5 ending at the clip's right; with no raster it only advances the pen (inferred); then moves the pen down a line (verified) */
/* The default text colour, 4 bytes (r, g, b, a), that text_set_colour selects for a null colour (verified: the bytes
 * text_draw_menu_string and text_draw_hud_string copy to a local). */
typedef struct TextColour { unsigned char r, g, b, a; } TextColour;
extern TextColour text_default_colour AT_ABS(0x410420);
/* The colours a laid-out glyph's quad is drawn with (4 bytes, r, g, b, a): the plain one is white, the held
 * one grey (0xc8 in every byte); verified data, and text_layout_lines takes their addresses as the colour. */
extern TextColour text_current_colour AT(0x410418);      /* the colour text_set_colour sets and text_layout_lines draws a plain glyph quad with (gp-relative in both: each file OWNs it) */
extern TextColour text_layout_held_colour AT_ABS(0x410430);  /* the colour of the glyph after a `\_N` pad code (copied to a local; verified use) */

/* The pen position as text_draw_run takes it, by value in one register: the pen's two words, x then y
 * (verified: text_layout passes the 4 bytes of text_pen, text_draw_run reads +0). */
typedef struct TextPen { unsigned short x, y; } TextPen;
void text_draw_run(char *text, char *end, void *raster, int width, int mode, TextPen pen, float scale);   /* 0x1b1c28 (text_layout passes its TextPos pen as this record: the same 4 bytes) */
#endif
