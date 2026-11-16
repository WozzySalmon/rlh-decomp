/* journal_add_email 0x17a3c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Adds an email record (kind 0) to the email list in the box at (175, 60), 420 by 240; the first email also
 * becomes the current one (verified from the disassembly; the arguments' roles as journal_add_entry's value, id
 * and kind-0 extra, inferred). */
#include "journal.h"
#include "script_actions.h"

void journal_add_email(int a0, int a1, int a2)
{
    int rect[4];

    rect[0] = 175;
    rect[1] = 60;
    rect[2] = 420;
    rect[3] = 240;
    journal_add_record(&journal_view.email_list, 0, a0, a1, 0, 0, a2, rect);
    if (journal_view.current_email == 0)
        journal_view.current_email = journal_view.email_list;
}
