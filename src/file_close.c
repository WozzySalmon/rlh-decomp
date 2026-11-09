/* file_close 0x157a08: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * a jump to sceClose (verified: disassembly). The original returns sceClose's result; the
 * prototype in file.h is void. */
#include "file.h"

void file_close(int fd)
{
    sceClose(fd);
}
