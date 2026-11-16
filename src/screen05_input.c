/* screen05_input 0x16d708: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The toggle screen's input: pad bits 0x2000 or 0x8000 (right, left) flip byte 5 of the shared menu
 * block (menu_block.sound.level, read as a signed byte) between 0 and 1 and play sound 0x158; bit 0x10 (cancel) pops with sound 0x15a; bit 0x40
 * (confirm) stores (byte 5 == 0) into the toggle word screen05_enter reads and pops with sound 0x15a (verified from the words; roles inferred). */
#include "screen.h"
#include "card.h"

OWN(0x40fd04, int screen05_toggle);

/* pad port 0's +0x108 word read as 64 bits by the first test (verified: ld) */
typedef struct PadPortWide { char unknown_00[0x108]; long pressed; } PadPortWide;

void screen05_input(void)
{
    if (((PadPortWide *)pad_ports)->pressed & 0xa000) {
        menu_block.sound.level = menu_block.sound.level == 0;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x10) {
        screen_pop();
        ui_sound_play(0x15a);
    }
    if (pad_ports[0].word_108 & 0x40) {
        screen05_toggle = ((signed char *)menu_block.bytes)[5] == 0;
        screen_pop();
        ui_sound_play(0x15a);
    }
}
