/* screen64_input 0x1759c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Pops the screen once the
 * sound system's error class reads 1 (verified from the disassembly). */
#include "card_menu.h"
#include "sound.h"

void screen64_input(void)
{
    if (sound_get_error_class() == 1)
        screen_pop();
}
