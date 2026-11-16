/* email_list_draw 0x179758: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Draws the email list when an email is current: journal_rows_draw of the email list with no highlight, in the box
 * at (175, 60), 420 by 240, with 20 by 20 pictures and the scroll word at journal_view +6 (verified from the
 * disassembly; the +6 role is open). */
#include "journal.h"

void email_list_draw(void)
{
    int picture_rect[4];
    int text_rect[4];

    picture_rect[0] = 175;
    picture_rect[1] = 60;
    picture_rect[2] = 420;
    picture_rect[3] = 240;
    text_rect[0] = 175;
    text_rect[1] = 60;
    text_rect[2] = 420;
    text_rect[3] = 240;
    if (journal_view.current_email)
        journal_rows_draw(journal_view.email_list, 0, picture_rect, text_rect, *(unsigned short *)(journal_view.unknown_06 + 0), 20, 20);
}
