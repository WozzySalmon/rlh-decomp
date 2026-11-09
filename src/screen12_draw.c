/* screen12_draw 0x1798f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08). The journal screen's draw: the screen model (group 290) on the menu matrix, then, while the journal view is active (the word at +0xb8), the two header lines ("Journal not available in demo", "Press O to exit") and the page for the sub-page: the entry list with the email list (1) or the open entry with the email list (2) (verified from the disassembly; the strings are the original's literals at 0x3f8fd0 and 0x3f8ff0). */
#include "journal.h"
#include "ui_draw.h"
#include "hud.h"
#include "screen.h"

/* text_layout with the float last, as screen05_draw: the original's first call here sets f12 after t0. */
typedef char *(*TextLayoutFn)(char *text, int a1, int mode, int a3, void *raster, float scale);

void screen12_draw(void)
{
    float scale;

    ui_camera_begin(0, 0, 0, 1, 1);
    ui_model_render(menu_model_matrix(), MODEL_CLUMP(290), 1);
    if (journal_view.unknown_b8) {
        text_set_clip(10, 10, 438, 630);
        scale = 1.0f;
        text_from_fb_x(0, 224);
        ((TextLayoutFn)text_layout)("Journal not available in demo", 0, 4, 1, 0, scale);
        text_from_fb_x(0, 254);
        text_layout("Press O to exit", 0, 4, 1, scale, 0);
        switch (journal_view.substate) {
        case JOURNAL_LIST:
            journal_list_draw();
            email_list_draw();
            break;
        case JOURNAL_ENTRY:
            journal_entry_view_draw();
            email_list_draw();
            break;
        }
    }
    hud_end();
}
