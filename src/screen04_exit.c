/* screen04_exit 0x16d418: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Leaving the sound options screen: applies the output mode and the master volume (volume / 10.0) (verified from
 * the words). */
#include "screen.h"
#include "card.h"
#include "sound.h"

void screen04_exit(void)
{
    sound_set_output_mode(menu_block.sound.mode);
    sound_set_master(menu_block.sound.volume / 10.0f);
}
