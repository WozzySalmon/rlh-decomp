/* card_get_status_result 0x1a1550: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * Asserts the port index (CMemCard.cpp line 437), refreshes the status and returns the second word (free_blocks, +0xb78 + slot * 0x10 + port * 0x40) of the port and current slot's entry (verified: the words; the field's role is inferred). The export's range runs 3 words further, dead padding. */
#include "card.h"

int card_get_status_result(CardObject *card, int port)
{
    if (port >= card_port_count)
        __assert(memcard_source_file, 437, memcard_port_assertion);
    card_refresh_status(card);
    return card->status[port][card->slot].free_blocks;
}
