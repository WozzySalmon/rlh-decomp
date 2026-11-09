/* egg_state_clear 0x12f7d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the egg sequence's state: the sack count, pending count, hatchling count, hatchling callback, the word
 * at 0x4111c4 and the drop timer, then every one of the 32 entries of the sack table (verified: the stores). */
#include "egg.h"

void egg_state_clear(void)
{
    int i;

    egg_sack_count = 0;
    egg_sacks_pending = 0;
    egg_hatchling_count = 0;
    egg_hatchling_callback = 0;
    egg_unknown_4111c4 = 0;
    egg_drop_timer = 0;
    for (i = 0; i < 32; i++) {
        egg_sack_table[i].sack = 0;
        egg_sack_table[i].dropped = 0;
    }
}
