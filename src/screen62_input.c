/* screen62_input 0x173ea8: UNCHECKED (match_check.py: NO MATCH, 99 words differ, ours 219 words, original 222; the card_get inlines come out with the vtable pointer in v0 and the entry in v1, the original's the other way, and the original keeps two separate screen_pop blocks). The memory-card check screen's input (screen 62; inferred): refreshes the card status; with bit 0x10 of port 0's flags
 * pushes screen 50; without bit 0x100 pops and pushes 46; else rebuilds the save list and, by the list's counts and the screen below on
 * the stack (39 or 40), pops or pushes 51 or 52. The first time through it also loads the settings of the newest save (card_latest_save
 * of the save count, -1 when there is none) and sets intro_enabled, which here is a once-only flag (verified from the words; roles inferred). */
#include "card_menu.h"

OWN(0x40fc7c, unsigned char screen_count);   /* screen.h names it */
OWN(0x40fed0, int card_list_count);          /* screen39_input.c */
OWN(0x40fed4, int card_list_limit);          /* screen40_input.c */
OWN(0x40fed8, int intro_enabled);            /* intro.h names it */

void screen62_input(void)
{
    int saves;
    int newest;

    card_get();
    card_refresh_status(card_object);
    card_get();
    if (card_get_status_flags(card_object, 0) & 0x10) {
        if (intro_enabled)
            screen_push_enter(50, 1);
        else
            screen_push_enter(50, 1);
    } else {
        card_get();
        if (card_status_has_bit_0x100(card_object, 0) == 0) {
            screen_pop();
            screen_push_enter(46, 1);
        } else {
            card_build_save_slot_list();
            if (card_list_limit <= 0) {
                if (intro_enabled == 0)
                    goto push52;
                if (screen_stack[screen_count - 2] == 40) {
                    card_get();
                    if (card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0) > 0) {
                        screen_pop();
                        goto done;
                    }
                push52:
                    screen_push_enter(52, 1);
                    goto done;
                }
            }
            if (screen_stack[screen_count - 2] == 39) {
                card_get();
                if (card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0) > 0)
                    screen_pop();
                else
                    screen_push_enter(51, 1);
            } else
                screen_pop();
        }
    }
done:
    if (intro_enabled == 0) {
        newest = -1;
        card_get();
        saves = card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0);
        card_list_count = saves;
        if (saves > 0) {
            card_get();
            newest = card_latest_save(card_object, card_list_count);
        }
        card_get();
        card_settings_load(card_object, newest);
        intro_enabled = 1;
    }
}
