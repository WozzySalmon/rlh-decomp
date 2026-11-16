/* section_stream_load_done 0x1e8488: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The completion callback of a section's stream read. It prints "Data stream complete, processing...", builds the
 * section being streamed, prints again, then clears section_stream_pending and sets section_stream_section to -1.
 * Its two arguments are stored on its stack and the address of the pair is the second argument of section_build
 * (verified from the words; what section_build does with that pointer is open). */
#include "world.h"
#include "system.h"

void section_stream_load_done(int arg1, int arg2)
{
    int args[2];

    args[0] = arg1;
    args[1] = arg2;
    debug_printf("Data stream complete, processing...\n");
    section_build(section_stream_section, (int)args);
    debug_printf("Processing complete.\n");
    section_stream_pending = 0;
    section_stream_section = -1;
}
