/* oneshot_clear_prefetched 0x191530: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stops the prefetched one-shot sound
 * of a slot, or of all 8 slots when the slot is -1 (the handles stay). */
#include "sound.h"

void oneshot_clear_prefetched(int slot)
{
    int i;

    if (slot == -1) {
        for (i = 0; i < 8; i++)
            if (sound_handle_status(oneshot_handles[i]))
                sound_handle_stop(oneshot_handles[i]);
    } else if (sound_handle_status(oneshot_handles[slot])) {
        sound_handle_stop(oneshot_handles[slot]);
    }
}
