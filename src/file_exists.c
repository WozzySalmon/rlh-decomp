/* file_exists 0x157a10: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * 1 if a disc file of that name opens (it is closed again), 0 for a null name (verified). */
#include "file.h"
#include "timer.h"

int file_exists(const char *name)
{
    int fd;

    if (name == 0)
        return 0;
    fd = file_open_read(name, 1);
    if (fd >= 0)
        file_close(fd);
    return fd >= 0;
}
