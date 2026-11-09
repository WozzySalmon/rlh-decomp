/* menu_view_init 0x175a60: UNCHECKED (match_check.py: NO MATCH, 63 words differ, ours 132 words, original 132; the
 * state block's 19 stores are scheduled in another order and the original forms a pointer to the origin vector (0x2e1b60)
 * for two of its three stores; the loop counters sit in a1 here and v1/a0 there). The store statements are written in the
 * order the original's schedule puts them in, which took the file from 112 differing words to 63; the three empty loops
 * are plain `for`s here (writing them as goto loops does not reproduce the original's in-loop -1). Initialises the
 * menu view: stores the default clip, mode and scale values into the block at 0x2e1b30, runs three empty counting loops
 * (their bodies are empty in the original: verified, only R5900 loop padding nops), clears the label lists of the quick
 * slots, the tab bar and the six pages (18 records each), and calls camera_reset_menu on the saved camera (verified from
 * the disassembly; roles of the block's fields open). */
#include "ui_draw.h"
#include "ingame_menu.h"

typedef struct TextInit { int text; int x; int y; } TextInit;

void menu_view_init(void)
{
    RwV3d zero;
    int i, j, k;
    TextInit *page;

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    menu_view_state.zero_24 = 0;
    menu_view_state.origin.z = zero.x;
    menu_view_state.mode = 167;
    menu_view_state.zero_40 = zero.x;
    menu_view_state.scale_4c = 1.0f;
    menu_view_state.one_18 = 1;
    menu_view_state.zero_20 = 0;
    menu_view_state.origin.x = zero.x;
    menu_view_state.origin.y = zero.x;
    menu_view_state.clip = 256;
    menu_view_state.one_14 = 1;
    menu_view_state.zero_1c = 0;
    menu_view_state.scale_48 = 1.0f;
    menu_view_state.zero_04 = 0;
    menu_view_state.zero_54 = 0;
    menu_view_state.zero_50 = 0;
    menu_view_state.zero_08 = 0;
    menu_view_state.zero_0c = 0;
    menu_view_state.zero_60 = 0;

    for (i = 109; i != -1; i--)
        ;
    for (i = 5; i != -1; i--)
        for (k = 19; k != -1; k--)
            ;
    for (i = 0; i != -1; i--)
        for (k = 19; k != -1; k--)
            ;
    page = (TextInit *)menu_quick_slot_texts;
    for (i = 0; i != -1; i--)
        for (k = 17; k != -1; k--) {
            page->text = 0;
            page->x = 0;
            page->y = 0;
            page++;
        }
    page = (TextInit *)menu_tab_texts;
    for (i = 0; i != -1; i--)
        for (k = 17; k != -1; k--) {
            page->text = 0;
            page->x = 0;
            page->y = 0;
            page++;
        }
    page = (TextInit *)menu_automap_texts;
    for (i = 5; i != -1; i--)
        for (k = 17; k != -1; k--) {
            page->text = 0;
            page->x = 0;
            page->y = 0;
            page++;
        }
    camera_reset_menu(&ui_saved_camera);
}
