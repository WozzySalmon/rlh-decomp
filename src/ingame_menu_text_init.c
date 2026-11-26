/* ingame_menu_text_init 0x16b700: byte for byte the original's (match_check.py: MATCH).
 * Fills the in-game menu pages' label lists (12-byte records: a string pointer, then the pen's x and y as words)
 * for the automap, weapons, quick slots, items, combine, goals, journal and tab bar, each list ended by a record
 * with no text (verified: the stores and their values decoded from the words; which label is which is open). */
#include "ui_draw.h"
#include "ingame_menu.h"

typedef struct TextInit { char *text; int x; int y; } TextInit;   /* the records as this routine writes them */

void ingame_menu_text_init(MenuView *view)
{
    TextInit *am = (TextInit *)menu_automap_texts;
    TextInit *qs = (TextInit *)menu_quick_slot_texts;
    TextInit *tb = (TextInit *)menu_tab_texts;

    /* automap (page 0) */
    am[0].x = 418; am[0].y = 401; am[0].text = strings_res + 28322;
    am[1].x = 470; am[1].y = 56; am[1].text = strings_res + 27732;
    am[2].x = 181; am[2].y = 401; am[2].text = strings_res + 28304;
    am[3].text = 0;

    /* weapons (page 3) */
    am[54].x = 520; am[54].y = 123; am[54].text = strings_res + 27726;
    am[55].x = 315; am[55].y = 123; am[55].text = strings_res + 27718;
    am[56].x = 181; am[56].y = 355; am[56].text = strings_res + 27852;
    am[57].x = 181; am[57].y = 378; am[57].text = strings_res + 27869;
    am[58].x = 181; am[58].y = 401; am[58].text = strings_res + 27886;
    am[59].x = 418; am[59].y = 355; am[59].text = strings_res + 27803;
    am[60].x = 418; am[60].y = 378; am[60].text = strings_res + 27817;
    am[61].x = 418; am[61].y = 401; am[61].text = strings_res + 27834;
    am[62].text = 0;

    /* quick slots */
    qs[0].x = 520; qs[0].y = 123; qs[0].text = strings_res + 27726;
    qs[1].x = 181; qs[1].y = 355; qs[1].text = strings_res + 27740;
    qs[2].x = 181; qs[2].y = 378; qs[2].text = strings_res + 27761;
    qs[3].x = 181; qs[3].y = 401; qs[3].text = strings_res + 27782;
    qs[4].x = 315; qs[4].y = 123; qs[4].text = strings_res + 27718;
    qs[5].text = 0;

    /* items (page 2) */
    am[36].x = 315; am[36].y = 123; am[36].text = strings_res + 27718;
    am[37].x = 520; am[37].y = 123; am[37].text = strings_res + 27726;
    am[38].x = 166; am[38].y = 312; am[38].text = strings_res + 27930;
    am[39].x = 181; am[39].y = 378; am[39].text = strings_res + 27902;
    am[40].x = 181; am[40].y = 401; am[40].text = strings_res + 27918;
    am[41].x = 418; am[41].y = 401; am[41].text = strings_res + 27834;
    am[42].text = 0;

    /* combine (page 1) */
    am[18].x = 476; am[18].y = 301; am[18].text = strings_res + 28115;
    am[19].x = 555; am[19].y = 301; am[19].text = strings_res + 28111;
    am[20].x = 329; am[20].y = 301; am[20].text = strings_res + 28104;
    am[21].x = 397; am[21].y = 120; am[21].text = strings_res + 28030;
    am[22].x = 166; am[22].y = 312; am[22].text = strings_res + 27930;
    am[23].x = 181; am[23].y = 378; am[23].text = strings_res + 28043;
    am[24].x = 181; am[24].y = 401; am[24].text = strings_res + 28084;
    am[25].x = 418; am[25].y = 401; am[25].text = strings_res + 28014;
    am[26].text = 0;

    /* goals (page 4) */
    am[72].x = 59; am[72].y = 98; am[72].text = strings_res + 28003;
    am[73].x = 59; am[73].y = 171; am[73].text = strings_res + 28243;
    am[74].x = 85; am[74].y = 355; am[74].text = strings_res + 28128;
    am[75].x = 205; am[75].y = 378; am[75].text = strings_res + 28191;
    am[76].x = 418; am[76].y = 401; am[76].text = strings_res + 28227;
    am[77].text = 0;

    /* journal (page 5) */
    am[90].x = 59; am[90].y = 171; am[90].text = strings_res + 28243;
    am[91].x = 59; am[91].y = 98; am[91].text = strings_res + 28003;
    am[92].x = 85; am[92].y = 355; am[92].text = strings_res + 28128;
    am[93].x = 85; am[93].y = 401; am[93].text = strings_res + 28171;
    am[94].x = 205; am[94].y = 378; am[94].text = strings_res + 28191;
    am[95].x = 418; am[95].y = 401; am[95].text = strings_res + 28227;
    am[96].text = 0;

    /* tab bar */
    tb[0].x = 108; tb[0].y = 16; tb[0].text = strings_res + 27985;
    tb[1].x = 267; tb[1].y = 16; tb[1].text = strings_res + 27993;
    tb[2].x = 430; tb[2].y = 16; tb[2].text = strings_res + 28003;
    tb[3].x = 40; tb[3].y = 16; tb[3].text = strings_res + 27982;
    tb[4].x = 574; tb[4].y = 16; tb[4].text = strings_res + 28011;
    tb[5].text = 0;
}
