/* journal_clear 0x17a8d8: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 22 words, original 22; the first memset's address: the original builds it with lui+addiu together (a global of 8 bytes or less, the assembler's macro) but journal.h declares journal_goals as 120 bytes, so GCC splits the lui from the addiu). Clears the journal's saved state: the first 8 bytes of the goals block (0x40ffc0), the 100-byte block at 0x30fc20 (role open), the 192-byte journal view (0x30fc88), and the journal tab's flag (journal_state_flag). Sizes verified from the words, roles inferred. */
#include "journal.h"
#include "ingame_menu.h"

void journal_clear(void)
{
    memset(journal_goals, 0, 8);
    memset(journal_email_block, 0, 100);
    memset(&journal_view, 0, 192);
    journal_state_flag = 0;
}
