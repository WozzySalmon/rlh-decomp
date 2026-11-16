/* journal_reset 0x17a440: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; journal.h now declares
 * journal_goals as the original did, 8 bytes).
 * Clears the same state as journal_clear: the first 8 bytes of the goals block (0x40ffc0), the 100-byte block at
 * 0x30fc20 (role open), the 192-byte journal view (0x30fc88) and the journal tab's flag (verified from the words,
 * roles inferred). */
#include "journal.h"
#include "ingame_menu.h"

void journal_reset(void)
{
    memset(journal_goals, 0, 8);
    memset(journal_email_block, 0, 100);
    memset(&journal_view, 0, 192);
    journal_state_flag = 0;
}
