/* file_free_alloc 0x158040: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * frees a record made by file_load_alloc: its data first, then the record, through
 * RenderWare's free function (verified: disassembly). */
#include "file.h"

void file_free_alloc(void *buffer)
{
    RwMemoryInterface *memory = RwOsGetMemoryInterface();

    memory->release(((LoadedFile *)buffer)->data);
    memory->release(buffer);
}
