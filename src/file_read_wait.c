/* file_read_wait 0x157be8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * starts an sceRead of `size` bytes and polls sceIoctl command 1 until it reports the
 * operation done; returns 1 (verified: disassembly). */
#include "file.h"

int file_read_wait(int fd, void *buffer, int size)
{
    int status;

    sceRead(fd, buffer, size);
    do {
        sceIoctl(fd, 1, &status);
    } while (status != 0);
    return 1;
}
