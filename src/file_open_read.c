/* file_open_read 0x1579d0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Opens `name` on the disc (cdrom0: path) with `mode`. */
#include "file.h"

int file_open_read(const char *name, int mode)
{
    char path[128];   /* inferred: the frame has room for 0x80 */

    cdrom_path_build(name, path);
    return sceOpen(path, mode);
}
