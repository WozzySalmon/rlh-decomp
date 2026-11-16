/* screen61_input 0x175760: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Formats the memory card
 * (screen 61) (inferred): on failure pushes screen 56; otherwise pops and, if the screen below is 39, pushes screens 62
 * and 51 (verified from the disassembly). */
#include "card_menu.h"

OWN(0x40fc7c, unsigned char screen_count);   /* screens stacked (screen.h names it) */

void screen61_input(void)
{
    card_get();
    if (card_format(card_object, 0) < 0) {
        screen_push_enter(56, 1);
        return;
    }
    screen_pop();
    if (screen_stack[screen_count - 1] != 39)
        return;
    screen_push(62);
    screen_push_enter(51, 1);
}
