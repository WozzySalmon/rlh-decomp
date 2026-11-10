/* oneshot_play_prefetched 0x1914c8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts the one-shot sound prefetched
 * in a slot, or says the slot's handle is invalid. */
#include "sound.h"
#include "system.h"

void oneshot_play_prefetched(int slot)
{
    if (!sound_handle_status(oneshot_handles[slot]))
        debug_printf("[AI_PlayPrefetchedOneshot]\tERROR : Handle stored in slot %d is invalid!\n", slot);
    else
        sound_handle_start(oneshot_handles[slot]);
}
