/* screen07_exit 0x16ebc0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Leaving the control-scheme picker (screen 7): the picker's cursor
 * (byte 5 of the menu_block block) takes the low byte of the pad port 0 word at +0x1c4 (vibration_off), scheme_picker_returned is set to 1
 * (screen06_enter then keeps its block), and the control scheme (the byte at pad port 0 +0x1c0) is put back to the byte kept at +8 of the block (verified from the words;
 * roles inferred). */
#include "screen.h"
#include "input.h"

OWN(0x40fd10, int scheme_picker_returned);   /* screen06_enter reads and clears it (verified) */

void screen07_exit(void)
{
    unsigned char *pad = (unsigned char *)pad_ports;
    unsigned char vibration, saved;

    saved = menu_block.bytes[8];
    scheme_picker_returned = 1;
    pad[448] = saved;
    vibration = pad[452];
    menu_block.bytes[5] = vibration;
}
