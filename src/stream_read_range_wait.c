/* stream_read_range_wait 0x1d9380: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * If a sound stream read is in flight (its stream index is set), logs a warning, waits for the sound stream to
 * finish and completes the read (stream_read_range_finish) (verified from the words). */
#include "stream.h"
#include "sound.h"
#include "system.h"

void stream_read_range_wait(void)
{
    if (stream_read.stream_index != 0) {
        debug_printf("WARNING: Blocking stream\n");
        sound_stream_wait(stream_read.stream_index);
        stream_read_range_finish();
    }
}
