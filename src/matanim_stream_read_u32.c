/* matanim_stream_read_u32 0x150920: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Reads 4 bytes from the loader's data and returns them as a float (the export's name says u32; the disassembly
 * returns f0). */
#include "matanim.h"

float matanim_stream_read_u32(void *stream)
{
    float value;

    matanim_stream_read_bytes(&value, stream, 4);
    return value;
}
