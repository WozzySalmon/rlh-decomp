/* card_find_dir_entry_index 0x1a1168: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Looks for the save directory called `name` among the port's entries (verified: the words): asks the card's vtable
 * (entry +0x10) how many there are, sets *index to -1, and compares each entry's name (card_dir_entry_name) with
 * `name`; on the first equal one stores its index in *index and returns 1, else returns 0.
 * The `if (count > 0)` around the loop is what gives the original's guard.
 */
#include "card.h"
#include "system.h"

int card_find_dir_entry_index(CardObject *card, char *name, int *index, int port)
{
    int found = 0;
    int count, i;
    char *entry;

    count = card->vtable->count.fn((char *)card + card->vtable->count.adjust, port);
    *index = -1;
    if (count > 0) {
        for (i = 0; i < count; i++) {
            entry = card_dir_entry_name(card, i, port);
            if (entry && strcmp(name, entry) == 0) {
                *index = i;
                found = 1;
                break;
            }
        }
    }
    return found;
}
