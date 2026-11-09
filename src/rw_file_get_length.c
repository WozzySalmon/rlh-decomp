/* rw_file_get_length 0x159978: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Returns the length field of a file object, 0xa008 bytes into it (verified: disassembly; the name says what it is).
 * file.h declares the parameter as void *. */
#include "file.h"
#include "movie.h"

int rw_file_get_length(void *file)
{
    return ((RwFile *)file)->length;
}
