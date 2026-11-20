/* automap_page_draw 0x16a858: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 81 words, original 81; the
 * address of the text table is built in v1 where the original uses v0 (the forms through a base pointer, an index
 * and a record pointer don't change it; the latter two are further off); 2026-11-20: was a forced match, its three
 * register pins and empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: three v0 pins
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
        pen = (unsigned char *)&menu_automap_texts[0] + 8;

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
