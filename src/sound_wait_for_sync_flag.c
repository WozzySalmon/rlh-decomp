/* sound_wait_for_sync_flag 0x15e838: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Spins until sound_sync_pending (cleared elsewhere, by sound_iop_sync_step) becomes nonzero (verified: disassembly). */
#include "sound.h"

OWN(0x40fb3c, int sound_sync_pending);   /* the sync flag (verified: gp-relative here; the header's declaration) */

void sound_wait_for_sync_flag(void)
{
    while (*(volatile int *)&sound_sync_pending == 0)
        ;
}
