/* card_sync_retry 0x1a1d50: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * Calls sceMcInit up to card->retries times until it returns a non-negative result; returns the last result (verified: the words; the name is the lead's, the callee is the export's sceMcInit). */
#include "card.h"

int card_sync_retry(CardObject *card)
{
    int n = card->retries;
    int r;
    do {
        r = sceMcInit();
        n--;
        if (r >= 0)
            break;
    } while (n != 0);
    return r;
}
