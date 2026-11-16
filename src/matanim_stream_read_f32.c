/* matanim_stream_read_f32 0x150948: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Reads 4 bytes from the loader's data and returns them as an int (the export's name says f32; the disassembly
 * returns v0). */
#include "matanim.h"

int matanim_stream_read_f32(void *stream)
{
    int value;

    matanim_stream_read_bytes(&value, stream, 4);
    return value;
}
