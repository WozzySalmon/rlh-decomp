/* strings_load 0x1de4f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Reads the string file (strings.res, 31259 bytes) into a 64-aligned block of layer 2 kept in strings_file_buffer
 * and strings_res, then (whether or not the file opened) computes the chapter offsets (verified from the words;
 * roles inferred). */
#include "strings.h"
#include "screen.h"
#include "mem.h"
#include "engine_init.h"
#include "renderware.h"

void strings_load(void)
{
    void *stream;

    mem_layer_push(2, 0);
    strings_file_buffer = mem_alloc_aligned_tracked(64, 31259);
    mem_layer_pop(2);
    strings_res = strings_file_buffer;
    stream = stream_open_cdrom_path("strings.res", 1);
    if (stream) {
        RwStreamRead(stream, strings_file_buffer, 31259);
        RwStreamClose(stream, 0);
    }
    strings_chapter_offsets();
}
