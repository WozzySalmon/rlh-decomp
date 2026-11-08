/* journal_list_draw 0x179610: draws the journal's list page: the two
 * headings, then the rows of the chapter's entries, the selected one
 * highlighted (verified from the disassembly). */
#include "journal.h"
#include "ui_draw.h"

void journal_list_draw(void)
{
    int picture_rect[4] = { 245, 90, 420, 220 };
    int text_rect[4] = { 245, 90, 420, 220 };
    struct { unsigned char c[4]; } colour;
    JournalNode *highlight;

    font_current = 0;
    colour = *(typeof(colour) *)journal_heading_colour;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(colour.c);
    text_from_fb_x(175, 60);
    text_layout(strings_res + 0x6e59, 0, 0, 0, 1.0f, 0);
    text_from_fb_x(245, 60);
    text_layout(strings_res + 0x6e5f, 0, 0, 0, 1.0f, 0);
    if (journal_view.current) {
        highlight = 0;
        if (journal_view.substate == JOURNAL_LIST)
            highlight = journal_view.current;
        journal_rows_draw(journal_view.lists[journal_view.chapter], highlight, picture_rect, text_rect, journal_view.list_scroll, 20, 20);
    }
}
