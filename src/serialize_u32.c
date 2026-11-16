/* serialize_u32 0x1cc170: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the original
 * aligns in place on the buffer parameter, keeping its start in a second local: that leaves the start a copy at
 * entry and reuses a1 for the aligned pointer).
 * Writes (mode bit 0) or reads one word at the
 * buffer rounded up to 4 bytes; returns the bytes used, padding included. */
#include "save.h"

int serialize_u32(void *field, char *buffer, int mode)
{
    char *start = buffer;

    buffer = (char *)(((unsigned int)buffer + 3) & ~3u);
    if (mode & 1)
        *(int *)buffer = *(int *)field;
    else
        *(int *)field = *(int *)buffer;
    return buffer - start + 4;
}
