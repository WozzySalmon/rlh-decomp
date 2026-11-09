/* file_write_all 0x157c30: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * opens `name` for writing (flags 0x602: create, truncate), prints a message when the open
 * fails (and goes on to write to the bad handle), writes the buffer and closes it by a tail call (verified:
 * disassembly). */
#include "file.h"
#include "system.h"

void file_write_all(const char *name, const void *buffer, int size)
{
    int fd = sceOpen(name, 0x602);

    if (fd < 0)
        debug_printf("Save file, %s, failed!!!!!  MemLoc = %u, Filesize = %d\n", name, buffer, size);
    sceWrite(fd, buffer, size);
    sceClose(fd);
}
