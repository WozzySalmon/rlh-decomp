/* ingame_menu_models_init 0x16b4b0: UNCHECKED (match_check.py: NO MATCH, 142 words differ, ours 131 words,
 * original 148; same stores, but the game keeps one base register per entry (symbol + 224 i) with the page offset
 * (4480 p) as the displacement and interleaves the pages in an order the source cannot be recovered from).
 * Fills the in-game menu pages' model lists (menu_automap_models and the tab bar's menu_tab_models,
 * which follow it: 20 entries of 224 bytes a page, in the order automap, combine, items, weapons, goals, journal, tab bar) with the
 * models each page draws (indices into model_groups), each list ended by a 0 (the tab bar's by its fifth entry's 0) (verified from the words:
 * 62 word stores; the first entries of the combine and journal pages are copies of other pages' entries). The page and entry
 * numbers are verified; what each model is, is open. */
#include "ui_draw.h"
#include "ingame_menu.h"

/* The table is reached through an inline helper, so GCC keeps its address in a register with the entry offsets as displacements, as the game does. */
static __inline__ MenuPageModel *models_base(void) { return menu_automap_models; }
#define MODEL(page, index) (models_base()[(page) * 20 + (index)].model)

void ingame_menu_models_init(MenuView *view)
{
    /* automap page */
    MODEL(0, 0) = 398;
    MODEL(0, 1) = 400;
    MODEL(0, 2) = 401;
    MODEL(0, 3) = 383;
    MODEL(0, 4) = 0;
    /* weapons page: stored before the combine and items pages, which copy four of its models (the game reads
     * them after these stores, verified from its lw after the sw; the C read them first until 2026-11-14) */
    MODEL(3, 0) = 386;
    MODEL(3, 1) = 380;
    MODEL(3, 2) = 381;
    MODEL(3, 3) = 384;
    MODEL(3, 4) = 383;
    MODEL(3, 5) = 385;
    MODEL(3, 6) = 382;
    MODEL(3, 7) = 389;
    MODEL(3, 8) = 347;
    MODEL(3, 9) = 0;
    /* combine page */
    MODEL(1, 0) = MODEL(3, 1);
    MODEL(1, 1) = MODEL(3, 2);
    MODEL(1, 2) = 382;
    MODEL(1, 3) = 383;
    MODEL(1, 4) = 392;
    MODEL(1, 5) = 393;
    MODEL(1, 6) = 394;
    MODEL(1, 7) = 395;
    MODEL(1, 8) = 396;
    MODEL(1, 9) = 361;
    MODEL(1, 10) = 362;
    MODEL(1, 11) = 397;
    MODEL(1, 12) = 0;
    /* items page */
    MODEL(2, 0) = 391;
    MODEL(2, 1) = 387;
    MODEL(2, 2) = 388;
    MODEL(2, 3) = 390;
    MODEL(2, 4) = 383;
    MODEL(2, 5) = MODEL(3, 7);
    MODEL(2, 6) = 382;
    MODEL(2, 7) = MODEL(3, 5);
    MODEL(2, 8) = 348;
    MODEL(2, 9) = 0;
    /* goals page */
    MODEL(4, 0) = 349;
    MODEL(4, 1) = 352;
    MODEL(4, 2) = 353;
    MODEL(4, 3) = 408;
    MODEL(4, 4) = 403;
    MODEL(4, 5) = 404;
    MODEL(4, 6) = 406;
    MODEL(4, 7) = 383;
    MODEL(4, 8) = 0;
    /* journal page */
    MODEL(5, 0) = 350;
    MODEL(5, 1) = MODEL(4, 2);
    MODEL(5, 2) = MODEL(4, 1);
    MODEL(5, 3) = 405;
    MODEL(5, 4) = MODEL(4, 4);
    MODEL(5, 5) = MODEL(4, 5);
    MODEL(5, 6) = MODEL(4, 6);
    MODEL(5, 7) = 383;
    MODEL(5, 8) = 0;
    /* tab page */
    MODEL(6, 0) = 344;
    MODEL(6, 1) = 345;
    MODEL(6, 2) = 346;
    MODEL(6, 3) = 378;
    MODEL(6, 4) = 379;
    MODEL(6, 5) = 0;
}
