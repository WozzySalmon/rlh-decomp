/* matanim_stream_read_string 0x150970: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Reads a length-prefixed string into a new zeroed menu buffer and returns it; 0 for an empty one (the buffer is
 * still allocated, as the original). */
#include "matanim.h"
#include "mem.h"
#include "system.h"

char *matanim_stream_read_string(void *stream)
{
    int length;
    char *text;

    matanim_stream_read_bytes(&length, stream, 4);
    mem_layer_push(0, 0);
    text = menu_alloc(length + 1);
    memset(text, 0, length + 1);
    mem_layer_pop(0);
    if (length == 0)
        return 0;
    matanim_stream_read_bytes(text, stream, length);
    return text;
}
