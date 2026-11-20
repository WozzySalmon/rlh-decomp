/* screen62_input 0x173ea8: UNCHECKED (match_check.py: NO MATCH, 32 words differ, ours 222 words, original 222; at
 * each card call the card table pointer and the called function's address swap registers (ours v0 and v1, the
 * original v1 and v0); 2026-11-20: was a forced match, its register pin dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the save list's rules are the original's blocks reached by goto, and
 * card_get's body pins the vtable pointer to $3.
 * The memory-card check screen's input (screen 62; inferred): refreshes the card status; with bit 0x10 of port 0's
 * flags it pushes screen 50 (the original tests intro_enabled there and pushes 50 either way); without bit 0x100
 * it pops and pushes 46; else it rebuilds the save list and, by the list's limit and count and by the screen below
 * on the stack (39 or 40), pops or pushes 51 or 52. The first time through it also loads the newest save's
 * settings (card_latest_save of the save count, -1 when there is none) and sets intro_enabled, a once-only flag
 * (verified from the words; roles inferred).
 *
 * Two source details are what the match needs:
 * - card_get's body is written out in card_get_or_create below with the vtable pointer pinned to $3: the original
 *   loads the vtable into v1 and the init entry into v0, and without the pin the two come out in v0 and v1 (32
 *   words differ; card_startup_check, a match, needs the same pin);
 * - the list's rules keep the original's six jumps and their blocks: `goto push52` (the intro flag is clear) and
 *   `goto pop` (there are saves to count) enter blocks written once, `goto second` (the screen below is not 40)
 *   enters the 39 test, and the three `goto done`s skip that test. Plain C instead is 9 words off for the pop as
 *   an if/else, 42 for the 39 test with a pop in each arm, 179 of 251 for all of it as if/else, and 161 of 224 for
 *   the escapes as `break` in a do/while(0).
 */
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
        CardVtable *vt;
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
            if (card_list_limit <= 0) {
                if (intro_enabled == 0)
                    goto push52;
                if (screen_stack[screen_count - 2] != 40)
                    goto second;
                card_get_or_create();
                if (card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0) > 0)
                    goto pop;
            push52:
                screen_push_enter(52, 1);
                goto done;
            pop:
                screen_pop();
                goto done;
            }
        /* The list has entries, or the screen below is not 40: 39 with no saves pushes 51, else it pops. */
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
