/* card_read_file 0x1a2058: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 *
 * Reads size bytes from the open file into buffer: asserts a port is open (CurrentPort>=0, line 947), refreshes the
 * status, and when the handle is valid and the slot's flag 4 is set calls sceMcRead (retrying, finishing with
 * sceMcSync); returns the byte count or the error, -1 when not ready (verified: the words). The result starts at -1
 * only after the assert (the refresh call's delay slot holds it), and `status = result` before the loop is the
 * store the original makes (verified). */
#include "card.h"

int card_read_file(CardObject *card, void *buffer, int size)
{
    int got;   /* the read's result, tested through a copy: tested as `status` itself, the loop's exit goes
                  another way round (decomp-permuter, 2026-11-10) */
    int status;
    int result;
    int handle, tries;

    if (CARD_CURRENT_PORT(card) < 0)
        __assert(memcard_source_file, 947, "CurrentPort>=0");
    result = -1;
    card_refresh_status(card);
    handle = CARD_HANDLE(card);
    if (handle >= 0
        && (card->status[CARD_CURRENT_PORT(card)][card->slot].flags & 4)) {
        status = result;
        tries = card->retries;
        do {
            status = sceMcRead(handle, buffer, size);
            got = status;
            if (got >= 0)
                sceMcSync(0, 0, &status);
        } while (status < 0 && --tries != 0);
        result = status;
    }
    return result;
}
