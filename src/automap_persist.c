/* automap_persist 0x168a48: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The automap's part of the save stream: flag 1
 * writes it, flag 2 reads it; returns the bytes used (verified). */
#include "automap.h"

int automap_persist(int flags, char *buffer)
{
    char *start = buffer;

    if (flags & 1) {
        buffer += automap_persist_save(buffer);
    } else if (flags & 2) {
        buffer += automap_persist_load(buffer);
    }
    return buffer - start;
}
