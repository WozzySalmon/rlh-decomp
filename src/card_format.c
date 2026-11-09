/* card_format 0x1a1238: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Formats the card on `port` when its status says it is ready (flag 4 of card_get_status_flags): asks sceMcFormat
 * for the current slot up to card->retries times, finishing each accepted call with sceMcSync, and returns the last
 * result; -1 when the card isn't ready (verified: the words).
 * The retry loop is the same shape as card_close_handle_retry's.
 */
#include "card.h"

int card_format(CardObject *card, int port)
{
    int result = -1;
    int status, slot, tries;

    if (card_get_status_flags(card, port) & 4) {
        status = result;
        slot = card->slot;
        tries = card->retries;
        do {
            status = sceMcFormat(port, slot);
            if (status >= 0)
                sceMcSync(0, 0, &status);
            tries--;
            if (status >= 0)
                break;
        } while (tries != 0);
        result = status;
    }
    return result;
}
