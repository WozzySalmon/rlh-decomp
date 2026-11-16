/* level_data_read_in_place_to_ptr 0x1ea1e8: byte for byte the original's (match_check.py: MATCH, 2026-11-13,
 * written).
 * Ignores its first argument; reads size bytes of the level data file in place through the
 * stream buffer and stores where they are in *out (verified: the words; the first argument is the file, passed along by the caller). */
#include "level_data.h"

void level_data_read_in_place_to_ptr(int unused, char **out, int size, const char *name)
{
    *out = level_data_read_in_place(name, size);
}
