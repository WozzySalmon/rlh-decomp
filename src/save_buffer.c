/* save_buffer 0x1cccf8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the original sets
 * one buffer variable in both arms and returns it once).
 * Sizes the save buffer. With flag 0x40 it is the
 * fixed 0x7800-byte checkpoint image; otherwise the largest free heap
 * block less 100 bytes, found by allocating and freeing it. Returns the
 * buffer and stores its size in *size. */
#include "save.h"

char *save_buffer(int *size, int flags)
{
    char *buffer;

    if (flags & 0x40) {
        *size = 0x7800;
        buffer = checkpoint_image;
    } else {
        while (stream_read_is_active())
            ;
        mem_layer_push(1, 0);
        *size = heap_state[1] - 100;
        buffer = mem_alloc_tracked(*size);
        mem_free_tracked(buffer);
        mem_layer_pop(1);
    }
    return buffer;
}
