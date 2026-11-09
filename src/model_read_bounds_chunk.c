/* model_read_bounds_chunk 0x1a0a38: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Reads a model's bounds from a RenderWare stream (verified: disassembly): finds the next struct chunk (type 1) and
 * accepts it when its library version is 0x31000 to 0x32000 (the RenderWare 3.1 range: inferred), clears the 24-byte
 * box and reads the chunk's bytes into it. Returns 1 when all of the chunk was read, else 0. */
#include "model.h"
#include "system.h"

int model_read_bounds_chunk(void *stream, RwBBox *box)
{
    int length, version;

    if (RwStreamFindChunk(stream, 1, &length, &version) && (unsigned int)(version - 0x31000) <= 0x1000) {
        memset(box, 0, 24);
        return RwStreamRead(stream, box, length) == length;
    }
    return 0;
}
