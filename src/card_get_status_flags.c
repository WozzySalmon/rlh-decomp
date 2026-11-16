/* card_get_status_flags 0x1a14d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Asserts the port index is valid (CMemCard.cpp line 409), refreshes every slot's status and returns the flag word
 * of the port and the card object's current slot. */
#include "card.h"

unsigned int card_get_status_flags(CardObject *card, int port)
{
    if (port >= card_port_count)
        __assert(memcard_source_file, 409, memcard_port_assertion);
    card_refresh_status(card);
    return card->status[port][card->slot].flags;
}
