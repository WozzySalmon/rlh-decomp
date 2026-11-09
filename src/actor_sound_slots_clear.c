/* actor_sound_slots_clear 0x1954c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the 8 one-shot handles (32 bytes at 0x341840) and the playing-track count; called at level load
 * (verified from the disassembly). */
#include "sound.h"
#include "system.h"

OWN(0x410114, int sound_track_count);   /* sound.h names it */

void actor_sound_slots_clear(void)
{
    memset(oneshot_handles, 0, 32);
    sound_track_count = 0;
}
