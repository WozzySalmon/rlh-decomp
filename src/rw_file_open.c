/* rw_file_open 0x159b70: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The open entry of the game's file-interface table: calls rw_file_open_impl with its two arguments and returns the
 * record (verified: the words; it is a call, not a tail call, in the original). */
#include "file.h"

void *rw_file_open(const char *name, const char *mode)
{
    return rw_file_open_impl(name, mode);
}
