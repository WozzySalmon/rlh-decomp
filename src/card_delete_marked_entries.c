/* card_delete_marked_entries 0x1aea70: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Deletes the port's save directories whose status is 3 (corrupt) and lowers the port's corrupt count for each that succeeded (verified from the words);
 * returns the count left (verified). */
#include "card.h"

int card_delete_marked_entries(CardObject *card, int port)
{
    int i;

    if (card->corrupt_count[port] != 0) {
        for (i = 0; i < card->save_count[port]; i++) {
            if (card->saves[port][i].status == 3) {
                if (card_delete_save_dir_entry(card, card->saves[port][i].name, port) >= 0)
                    card->corrupt_count[port]--;
            }
        }
    }
    return card->corrupt_count[port];
}
