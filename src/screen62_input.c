/* screen62_input 0x173ea8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The memory-card check screen's input (screen 62; inferred): refreshes the card status; with bit 0x10 of port 0's flags
 * pushes screen 50; without bit 0x100 pops and pushes 46; else rebuilds the save list and, by the list's counts and the screen below on
 * the stack (39 or 40), pops or pushes 51 or 52. The first time through it also loads the settings of the newest save (card_latest_save
 * of the save count, -1 when there is none) and sets intro_enabled, which here is a once-only flag (verified from the words; roles inferred).
 *
 * Two source details are what the match needs (both verified by match_check):
 * - the "create the card if it does not exist yet" bodies are written out in card_get_or_create below, which
 *   pins the vtable pointer to $3: the original loads the vtable into v1 and the init entry into v0, ours otherwise
 *   puts them in v0 and v1, and the pin writes no instruction (card_startup_check, a match, needs the same pin);
 * - the two count checks and their pops are written with explicit gotos (push52/pop/second) so that each screen_pop
 *   is its own call site in the original's place; a plain if/else lets this compiler merge the first block's pop
 *   with the second's. */
#include "card_menu.h"

OWN(0x40fc7c, unsigned char screen_count);
OWN(0x40fed0, int card_list_count);
OWN(0x40fed4, int card_list_limit);
OWN(0x40fed8, int intro_enabled);

/* card_get's body written out so the vtable pointer can be pinned to $3: the original loads
 * the vtable into v1 and the init entry into v0, ours puts them in v0 and v1 otherwise; the
 * pin writes no instruction (card_startup_check, a match, needs the same). */
static __inline__ CardObject *card_get_or_create(void)
{
    if (!card_object) {
        register CardVtable *vt asm("$3");
        card_object = card_create();
        vt = card_object->vtable;
        vt->init.fn((char *)card_object + vt->init.adjust);
    }
    return card_object;
}

void screen62_input(void)
{
    int saves;
    int newest;

    card_get_or_create();
    card_refresh_status(card_object);
    card_get_or_create();
    if (card_get_status_flags(card_object, 0) & 0x10) {
        if (intro_enabled)
            screen_push_enter(50, 1);
        else
            screen_push_enter(50, 1);
    } else {
        card_get_or_create();
        if (card_status_has_bit_0x100(card_object, 0) == 0) {
            screen_pop();
            screen_push_enter(46, 1);
        } else {
            card_build_save_slot_list();
            if (card_list_limit > 0)
                goto second;
            if (intro_enabled == 0)
                goto push52;
            if (screen_stack[screen_count - 2] == 40) {
                card_get_or_create();
                if (card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0) > 0)
                    goto pop;
                goto push52;
            }
            goto second;
        push52:
            screen_push_enter(52, 1);
            goto done;
        pop:
            screen_pop();
            goto done;
        second:
            if (screen_stack[screen_count - 2] == 39) {
                card_get_or_create();
                if (card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0) <= 0) {
                    screen_push_enter(51, 1);
                    goto done;
                }
            }
            screen_pop();
        }
    }
done:
    if (intro_enabled == 0) {
        newest = -1;
        card_get_or_create();
        saves = card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0);
        card_list_count = saves;
        if (saves > 0)
            newest = card_latest_save(card_get_or_create(), card_list_count);
        card_settings_load(card_get_or_create(), newest);
        intro_enabled = 1;
    }
}
