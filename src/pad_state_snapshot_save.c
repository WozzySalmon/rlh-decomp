/* pad_state_snapshot_save 0x157e78: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Runs a pad update, then hands over to the snapshot's copy half, pad_state_snapshot_copy, written below. */
#include "input.h"

void pad_state_snapshot_save(void)
{
    pad_update_ports();
    pad_state_snapshot_copy();
}

/* pad_state_snapshot_copy 0x157e98 (no export entry: the export folds it into the range above, so it is written here and
 * compared as part of it; MATCH since 2026-12-25). Copies port 0's button words, its 16 analog words and one more into
 * pad_saved (verified from the words, the order of the first four too). */
void pad_state_snapshot_copy(void)
{
    pad_saved.buttons = pad_ports[0].buttons;
    pad_saved.pressed = pad_ports[0].pressed;
    pad_saved.released = pad_ports[0].released;
    pad_saved.buttons_up = pad_ports[0].buttons_up;
    pad_saved.analog[0] = pad_ports[0].analog[0];
    pad_saved.analog[1] = pad_ports[0].analog[1];
    pad_saved.analog[2] = pad_ports[0].analog[2];
    pad_saved.analog[3] = pad_ports[0].analog[3];
    pad_saved.analog[4] = pad_ports[0].analog[4];
    pad_saved.analog[5] = pad_ports[0].analog[5];
    pad_saved.analog[6] = pad_ports[0].analog[6];
    pad_saved.analog[7] = pad_ports[0].analog[7];
    pad_saved.analog[8] = pad_ports[0].analog[8];
    pad_saved.analog[9] = pad_ports[0].analog[9];
    pad_saved.analog[10] = pad_ports[0].analog[10];
    pad_saved.analog[11] = pad_ports[0].analog[11];
    pad_saved.analog[12] = pad_ports[0].analog[12];
    pad_saved.analog[13] = pad_ports[0].analog[13];
    pad_saved.analog[14] = pad_ports[0].analog[14];
    pad_saved.analog[15] = pad_ports[0].analog[15];
    pad_saved.unknown_50 = pad_ports[0].unknown_18c;
}
