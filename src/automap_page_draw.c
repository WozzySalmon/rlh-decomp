/* automap_page_draw 0x16a858: byte for byte the original's (match_check.py: MATCH, 2026-11-22 ).
 * The forced match's notes: three v0 pins
 * and an empty asm rebuild the pen address in the branch delay slot.
 * The automap page: its models and labels (all bright), dithering back on, the UI camera
 * ended, then the map itself (screen22_draw) (verified from the disassembly). */
#include "ui_draw.h"
#include "ingame_menu.h"

OWN(0x40fcc8, unsigned char text_colour_bright[4]);   /* the header's name; gp-relative here, so this file's own */

void automap_page_draw(MenuView *view)
{
    int i;
    unsigned char *pen;

    for (i = 0; menu_automap_models[i].model != 0; i++) {
        ModelRecord *rec = &model_records[menu_automap_models[i].model];

        ui_model_render(view, rec->clump, 1);
    }
    if (menu_automap_texts[0].text != 0) {
        unsigned char *texts;

        do { } while (0);   /* nudge: an empty block (a macro's leftover?) keeps the table's address in v0 */
        texts = (unsigned char *)&menu_automap_texts[0];
        pen = texts + 8;

        do {
            text_set_clip(10, 10, 438, 630);
            text_set_colour(text_colour_bright);
            text_from_fb_x(*(short *)(pen - 4), *(short *)pen);
            text_layout(*(char **)(pen - 8), 0, 0, 0, 0, 1.0f);
            pen += 12;
        } while (*(char **)(pen - 8) != 0);
    }
    gs_reg_set(1, 1);
    hud_end();
    screen22_draw();
}
