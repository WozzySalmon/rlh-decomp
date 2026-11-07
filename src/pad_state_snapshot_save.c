/* pad_state_snapshot_save 0x157e78: runs a pad update, then copies words of the
 * live pad record (pad_ports[0] at 0x34fdc0, +0x100..+0x154, +0x18c) into pad_saved. The export
 * merges 0x157e98 (the copy, a jump from the first routine) into this one. */
#include "input.h"

#define SAVE(dst, src) pad_saved[dst] = ((PadPortsView *)pad_ports)->words[(src) / 4]

void pad_state_snapshot_save(void)
{
    pad_update_ports();
    SAVE(0, 0x100); SAVE(1, 0x104); SAVE(2, 0x108); SAVE(3, 0x10c);
    SAVE(4, 0x118); SAVE(5, 0x11c); SAVE(6, 0x120); SAVE(7, 0x124);
    SAVE(8, 0x128); SAVE(9, 0x12c); SAVE(10, 0x130); SAVE(11, 0x134);
    SAVE(12, 0x138); SAVE(13, 0x13c); SAVE(14, 0x140); SAVE(15, 0x144);
    SAVE(16, 0x148); SAVE(17, 0x14c); SAVE(18, 0x150); SAVE(19, 0x154);
    SAVE(20, 0x18c);
}
