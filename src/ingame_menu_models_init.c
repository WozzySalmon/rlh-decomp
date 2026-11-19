/* ingame_menu_models_init 0x16b4b0: UNCHECKED (match_check.py: NO MATCH, 110 words differ, ours 148 words,
 * original 148, ingame_menu_nothing included; the same 62 stores with the same final values, written in the original's order through pointers to
 * entries 0..9 of the table (e0..e9) with the page offset (20 entries, 4480 bytes) as the index, as the game keeps
 * one base register per entry; each copied model is read after the store it copies, as in the original; what is
 * left is which entry pointers live in registers and the order the bases are built).
 * Fills the in-game menu pages' model lists (menu_automap_models and the tab bar's menu_tab_models,
 * which follow it: 20 entries of 224 bytes a page, in the order automap, combine, items, weapons, goals, journal, tab bar) with the
 * models each page draws (indices into model_groups), each list ended by a 0 (the tab bar's by its fifth entry's 0) (verified from the words:
 * 62 word stores; the first entries of the combine and journal pages are copies of other pages' entries). The page and entry
 * numbers are verified; what each model is, is open. */
#include "ui_draw.h"
#include "ingame_menu.h"

void ingame_menu_models_init(MenuView *view)
{
    MenuPageModel *e0 = menu_automap_models;
    MenuPageModel *e1 = e0 + 1, *e2 = e0 + 2, *e3 = e0 + 3, *e4 = e0 + 4, *e5 = e0 + 5;
    MenuPageModel *e6 = e0 + 6, *e7 = e0 + 7, *e8 = e0 + 8, *e9 = e0 + 9;
    e2[0].model = 401;
    e3[0].model = 383;
    e1[60].model = 380;
    e8[40].model = 348;
    e5[20].model = 393;
    e0[80].model = 349;
    e4[80].model = 403;
    (e0 + 10)[20].model = 362;
    e2[20].model = 382;
    e2[60].model = 381;
    e7[60].model = 389;
    e8[20].model = 396;
    e6[40].model = 382;
    e3[20].model = 383;
    e6[20].model = 394;
    (e0 + 11)[20].model = 397;
    e4[40].model = 383;
    e5[40].model = e7[60].model;
    e4[20].model = 392;
    e1[40].model = 387;
    e2[80].model = 353;
    e1[80].model = 352;
    e5[60].model = 385;
    e7[20].model = 395;
    e0[0].model = 398;
    e1[0].model = 400;
    e5[80].model = 404;
    e7[40].model = e5[60].model;
    e0[20].model = e1[60].model;
    e9[40].model = 0;
    e1[20].model = e2[60].model;
    e2[40].model = 388;
    e8[60].model = 347;
    e3[100].model = 405;
    e6[80].model = 406;
    e9[60].model = 0;
    e3[80].model = 408;
    e6[60].model = 382;
    e9[20].model = 361;
    e7[100].model = 383;
    (e0 + 12)[20].model = 0;
    menu_tab_models[0].model = 344;
    e1[100].model = e2[80].model;
    menu_tab_models[1].model = 345;
    e4[60].model = 383;
    e3[60].model = 384;
    e8[80].model = 0;
    menu_tab_models[4].model = 379;
    e7[80].model = 383;
    e0[100].model = 350;
    menu_tab_models[3].model = 378;
    e3[40].model = 390;
    e0[60].model = 386;
    e0[40].model = 391;
    e8[100].model = 0;
    e4[100].model = e4[80].model;
    menu_tab_models[2].model = 346;
    menu_tab_models[5].model = 0;
    e4[0].model = 0;
    e6[100].model = e6[80].model;
    e5[100].model = e5[80].model;
    e2[100].model = e1[80].model;
}

/* ingame_menu_nothing 0x16b6f8 (no export entry: the export folds it into ingame_menu_models_init's range, so it is
 * written here, right after it). An empty routine that screen09_cb6 calls with the view (verified from the words:
 * jr ra; nop). Unchecked with its holder: match_check.py compares it only once ingame_menu_models_init matches. */
void ingame_menu_nothing(MenuView *view)
{
}
