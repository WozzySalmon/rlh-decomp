/* oneshot_prefetch 0x1913e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Prefetches a one-shot sound into a slot:
 * stops a handle still valid there (with a warning), then looks the sound
 * id up in the sound records and keeps the handle of its descriptor. */
#include "sound.h"
#include "system.h"

void oneshot_prefetch(int id, int volume, int slot)
{
    int *handle = &oneshot_handles[slot];
    SoundRecord *record;
    int i;

    if (sound_handle_status(*handle)) {
        debug_printf("[AI_PrefetchOneshot]\tWARNING : Valid handle already stored in slot %d!  Stored handle will be flushed!\n");   /* the original passes no argument: %d prints whatever a1 holds (verified: the debug text buffer differed with slot) */
        sound_handle_stop(*handle);
    }
    if (id != 0 && sound_track_count < 0x32) {
        record = sound_records;
        for (i = 0; i < sound_record_count; i++, record++) {
            if (record->id == id && record->track != 0)
                *handle = sound_descriptor_volume((char *)record->track + 4, volume);
        }
    }
}
