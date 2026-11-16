/* screen04_enter 0x16d3a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Entering the sound options screen: reads the sound status block, takes the output mode (word at +60) and the
 * master volume ((float at +24 * 100 + 1) / 10, truncated) into the menu block, puts the cursor on row 0, the mode in level - 1 (+5) and the
 * volume in the byte at +6 (verified from the words; roles inferred). */
#include "screen.h"
#include "level.h"

void screen04_enter(void)
{
    int block[28];      /* the sound status block: 96 bytes, in a 112-byte local (the frame is 16 bytes bigger than the block; open) */

    sound_get_status_block(block);
    menu_block.sound.mode = block[15];
    menu_block.sound.row = 0;
    menu_block.sound.level = menu_block.sound.mode - 1;
    menu_block.sound.volume = (int)((((float *)block)[6] * 100.0f + 1.0f) / 10.0f);
    menu_block.sound.other = menu_block.sound.volume;
}
