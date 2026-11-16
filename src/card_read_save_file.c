/* card_read_save_file 0x1af800: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Reading the result
 * into `result` before the if/else (not `result = 0` and a `!=` test) is what defeats GCC's conditional move: the
 * original keeps the card in s1 and the name in s0, and sets the result in the branch's delay slot
 * (`beq v0,s3; daddu s4,zero,zero; addiu s4,zero,-5`).
 *
 * Reads the data file of the save called `name` (port `port`) into `buffer`: refreshes the card status, finds the directory entry, and
 * returns -99 when its size is more than max_size (without opening), else opens the "Data" file for reading, reads max_size bytes and
 * closes it. Returns 0, -1 (not found or not openable) or -5 (short read). All verified from the words; the argument roles are inferred. */

#include "card.h"

int card_read_save_file(CardObject *card, char *name, int max_size, char *buffer, int port)
{
    int result = -1;
    int index = result;

    card_refresh_status(card);
    if (card_find_dir_entry_index(card, name, &index, port)) {
        if (max_size < card_find_entry_value_by_name(card, name, port))
            return -99;
        if (card_open_file(card, name, card_data_name, 1, port) >= 0) {
            result = card_read_file(card, buffer, max_size);
            if (result != max_size)
                result = -5;
            else
                result = 0;
            card_close_handle_retry(card);
        }
    }
    return result;
}
