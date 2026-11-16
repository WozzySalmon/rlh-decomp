/* journal_list_draw 0x179610: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the rects are
 * four int assignments each, the colour is a local copied at its declaration, and journal_heading_colour is AT_ABS
 * (the proposal)).
 * Draws the journal's list page: the two
 * headings, then the rows of the chapter's entries, the selected one
 * highlighted (verified from the disassembly).
 * The shapes the original's words show (verified from the disassembly): the two
 * rects are filled by four int assignments each (a four `sw` block, not an
 * initialiser's ldl/ldr copy), and the colour is a local copied from the global
 * at its declaration, so its address is built with lui+addiu. */
#include "journal.h"
#include "ui_draw.h"

typedef struct { unsigned char c[4]; } Rgba;   /* a 4-byte copy of the colour (the game copies it with lwl/lwr) */

void journal_list_draw(void)
{
    int picture_rect[4];
    int text_rect[4];
    Rgba colour = *(Rgba *)journal_heading_colour;
    JournalNode *highlight;

    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    text_from_fb_x(175, 60);
    text_layout(strings_res + 0x6e59, 0, 0, 0, 0, 1.0f);
    text_from_fb_x(245, 60);
    text_layout(strings_res + 0x6e5f, 0, 0, 0, 0, 1.0f);
    picture_rect[0] = 245;
    picture_rect[1] = 90;
    picture_rect[2] = 420;
    picture_rect[3] = 220;
    text_rect[0] = 245;
    text_rect[1] = 90;
    text_rect[2] = 420;
    text_rect[3] = 220;
    if (journal_view.current) {
        highlight = 0;
        if (journal_view.substate == JOURNAL_LIST)
            highlight = journal_view.current;
        journal_rows_draw(journal_view.lists[journal_view.chapter], highlight, picture_rect, text_rect, journal_view.list_scroll, 20, 20);
    }
}
