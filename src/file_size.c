/* file_size 0x157a60: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The length of a disc file, 0 if it cannot be opened (verified). */
#include "file.h"
#include "state.h"

int file_size(const char *name)
{
    int size = 0;
    int fd = file_open_read(name, 1);

    if (fd >= 0) {
        size = file_length_from_handle(fd);
        file_close(fd);
    }
    return size;
}
