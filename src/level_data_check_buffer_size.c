/* level_data_check_buffer_size 0x1ea218: byte for byte the original's (match_check.py: MATCH, 2026-11-13,
 * written).
 * Logs a warning when size is more than the largest free block (heap_state[1], 0x364ef4;
 * inferred role), then returns the stream buffer's usable size (verified: the words; the first argument is not read). */
#include "level_data.h"
#include "save.h"
#include "stream.h"
#include "system.h"

unsigned int level_data_check_buffer_size(char **out, int size)
{
    if ((unsigned int)heap_state[1] < (unsigned int)size)
        debug_printf("WARNING!!! LargestChunk too big for stream buffer.\n");
    return stream_buffer_usable_size();
}
