/* file_length_from_handle 0x157ab8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * the length of an open file: seeks to its end (whence 2) for the length, back
 * to the start, returns the length; 0 for a negative handle (verified: disassembly). */
#include "file.h"

int file_length_from_handle(int fd)
{
    int length;

    if (fd >= 0) {
        length = sceLseek(fd, 0, 2);
        sceLseek(fd, 0, 0);
        return length;
    }
    return 0;
}
