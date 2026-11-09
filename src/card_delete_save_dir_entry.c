/* card_delete_save_dir_entry 0x1aed10: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * A jump to card_delete_save_dir with the same arguments (verified from the words). */
#include "card.h"

int card_delete_save_dir_entry(CardObject *card, char *name, int a2)
{
    return card_delete_save_dir(card, name, a2);
}
