/* file_seek 0x157bc8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * sceLseek, called and its result returned (verified: disassembly). */
#include "file.h"

int file_seek(int fd, int offset, int whence)
{
    return sceLseek(fd, offset, whence);
}
