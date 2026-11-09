/* card_dir_entry_name 0x1a1c20: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * The name of save `index` of port `a2` (card->saves[a2][index].name) when the index is below the port's save count and its status is 1 (good), else 0 (verified: the words). */
#include "card.h"

char *card_dir_entry_name(CardObject *card, int index, int a2)
{
    if (card->save_count[a2] > index) {
        if (card->saves[a2][index].status == 1)
            return card->saves[a2][index].name;
    }
    return 0;
}
