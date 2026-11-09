/* screen04_input 0x16d1c0: UNCHECKED (match_check.py: NO MATCH, 52 words differ, ours 122 words, original 120; the right-arrow clamp of the volume row: the original reloads the byte (lbu, addiu -1, sb, then lb) where ours reuses the loaded value, shifting the rest by two words). The sound options screen's input. Pad bits 0x1000 / 0x4000 (up, down) swap the cursor row (0 output
 * mode, 1 volume) and the two rows' values (menu_block.sound.level is the active row's value, .other the other's) and play sound 0x158. Left (0x8000)
 * lowers and right (0x2000) raises the active value, clamped to 0..2 for the output mode and 0..10 for the volume; on the volume row it applies
 * level / 10 with sound_set_master at once; each plays sound 0x158. Cancel (0x10) pops with sound 0x15a. Confirm (0x40) writes the mode (value + 1)
 * and the volume back to the block's words and pops with sound 0x15a (verified from the words; roles inferred). */
#include "screen.h"
#include "sound.h"

typedef struct PadPortWide { char unknown_00[0x108]; long pressed; } PadPortWide;   /* port 0's +0x108 word read as 64 bits (verified: ld) */

void screen04_input(void)
{
    if (((PadPortWide *)pad_ports)->pressed & 0x5000) {
        int row = menu_block.sound.row;
        int level = menu_block.sound.level;
        unsigned char other = menu_block.sound.other;

        menu_block.sound.row = row == 0;
        menu_block.sound.level = other;
        menu_block.sound.other = level;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x8000) {
        menu_block.sound.level--;
        if (menu_block.sound.level < 0)
            menu_block.sound.level++;
        ui_sound_play(0x158);
        if (menu_block.sound.row == 1)
            sound_set_master(menu_block.sound.level * 0.1f);
    }
    if (pad_ports[0].word_108 & 0x2000) {
        menu_block.sound.level++;
        if (menu_block.sound.row == 0 && menu_block.sound.level >= 3)
            menu_block.sound.level--;
        if (menu_block.sound.row == 1) {
            if (menu_block.sound.level >= 11)
                menu_block.sound.level--;
            sound_set_master(menu_block.sound.level * 0.1f);
        }
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x10) {
        screen_pop();
        ui_sound_play(0x15a);
    }
    if (pad_ports[0].word_108 & 0x40) {
        int mode;
        int volume;

        if (menu_block.sound.row == 0) {
            mode = menu_block.sound.level;
            volume = menu_block.sound.other;
        } else {
            mode = menu_block.sound.other;
            volume = menu_block.sound.level;
        }
        menu_block.sound.volume = volume;
        menu_block.sound.mode = mode + 1;
        screen_pop();
        ui_sound_play(0x15a);
    }
}
