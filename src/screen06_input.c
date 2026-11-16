/* screen06_input 0x16e328: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The controls options screen's input. Up (0x1000) / down (0x4000) move the cursor row around 0..2 (wrapping)
 * and, on row 1 or 2, copy that row's value to the working byte; sound 0x158. Left or right (0xa000) flips the value of row 1 (vibration_off) or
 * row 2 (the arm toggle) and plays sound 0x157 (verified). Cancel (0x10) pops with sound 0x15a. Confirm (0x40) on row 0 pushes screen 7
 * (screen_push_enter(7, 1)); otherwise writes the scheme byte and vibration_off back to pad port 0 and player_arm_toggle from the block, pops;
 * both play 0x15a (verified from the words; roles inferred). */
#include "screen.h"
#include "player.h"

typedef struct PadPortWide { char unknown_00[0x108]; long pressed; } PadPortWide;   /* port 0's +0x108 word read as 64 bits (verified: ld) */

void screen06_input(void)
{
    if (pad_ports[0].word_108 & 0x1000) {
        menu_block.controls.row--;
        if (menu_block.controls.row < 0)
            menu_block.controls.row = 2;
        if (menu_block.controls.row == 1)
            menu_block.controls.value = menu_block.controls.vibration_off;
        if (menu_block.controls.row == 2)
            menu_block.controls.value = menu_block.controls.arm_toggle;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x4000) {
        menu_block.controls.row++;
        if (menu_block.controls.row >= 3)
            menu_block.controls.row = 0;
        if (menu_block.controls.row == 1)
            menu_block.controls.value = menu_block.controls.vibration_off;
        if (menu_block.controls.row == 2)
            menu_block.controls.value = menu_block.controls.arm_toggle;
        ui_sound_play(0x158);
    }
    if (((PadPortWide *)pad_ports)->pressed & 0xa000) {
        if (menu_block.controls.row == 1) {
            menu_block.controls.value = menu_block.controls.value == 0;
            menu_block.controls.vibration_off = menu_block.controls.value;
            ui_sound_play(0x157);
        }
        if (menu_block.controls.row == 2) {
            menu_block.controls.value = menu_block.controls.value == 0;
            menu_block.controls.arm_toggle = menu_block.controls.value;
            ui_sound_play(0x157);
        }
    }
    if (pad_ports[0].word_108 & 0x10) {
        screen_pop();
        ui_sound_play(0x15a);
    }
    if (pad_ports[0].word_108 & 0x40) {
        if (menu_block.controls.row == 0) {
            screen_push_enter(7, 1);
        } else {
            *(unsigned char *)pad_ports[0].unknown_1c0 = menu_block.controls.scheme;
            pad_ports[0].vibration_off = menu_block.controls.vibration_off;
            if (menu_block.controls.arm_toggle != 0)
                player_arm_toggle = 1;
            else
                player_arm_toggle = 0;
            screen_pop();
        }
        ui_sound_play(0x15a);
    }
}
