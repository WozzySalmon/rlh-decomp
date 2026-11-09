/* card_close_handle_retry 0x1a0c70: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Closes the open file's handle (card +0x480), asking sceMcClose up to card->retries times and finishing each
 * accepted call with sceMcSync; then marks the handle closed (-1) and returns the last result (verified: the words).
 * The retry loop decrements `tries` before testing the result (the original's `addiu s0,s0,-1` sits in the `bgez` delay slot); `while (status < 0 && --tries)` does not give that.
 */
#include "card.h"

int card_close_handle_retry(CardObject *card)
{
    int status = -1;
    int handle = CARD_HANDLE(card);
    int tries = card->retries;

    do {
        status = sceMcClose(handle);
        if (status >= 0)
            sceMcSync(0, 0, &status);
        tries--;
        if (status >= 0)
            break;
    } while (tries != 0);
    CARD_HANDLE(card) = -1;
    return status;
}
