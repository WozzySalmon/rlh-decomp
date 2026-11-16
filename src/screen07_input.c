/* screen07_input 0x16eaa8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The control-scheme picker's input: pad bit 0x8000 (left) steps the scheme (byte 5 of the menu_block block,
 * kept in 0 to 2) down and 0x2000 (right) up, each writing it to the control scheme (the byte at pad port 0 +0x1c0) and playing sound 0x157;
 * bit 0x10 (cancel) pops the screen with sound 0x15a; bit 0x40 (confirm) stores the scheme into the block's word at +8 and pops with sound
 * 0x15a (verified from the words; roles inferred). */
#include "screen.h"

void screen07_input(void)
{
    if (pad_ports[0].word_108 & 0x8000) {
        menu_block.brightness.level--;
        if (menu_block.brightness.level < 0)
            menu_block.brightness.level++;
        pad_ports[0].control_scheme = menu_block.brightness.level;
        ui_sound_play(343);
    }
    if (pad_ports[0].word_108 & 0x2000) {
        menu_block.brightness.level++;
        if (menu_block.brightness.level >= 3)
            menu_block.brightness.level--;
        pad_ports[0].control_scheme = menu_block.brightness.level;
        ui_sound_play(343);
    }
    if (pad_ports[0].word_108 & 0x10) {
        screen_pop();
        ui_sound_play(346);
    }
    if (pad_ports[0].word_108 & 0x40) {
        menu_block.brightness.saved = menu_block.brightness.level;
        screen_pop();
        ui_sound_play(346);
    }
}
