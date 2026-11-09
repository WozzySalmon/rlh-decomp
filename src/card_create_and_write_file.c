/* card_create_and_write_file 0x1a2788: UNCHECKED (match_check.py: NO MATCH, 46 words differ, ours 92 words, original 131; every word up to +0x84 is the original's, and the write and close loops from +0xb0 on are too; left: the open loop's exit `bgez` jumps past the write phase's own `bltz` test (ours +0xa0, the original +0x98), so from +0x98 on the block order differs by one word and the failed open's return copy ends up in the `bltz` delay slot instead of the one shared at +0x13c. The export's range also holds the +0x16c-0x170 padding and an unnamed lazy-init getter for a C++ type-info object at 0x1a2958).
 *
 * Creates the file `name` (sceMcOpen mode 0x200) on the port and slot, writes size bytes of data (sceMcWrite), closes it (sceMcClose), each call retried card->retries times and finished with sceMcSync; returns the last result, -1 if the open failed, and skips the close if the write failed (verified: the words; roles inferred).
 * `handle` is the open's status re-read after its sceMcSync: the original tests that copy, not the one the call returned (verified: the `bgez` after the reload), which is also why the ``while`` tests `open_status` and not `handle` - the failed call's test only stays unthreaded if the two differ (the loop-exit shape of card_close_handle_retry, a MATCH). */
#include "card.h"

int card_create_and_write_file(CardObject *card, int port, int slot, char *name, void *data, int size)
{
    int result = -1;
    int open_status = result;
    int write_status, close_status;
    int handle, tries;

    tries = card->retries;
    do {
        open_status = sceMcOpen(port, slot, name, 512);
        handle = open_status;
        if (handle >= 0) {
            sceMcSync(0, 0, &open_status);
            handle = open_status;
        }
    } while (open_status < 0 && --tries != 0);
    if (handle >= 0) {
        write_status = -1;
        tries = card->retries;
        do {
            write_status = sceMcWrite(handle, data, size);
            if (write_status >= 0)
                sceMcSync(0, 0, &write_status);
            tries--;
            if (write_status >= 0)
                break;
        } while (tries != 0);
        result = write_status;
        if (result >= 0) {
            close_status = -1;
            tries = card->retries;
            do {
                close_status = sceMcClose(handle);
                if (close_status >= 0)
                    sceMcSync(0, 0, &close_status);
                tries--;
                if (close_status >= 0)
                    break;
            } while (tries != 0);
            result = close_status;
        }
    }
    return result;
}
