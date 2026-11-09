/* card_get_status_flags_cached 0x1a15d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * Asserts the port index (CMemCard.cpp line 483) and returns the flag word of the port and current slot without refreshing (verified: the words). The export's range runs on past the function: its first routine ends at +0x6c and a second, unnamed routine starts at +0x78 (0x1a1648) and runs to card_dir_entry_name at 0x1a1c20 (a merged range, 375 words; it builds a path with strcat and strlen and calls sceMcChdir and sceMcGetDir: not written). */
#include "card.h"

unsigned int card_get_status_flags_cached(CardObject *card, int port)
{
    if (port >= card_port_count)
        __assert(memcard_source_file, 483, memcard_port_assertion);
    return card->status[port][card->slot].flags;
}
