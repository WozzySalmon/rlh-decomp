/* card_read_file 0x1a2058: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 64 words, original 63; the original sets the result register (-1) after the assert, in the refresh call's delay slot, and fills the retry loop's `bgez` delay slot with the decrement; ours sets it at the top and uses `bgezl`).
 *
 * Reads size bytes from the open file into buffer: asserts a port is open (CurrentPort>=0, line 947), refreshes the status, and when the handle is valid and the slot's flag 4 is set calls sceMcRead (retrying, finishing with sceMcSync); returns the byte count or the error, -1 when not ready (verified: the words). */
#include "card.h"

int card_read_file(CardObject *card, void *buffer, int size)
{
    int status;
    int result = -1;
    int handle, tries;

    if (CARD_CURRENT_PORT(card) < 0)
        __assert(memcard_source_file, 947, "CurrentPort>=0");
    card_refresh_status(card);
    handle = CARD_HANDLE(card);
    if (handle >= 0
        && (card->status[CARD_CURRENT_PORT(card)][card->slot].flags & 4)) {
        status = result;
        tries = card->retries;
        do {
            status = sceMcRead(handle, buffer, size);
            if (status >= 0)
                sceMcSync(0, 0, &status);
        } while (status < 0 && --tries != 0);
        result = status;
    }
    return result;
}
