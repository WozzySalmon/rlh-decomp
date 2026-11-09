/* file_load_alloc 0x157f90: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * opens `name` ("rb") through RenderWare's file calls, allocates an 8-byte record and
 * a buffer of the file's length through RenderWare's allocator, reads the whole file into the buffer and returns
 * the record (data, size); 0 when the file cannot be opened (verified: disassembly). */
#include "file.h"

LoadedFile *file_load_alloc(const char *name)
{
    RwMemoryInterface *memory = RwOsGetMemoryInterface();
    LoadedFile *file = memory->allocate(8);
    void *handle = rw_file_open(name, "rb");
    int length;
    void *data;

    if (handle == 0)
        return 0;
    length = rw_file_get_length(handle);
    data = memory->allocate(length);
    file->size = length;
    file->data = data;
    rw_file_read(data, 1, length, handle);
    rw_file_close(handle);
    return file;
}
