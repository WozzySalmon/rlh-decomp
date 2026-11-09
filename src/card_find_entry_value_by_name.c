/* card_find_entry_value_by_name 0x1a1c78: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * Asks the card object's vtable count entry about the port; when it and the port's save count are positive, walks the port's saves by strcmp of the name and returns the matching save's size field, -1 if none (verified: the words; roles inferred). Loop-shape lesson: a do-while with the count read as card->save_count[port] each time, i = 0 set after the vtable call. */
#include "card.h"
#include "system.h"

int card_find_entry_value_by_name(CardObject *card, char *name, int port)
{
    int result = -1;
    int i;

    if (card->vtable->count.fn((char *)card + card->vtable->count.adjust, port) > 0) {
        i = 0;
        if (card->save_count[port] > 0) {
            do {
                if (strcmp(name, card->saves[port][i].name) == 0) {
                    result = card->saves[port][i].size;
                    break;
                }
                i++;
            } while (i < card->save_count[port]);
        }
    }
    return result;
}
