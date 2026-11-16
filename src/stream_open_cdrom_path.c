/* stream_open_cdrom_path 0x1d1980: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Builds the cdrom path of `name` in a local buffer and opens it as a RenderWare file stream (type 2) with
 * `access`; returns the stream (verified; the buffer's size is inferred from the frame). */
#include "engine_init.h"
#include "file.h"
#include "renderware.h"

void *stream_open_cdrom_path(char *name, int access)
{
    char path[112];

    cdrom_path_build(name, path);
    return RwStreamOpen(2, access, path);
}
