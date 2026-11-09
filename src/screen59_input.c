/* screen59_input 0x175400: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 55 words, original 55; register
 * choice only: the original keeps the vtable pointer in v1 and the entry's function in v0 in both inlined card_get
 * bodies, ours the reverse). Deletes the selected save (screen 59) (inferred): card_delete_save_dir on the directory
 * entry at top + row; on success rebuilds the slot list and pops, otherwise pushes screen 53 (verified from the
 * disassembly). */
#include "card_menu.h"

void screen59_input(void)
{
    card_get();
    if (!card_delete_save_dir(card_object, card_dir_entry_name(card_get(), menu_block.card_list.top + menu_block.card_list.row, 0), 0)) {
        card_build_save_slot_list();
        screen_pop();
    } else
        screen_push_enter(53, 1);
}
