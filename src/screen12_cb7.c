/* screen12_cb7 0x17a858: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; journal.h now declares
 * journal_goals as the original did, 8 bytes).
 * The level-change callback: when the requested level equals the current game state, or the load mode is 2, clears
 * the journal's saved state (the first 8 bytes of the goals block, the 100-byte block, the 192-byte view; as
 * journal_clear without its flag) (verified from the words; roles inferred). */
#include "journal.h"
#include "level.h"
#include "path.h"

void screen12_cb7(void)
{
    if (level_requested == game_state || save_get_load_mode() == 2) {
        memset(journal_goals, 0, 8);
        memset(journal_email_block, 0, 100);
        memset(&journal_view, 0, 192);
    }
}
