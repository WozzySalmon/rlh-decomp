/* card_status_has_bit_0x100 0x1a1d88: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * card_get_status_flags(card, port) & 0x100 (verified). */
#include "card.h"

int card_status_has_bit_0x100(CardObject *card, int port)
{
    return card_get_status_flags(card, port) & 0x100;
}
