/* particle_burst_reset 0x1bcb30: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * clears the stamp of each of the 256 particle bursts (last to first) and the fresh and stamp words of the 16
 * flash records, and marks the particle system ready (verified from the words). */
#include "burst.h"

/* flash is an int cursor on purpose: the original compares it signed (verified: slt). */
void particle_burst_reset(void)
{
    int i;
    int flash;

    for (i = 255; i >= 0; i--)
        particle_bursts[i].stamp = 0;
    flash = (int)flash_records;
    do {
        ((FlashRecord *)flash)->fresh = 0;
        ((FlashRecord *)flash)->stamp = 0;
        flash += 80;
    } while (flash < (int)flash_records + 16 * 80);
    particle_system_ready = 1;
}
