/* screen03_input 0x16c888: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The brightness screen's input: pad bit 0x8000 (left) lowers the level (0 to 10) and 0x2000 raises
 * it, each setting the display brightness to level * step + 78 and playing sound 0x158; bit 0x10 (cancel) pops the screen with sound 0x15a;
 * bit 0x40 (confirm) stores the brightness into the block's saved word and pops with sound 0x15a (verified from the words). */
#include "screen.h"


void screen03_input(void)
{
    int step = 10;      /* kept in a register across the calls, as in screen03_enter */

    if (pad_ports[0].word_108 & 0x8000) {
        menu_block.brightness.level--;
        if (menu_block.brightness.level < 0)
            menu_block.brightness.level = 0;
        brightness = menu_block.brightness.level * step + 78;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x2000) {
        menu_block.brightness.level++;
        if (menu_block.brightness.level > 10)
            menu_block.brightness.level = 10;
        brightness = menu_block.brightness.level * step + 78;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x10) {
        screen_pop();
        ui_sound_play(0x15a);
    }
    if (pad_ports[0].word_108 & 0x40) {
        menu_block.brightness.saved = menu_block.brightness.level * step + 78;
        screen_pop();
        ui_sound_play(0x15a);
    }
}
