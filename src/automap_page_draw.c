/* automap_page_draw 0x16a858: the automap page: its models and labels (all bright), dithering back on, the UI
 * camera
 * ended, then the map itself (screen22_draw) (verified from the disassembly). */
#include "ui_draw.h"
#include "ingame_menu.h"

void automap_page_draw(MenuView *view)
{
    int i = 0;
    MenuPageText *line;

    if (menu_automap_models[0].model != 0) {
        do {
            ui_model_render(view, MODEL_CLUMP(menu_automap_models[i].model), 1);
            i++;
        } while (menu_automap_models[i].model != 0);
    }
    if (menu_automap_texts[0].text != 0) {
        line = menu_automap_texts;
        do {
            text_set_clip(10, 10, 438, 630);
            text_set_colour(text_colour_bright);
            text_from_fb_x(line->x, line->y);
            text_layout(line->text, 0, 0, 0, 0, 1.0f);
            line++;
        } while (line->text != 0);
    }
    gs_reg_set(1, 1);
    hud_end();
    screen22_draw();
}
