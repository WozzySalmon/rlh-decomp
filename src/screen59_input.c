/* screen59_input 0x175400: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since card.h's
 * CardInitEntry.fn returns a value).
 * The
 * forced match's notes: card_get's body is written out with the vtable pointer pinned to $3 (a nudge, as
 * screen62_input does).
 * Deletes the selected save (screen 59) (inferred): card_delete_save_dir on the directory
 * entry at top + row; on success rebuilds the slot list and pops, otherwise pushes screen 53 (verified from the
 * disassembly). */
#include "card_menu.h"

/* nudge: card_get's body with the vtable pointer pinned to $3, as screen62_input does: the original loads the vtable
 * into v1 and the init entry into v0. */
static __inline__ CardObject *card_get_or_create(void)
{
    if (!card_object) {
        CardVtable *vt;
        card_object = card_create();
        vt = card_object->vtable;
        vt->init.fn((char *)card_object + vt->init.adjust);
    }
    return card_object;
}

void screen59_input(void)
{
    card_get_or_create();
    if (!card_delete_save_dir(card_object, card_dir_entry_name(card_get_or_create(), menu_block.card_list.top + menu_block.card_list.row, 0), 0)) {
        card_build_save_slot_list();
        screen_pop();
    } else
        screen_push_enter(53, 1);
}
