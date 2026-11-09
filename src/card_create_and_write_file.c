/* card_create_and_write_file 0x1a2788: UNCHECKED (match_check.py: NO MATCH, 88 words differ, ours 95 words, original 131 (the export's range runs past the function: its last 3 retry loops end at +0x16c and the rest is padding and a second routine, an unnamed lazy-init getter for a C++ type-info object at 0x1a2958); the compared words are the original's but for the same retry loops' `bgez` delay slot, which shifts every later word).
 *
 * Creates the file `name` (sceMcOpen mode 0x200) on the port and slot, writes size bytes of data (sceMcWrite), closes it (sceMcClose), each call retried card->retries times and finished with sceMcSync; returns the last result, -1 if the open failed, and skips the close if the write failed (verified: the words; roles inferred). */
#include "card.h"

int card_create_and_write_file(CardObject *card, int port, int slot, char *name, void *data, int size)
{
    int result = -1;
    int open_status = result;
    int write_status, close_status;
    int handle, tries;

    tries = card->retries;
    do {
        handle = sceMcOpen(port, slot, name, 512);
        open_status = handle;
        if (open_status >= 0)
            sceMcSync(0, 0, &open_status);
    } while (open_status < 0 && --tries != 0);
    handle = open_status;
    if (handle >= 0) {
        write_status = -1;
        tries = card->retries;
        do {
            write_status = sceMcWrite(handle, data, size);
            if (write_status >= 0)
                sceMcSync(0, 0, &write_status);
        } while (write_status < 0 && --tries != 0);
        result = write_status;
        if (result >= 0) {
            close_status = -1;
            tries = card->retries;
            do {
                close_status = sceMcClose(handle);
                if (close_status >= 0)
                    sceMcSync(0, 0, &close_status);
            } while (close_status < 0 && --tries != 0);
            result = close_status;
        }
    }
    return result;
}
