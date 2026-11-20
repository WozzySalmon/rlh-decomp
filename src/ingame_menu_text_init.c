/* ingame_menu_text_init 0x16b700: UNCHECKED (match_check.py: NO MATCH, 239 words differ, ours 264 words, original
 * 264; store order of the 146-store block and the registers building the table bases still differ; 2026-11-20: its
 * register pin dropped by the owner's rule of 2026-11-19 (239 words off with them)).
 * Fills the in-game menu pages' label lists (12-byte records: a string, then the pen's x and y as words) for the
 * quick slots (0x2ef040), the tab bar (0x2ef118) and the pages from the automap's (0x2ef1f0) on: automap, combine,
 * items, weapons, goals, journal, 18 records each, every list ended by a record with no text (verified: the stores
 * and their values decoded from the words; which label is which is open). The string table's offsets (strings_res)
 * are written as constants, as the original's registers hold them. The statement order comes from a hill climb
 * over swaps, moves and segment reversals. The original's emission is a scheduler product: cc1 issues the constant
 * loads before the table bases and the stores, and breaks equal-priority store ties by dependent count and source
 * LUID, so the decoded emission order is not a usable source order. The 146 stores and their values are unchanged,
 * as are the frame and saved registers. The string base is pinned to $3, as the original loads it into v1. */
#include "ui_draw.h"
#include "ingame_menu.h"

typedef struct TextInit { int text; int x; int y; } TextInit;   /* the records as this routine writes them (words) */
/* The tables are reached through inline helpers, so GCC keeps each table's address in a register with the record offsets as displacements, as the game does. */
static __inline__ TextInit *quick_texts(void) { register TextInit *p = (TextInit *)menu_quick_slot_texts; return p; }
static __inline__ TextInit *tab_texts(void) { register TextInit *p = (TextInit *)menu_tab_texts; return p; }
static __inline__ TextInit *automap_texts(void) { register TextInit *p = (TextInit *)menu_automap_texts; return p; }
#define Q(index) (quick_texts()[index])    /* the quick slots' labels */
#define B(index) (tab_texts()[index])            /* the tab bar's */
#define A(index) (automap_texts()[index])        /* the automap page's, then the next pages' 18 each */

void ingame_menu_text_init(MenuView *view)
{
    int sr = (int)strings_res;
    B(3).x = 40;
    A(60).text = sr + 27817;
    A(92).x = 85;
    Q(1).y = 355;
    A(23).x = 181;
    A(18).y = 301;
    A(25).text = sr + 28014;
    A(19).text = sr + 28111;
    A(37).y = 123;
    A(61).y = 401;
    B(0).x = 108;
    A(19).y = 301;
    B(0).text = sr + 27985;
    A(23).text = sr + 28043;
    A(24).x = 181;
    A(58).text = sr + 27886;
    A(39).text = sr + 27902;
    A(37).x = 520;
    Q(1).x = 181;
    Q(4).text = sr + 27718;
    A(75).x = 205;
    A(36).text = sr + 27718;
    A(38).text = sr + 27930;
    A(21).text = sr + 28030;
    Q(0).x = 520;
    A(96).text = 0;
    A(42).text = 0;
    A(20).text = sr + 28104;
    B(2).x = 430;
    A(25).y = 401;
    Q(2).y = 378;
    B(2).text = sr + 28003;
    A(61).text = sr + 27834;
    A(38).x = 166;
    A(36).x = 315;
    A(40).x = 181;
    A(59).y = 355;
    A(41).x = 418;
    A(95).y = 401;
    Q(3).y = 401;
    A(37).text = sr + 27726;
    Q(4).y = 123;
    A(74).y = 355;
    A(38).y = 312;
    B(3).y = 16;
    A(41).text = sr + 27834;
    B(1).x = 267;
    A(73).text = sr + 28243;
    A(23).y = 378;
    A(41).y = 401;
    A(21).y = 120;
    A(22).text = sr + 27930;
    A(75).y = 378;
    B(4).y = 16;
    A(72).x = 59;
    A(20).y = 301;
    Q(0).text = sr + 27726;
    A(94).y = 378;
    A(25).x = 418;
    Q(2).text = sr + 27761;
    B(4).x = 574;
    A(93).y = 401;
    A(26).text = 0;
    Q(2).x = 181;
    Q(1).text = sr + 27740;
    B(2).y = 16;
    Q(4).x = 315;
    A(74).x = 85;
    A(91).text = sr + 28003;
    A(57).text = sr + 27869;
    A(90).text = sr + 28243;
    A(94).text = sr + 28191;
    A(54).text = sr + 27726;
    A(74).text = sr + 28128;
    A(20).x = 329;
    A(1).x = 470;
    B(3).text = sr + 27982;
    A(56).text = sr + 27852;
    A(22).x = 166;
    A(76).text = sr + 28227;
    A(73).y = 171;
    A(56).y = 355;
    A(90).x = 59;
    A(95).x = 418;
    A(24).text = sr + 28084;
    A(75).text = sr + 28191;
    A(54).x = 520;
    A(62).text = 0;
    A(94).x = 205;
    A(22).y = 312;
    A(92).text = sr + 28128;
    B(4).text = sr + 28011;
    A(1).text = sr + 27732;
    A(0).text = sr + 28322;
    Q(5).text = 0;
    A(19).x = 555;
    A(18).x = 476;
    A(73).x = 59;
    A(2).text = sr + 28304;
    A(58).y = 401;
    A(95).text = sr + 28227;
    A(92).y = 355;
    Q(0).y = 123;
    A(2).y = 401;
    A(40).y = 401;
    A(93).text = sr + 28171;
    B(1).text = sr + 27993;
    A(55).x = 315;
    A(93).x = 85;
    A(57).x = 181;
    A(72).y = 98;
    A(55).text = sr + 27718;
    A(76).y = 401;
    A(59).text = sr + 27803;
    A(76).x = 418;
    A(36).y = 123;
    A(2).x = 181;
    A(91).y = 98;
    A(59).x = 418;
    A(91).x = 59;
    A(0).y = 401;
    Q(3).text = sr + 27782;
    A(40).text = sr + 27918;
    B(1).y = 16;
    A(18).text = sr + 28115;
    Q(3).x = 181;
    A(3).text = 0;
    A(39).y = 378;
    A(0).x = 418;
    B(5).text = 0;
    A(60).x = 418;
    A(39).x = 181;
    A(72).text = sr + 28003;
    B(0).y = 16;
    A(58).x = 181;
    A(1).y = 56;
    A(54).y = 123;
    A(55).y = 123;
    A(77).text = 0;
    A(60).y = 378;
    A(57).y = 378;
    A(24).y = 401;
    A(90).y = 171;
    A(56).x = 181;
    A(61).x = 418;
    A(21).x = 397;
}
