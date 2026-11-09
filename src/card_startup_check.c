/* card_startup_check 0x1afd88: UNCHECKED (match_check.py: NO MATCH, 62 words differ, ours 90 words, original 87; the head matches to +0x28. The original has no `nop` between the reloaded `lw a0,card_object` and the `jal` that follows each card_get(), ours has one at each of three joins, which shifts everything after; the vtable pointer and function in the creation paths take v1/v0 in the original, v0/v1 in ours).
 *
 * At start-up: resets the card object's saved progress to 2 (the argument is the card object), refreshes the status, and when port 0's status
 * flags do not have 0x10 but have 0x100 and the card holds more than 0 saves (vtable count entry, argument 0), builds the save slot list
 * (a tail call). Each use of the card object makes it first if it does not exist yet (card_get's body, written out with CARD_ENSURE so the
 * object is re-read after each one; verified from the words, the roles are inferred). */

#include "card.h"
#include "card_menu.h"

#define CARD_ENSURE() \
    do { \
        if (!card_object) { \
            card_object = card_create(); \
            card_object->vtable->init.fn((char *)card_object + card_object->vtable->init.adjust); \
        } \
    } while (0)

void card_startup_check(CardObject *card)
{
    int have = card_object != 0;

    card->saved_progress = 2;
    if (!have) {
        card_object = card_create();
        card_object->vtable->init.fn((char *)card_object + card_object->vtable->init.adjust);
    }
    card_refresh_status(card_object);
    CARD_ENSURE();
    if (!(card_get_status_flags(card_object, 0) & 0x10)) {
        CARD_ENSURE();
        if (card_status_has_bit_0x100(card_object, 0)) {
            CARD_ENSURE();
            if (card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0) > 0)
                card_build_save_slot_list();
        }
    }
}
