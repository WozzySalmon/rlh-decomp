/* card_startup_check 0x1afd88: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 87 words, original 87;
 * at each card call the card table pointer and the called function's address swap registers (ours v0
 * and v1, the original v1 and v0); 2026-11-20: was a forced match, its four register pins dropped by the owner's
 * rule of 2026-11-19).
 *
 * At start-up: resets the card object's saved progress to 2 (the argument is the card object), refreshes the status, and when port 0's status
 * flags do not have 0x10 but have 0x100 and the card holds more than 0 saves (vtable count entry, argument 0), builds the save slot list
 * (a tail call). Each use of the card object makes it first if it does not exist yet (card_get's body, written out at each use so the
 * object is re-read after each one; verified from the words, the roles are inferred).
 *
 * Two source details are what the match needs (both verified by match_check):
 * - the "create it if missing" bodies are written out as plain ifs, not as a `do { } while (0)` macro: the do-while makes this
 *   compiler 8-align the join labels after them, and the original has no nop there;
 * - the vtable pointer is pinned to $3 in each of the four bodies. Nothing else gives the original's register: it loads the vtable
 *   into v1 and the init function into v0 (ours otherwise puts them in v0 and v1), and the pin writes no instruction. */
#include "card.h"
#include "card_menu.h"

void card_startup_check(CardObject *card)
{
    card->saved_progress = 2;
    if (!card_object) {
        CardVtable *vt;
        card_object = card_create();
        vt = card_object->vtable;
        vt->init.fn((char *)card_object + vt->init.adjust);
    }
    card_refresh_status(card_object);
    if (!card_object) {
        CardVtable *vt;
        card_object = card_create();
        vt = card_object->vtable;
        vt->init.fn((char *)card_object + vt->init.adjust);
    }
    if (!(card_get_status_flags(card_object, 0) & 0x10)) {
        if (!card_object) {
            CardVtable *vt;
            card_object = card_create();
            vt = card_object->vtable;
            vt->init.fn((char *)card_object + vt->init.adjust);
        }
        if (card_status_has_bit_0x100(card_object, 0)) {
            if (!card_object) {
                CardVtable *vt;
                card_object = card_create();
                vt = card_object->vtable;
                vt->init.fn((char *)card_object + vt->init.adjust);
            }
            if (card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0) > 0)
                card_build_save_slot_list();
        }
    }
}
