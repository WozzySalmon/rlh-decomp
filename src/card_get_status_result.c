/* card_get_status_result 0x1a1550: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * Asserts the port index (CMemCard.cpp line 437), refreshes the status and returns the second word (free_blocks, +0xb78 + slot * 0x10 + port * 0x40) of the port and current slot's entry (verified: the words; the field's role is inferred). The export's range runs on past it: a dead word, then card_base_save_entry_label, written below. */
#include "card.h"

int card_get_status_result(CardObject *card, int port)
{
    if (port >= card_port_count)
        __assert(memcard_source_file, 437, memcard_port_assertion);
    card_refresh_status(card);
    return card->status[port][card->slot].free_blocks;
}

/* card_base_save_entry_label 0x1a15c8 (no export entry: the export folds it into the range above). The base class's version
 * of card_save_entry_label: no save has a label (verified: the words, and the base class's table at 0x3f9688). */
int card_base_save_entry_label(CardObject *card, char *text, int unused, int index, int port)
{
    return -1;
}
