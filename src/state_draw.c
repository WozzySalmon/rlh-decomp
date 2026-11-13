/* state_draw 0x1b6f70: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Calls the current game state's draw callback, the fourth word of its row in
 * game_state_table (the header's cb1 sits at that offset, +0x20; the row's callbacks are the last four words of
 * the table's 0x28-byte rows, and state_tick already calls +0x1c as the tick, so the header's names are a proposal
 * for the lead: inferred from the table's bytes). */
#include "state.h"
#include "screen.h"

OWN(0x410488, int game_state);              /* screen.h names it */

void state_draw(void)
{
    (game_state_table + game_state)->cb1();
}
