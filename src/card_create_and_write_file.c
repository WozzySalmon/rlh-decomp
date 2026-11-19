/* card_create_and_write_file 0x1a2788: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * change decomp-permuter found (2026-11-13; research/permuter/tries/card_create_and_write_file.c)).
 *
 * Creates the file `name` (sceMcOpen mode 0x200) on the port and slot, writes size bytes of data (sceMcWrite), closes it (sceMcClose), each call retried card->retries times and finished with sceMcSync; returns the last result, -1 if the open failed, and skips the close if the write failed (verified: the words; roles inferred).
 * `handle` is the open's status re-read after its sceMcSync: the original tests that copy, not the one the call returned (verified: the `bgez` after the reload), which is also why the ``while`` tests `open_status` and not `handle` - the failed call's test only stays unthreaded if the two differ (the loop-exit shape of card_close_handle_retry, a MATCH). */
#include "card.h"

OWN(0x411468, CxxTypeInfo cmemcard_type_info_record);   /* CMemCard's type information (card_type_info.h) */

/* nudge: the test `handle >= 0` through an inline function, as decomp-permuter found (2026-11-13) */
static inline int card_handle_ok(int handle)
{
    return handle >= 0;
}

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
    if (card_handle_ok(handle)) {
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

/* cmemcard_type_info 0x1a2958 (no export entry: the export folds it into card_create_and_write_file's range, after
 * 24 dead words the original has there, so match_check.py compares it at its own address). CMemCard's
 * type-information function, as g++ 2.x makes it: builds the record on first use (its vtable word is 0 until then)
 * and returns it (verified from the words). */
CxxTypeInfo *cmemcard_type_info(void)
{
    if (!cmemcard_type_info_record.vtable)
        cxx_user_type_info_ctor(&cmemcard_type_info_record, "8CMemCard");
    return &cmemcard_type_info_record;
}
