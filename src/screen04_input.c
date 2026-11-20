/* screen04_input 0x16d1c0: UNCHECKED (match_check.py: NO MATCH, 51 words differ, ours 121 words, original 120; the
 * sound level is kept in a register and sign-extended with a shift pair where the original reloads the byte (lbu,
 * then lb after the store), one word more in ours; 2026-11-20: was a forced match, its empty asm dropped by the
 * owner's rule of 2026-11-19).
 * The sound options
 * screen's input. Pad bits 0x1000 / 0x4000 (up, down) swap the cursor row (0 output
 * mode, 1 volume) and the two rows' values (menu_block.sound.level is the active row's value, .other the other's) and play sound 0x158. Left (0x8000)
 * lowers and right (0x2000) raises the active value, clamped to 0..2 for the output mode and 0..10 for the volume; on the volume row it applies
 * level / 10 with sound_set_master at once; each plays sound 0x158. Cancel (0x10) pops with sound 0x15a. Confirm (0x40) writes the mode (value + 1)
 * and the volume back to the block's words and pops with sound 0x15a (verified from the words; roles inferred).
 * The empty asm marks the level byte as touched so the compiler reloads it for the multiply, as the original does
 * (verified: the original's lbu/addiu/sb/lb at +0x118); it writes no instruction. The confirm block reads and writes
 * through a SoundMenu pointer so the block's address is built once, as the original's is (inferred: the source form;
 * verified: the words). */
#include "screen.h"
#include "sound.h"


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
    if (pad_ports[0].pressed & 0x8000) {
        menu_block.sound.level--;
        if (menu_block.sound.level < 0)
            menu_block.sound.level++;
        ui_sound_play(0x158);
        if (menu_block.sound.row == 1)
            sound_set_master(menu_block.sound.level * 0.1f);
    }
    if (pad_ports[0].pressed & 0x2000) {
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
    if (pad_ports[0].pressed & 0x10) {
        screen_pop();
        ui_sound_play(0x15a);
    }
    if (pad_ports[0].pressed & 0x40) {
        int mode;
        int volume;

        SoundMenu *snd = &menu_block.sound;
        if (snd->row == 0) {
            mode = snd->level;
            volume = snd->other;
        } else {
            mode = snd->other;
            volume = snd->level;
        }
        snd->volume = volume;
        snd->mode = mode + 1;
        screen_pop();
        ui_sound_play(0x15a);
    }
}
