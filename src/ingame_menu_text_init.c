/* ingame_menu_text_init 0x16b700: UNCHECKED (match_check.py: NO MATCH, 270 words differ, ours 271 words, original 264; the same stores in the same tables, but GCC schedules the 146 stores and the string-offset constants in an order the source cannot be recovered from). Fills the in-game menu pages' label lists (12-byte records: a string, then the pen's x and y as words)
 * for the quick slots (0x2ef040), the tab bar and the six pages (automap, combine, items, weapons, goals, journal), 18 records a page
 * from menu_quick_slot_texts on, each list ended by a record with no text. The strings are offsets into the string table
 * (strings_res); some positions are read back from other records (shared rows). Verified from the words (146 word stores); which
 * label is which is open. */
#include "ui_draw.h"
#include "ingame_menu.h"

typedef struct TextInit { int text; int x; int y; } TextInit;   /* the records as this routine writes them (words) */
/* The tables are reached through inline helpers, so GCC keeps each table's address in a register with the record offsets as displacements, as the game does. */
static __inline__ TextInit *quick_texts(void) { return (TextInit *)menu_quick_slot_texts; }
static __inline__ TextInit *tab_texts(void) { return (TextInit *)menu_tab_texts; }
static __inline__ TextInit *automap_texts(void) { return (TextInit *)menu_automap_texts; }
#define Q(index) (quick_texts()[index])    /* the quick slots' labels */
#define B(index) (tab_texts()[index])            /* the tab bar's */
#define A(index) (automap_texts()[index])        /* the automap page's, then the next pages' 18 each */

void ingame_menu_text_init(MenuView *view)
{
    /* quick slots page (entries 0 to 17) */
    Q(0).text = A(37).text;
    Q(0).x = 520;
    Q(0).y = 123;
    Q(1).text = (int)strings_res + 27740;
    Q(1).x = 181;
    Q(1).y = A(74).y;
    Q(2).text = (int)strings_res + 27761;
    Q(2).x = 181;
    Q(2).y = A(75).y;
    Q(3).text = (int)strings_res + 27782;
    Q(3).x = 181;
    Q(3).y = 401;
    Q(4).text = (int)strings_res + 27718;
    Q(4).x = 315;
    Q(4).y = 123;
    Q(5).text = 0;
    /* tab bar page (entries 18 to 35) */
    B(0).text = (int)strings_res + 27985;
    B(0).x = 108;
    B(0).y = 16;
    B(1).text = (int)strings_res + 27993;
    B(1).x = 267;
    B(1).y = 16;
    B(2).text = (int)strings_res + 28003;
    B(2).x = 430;
    B(2).y = 16;
    B(3).text = (int)strings_res + 27982;
    B(3).x = 40;
    B(3).y = 16;
    B(4).text = (int)strings_res + 28011;
    B(4).x = 574;
    B(4).y = 16;
    B(5).text = 0;
    /* automap page (entries 36 to 53) */
    A(0).text = (int)strings_res + 28322;
    A(0).x = A(76).x;
    A(0).y = 401;
    A(1).text = (int)strings_res + 27732;
    A(1).x = 470;
    A(1).y = 56;
    A(2).text = (int)strings_res + 28304;
    A(2).x = 181;
    A(2).y = 401;
    A(3).text = 0;
    /* combine page (entries 54 to 71) */
    A(18).text = (int)strings_res + 28115;
    A(18).x = 476;
    A(18).y = 301;
    A(19).text = (int)strings_res + 28111;
    A(19).x = 555;
    A(19).y = 301;
    A(20).text = (int)strings_res + 28104;
    A(20).x = 329;
    A(20).y = 301;
    A(21).text = (int)strings_res + 28030;
    A(21).x = 397;
    A(21).y = 120;
    A(22).text = (int)strings_res + 27930;
    A(22).x = 166;
    A(22).y = 312;
    A(23).text = (int)strings_res + 28043;
    A(23).x = 181;
    A(23).y = A(75).y;
    A(24).text = (int)strings_res + 28084;
    A(24).x = 181;
    A(24).y = 401;
    A(25).text = (int)strings_res + 28014;
    A(25).x = A(76).x;
    A(25).y = 401;
    A(26).text = 0;
    /* items page (entries 72 to 89) */
    A(36).text = (int)strings_res + 27718;
    A(36).x = 315;
    A(36).y = 123;
    A(37).text = (int)strings_res + 27726;
    A(37).x = 520;
    A(37).y = 123;
    A(38).text = (int)strings_res + 27930;
    A(38).x = A(22).x;
    A(38).y = A(22).y;
    A(39).text = (int)strings_res + 27902;
    A(39).x = 181;
    A(39).y = A(75).y;
    A(40).text = (int)strings_res + 27918;
    A(40).x = 181;
    A(40).y = 401;
    A(41).text = (int)strings_res + 27834;
    A(41).x = A(76).x;
    A(41).y = 401;
    A(42).text = 0;
    /* weapons page (entries 90 to 107) */
    A(54).text = A(37).text;
    A(54).x = 520;
    A(54).y = 123;
    A(55).text = (int)strings_res + 27718;
    A(55).x = 315;
    A(55).y = 123;
    A(56).text = (int)strings_res + 27852;
    A(56).x = 181;
    A(56).y = A(74).y;
    A(57).text = (int)strings_res + 27869;
    A(57).x = 181;
    A(57).y = A(75).y;
    A(58).text = (int)strings_res + 27886;
    A(58).x = 181;
    A(58).y = 401;
    A(59).text = (int)strings_res + 27803;
    A(59).x = A(76).x;
    A(59).y = A(74).y;
    A(60).text = (int)strings_res + 27817;
    A(60).x = A(76).x;
    A(60).y = A(75).y;
    A(61).text = (int)strings_res + 27834;
    A(61).x = A(76).x;
    A(61).y = 401;
    A(62).text = 0;
    /* goals page (entries 108 to 125) */
    A(72).text = (int)strings_res + 28003;
    A(72).x = A(90).x;
    A(72).y = A(91).y;
    A(73).text = (int)strings_res + 28243;
    A(73).x = A(90).x;
    A(73).y = A(90).y;
    A(74).text = (int)strings_res + 28128;
    A(74).x = A(92).x;
    A(74).y = 355;
    A(75).text = (int)strings_res + 28191;
    A(75).x = 205;
    A(75).y = 378;
    A(76).text = (int)strings_res + 28227;
    A(76).x = 418;
    A(76).y = 401;
    A(77).text = 0;
    /* journal page (entries 126 to 143) */
    A(90).text = (int)strings_res + 28243;
    A(90).x = 59;
    A(90).y = 171;
    A(91).text = (int)strings_res + 28003;
    A(91).x = A(90).x;
    A(91).y = 98;
    A(92).text = (int)strings_res + 28128;
    A(92).x = 85;
    A(92).y = A(74).y;
    A(93).text = (int)strings_res + 28171;
    A(93).x = A(92).x;
    A(93).y = 401;
    A(94).text = (int)strings_res + 28191;
    A(94).x = A(75).x;
    A(94).y = A(75).y;
    A(95).text = (int)strings_res + 28227;
    A(95).x = A(76).x;
    A(95).y = 401;
    A(96).text = 0;
}
