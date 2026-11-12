/* pad_state_snapshot_save 0x157e78: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Runs a pad update, then hands over to the
 * snapshot's copy half at 0x157e98 (unnamed in the export, which merges it into
 * this range: copies words of the live pad record pad_ports[0] at 0x34fdc0,
 * +0x100..+0x154 and +0x18c, into pad_saved). */
#include "input.h"

void pad_state_snapshot_save(void)
{
    pad_update_ports();
    pad_state_snapshot_copy();
}
