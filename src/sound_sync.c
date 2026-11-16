/* sound_sync 0x15f208: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Waits for a vblank, runs the IOP sync step and waits for the sync flag. */
#include "sound.h"
#include "screen.h"

int sound_sync(void)
{
    wait_vblank();
    sound_iop_sync_step();
    sound_wait_for_sync_flag();
    return 0;
}
