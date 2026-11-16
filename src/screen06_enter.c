/* screen06_enter 0x16e538: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Entering screen 6: when this file's word at 0x40fd10 is 0, copies pad port 0's word at +0x1c4
 * (vibration_off) to +12 of the shared menu block and its byte at +0x1c0 (the control scheme) to +8, takes byte 5 from the low byte of that +12
 * word, copies player_arm_toggle to +16 and clears byte 4; otherwise it just clears the word at 0x40fd10 (verified from the words; roles of the
 * block's fields on this screen inferred from the sources). */
#include "screen.h"
#include "player.h"

OWN(0x40fd10, int scheme_picker_returned);   /* set by screen07_exit (the control-scheme picker); nonzero: this entry keeps the block and only clears it (verified uses; role inferred) */

void screen06_enter(void)
{
    if (scheme_picker_returned == 0) {
        menu_block.sound.volume = pad_ports[0].vibration_off;
        menu_block.sound.mode = *(unsigned char *)pad_ports[0].unknown_1c0;
        menu_block.sound.level = menu_block.sound.volume;
        menu_block.sound.word_10 = player_arm_toggle;
        menu_block.sound.row = 0;
    } else {
        scheme_picker_returned = 0;
    }
}
