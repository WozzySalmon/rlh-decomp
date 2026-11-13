/* section_request_load 0x1e8610: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Prints "blocked %i" with the section number, then waits for the pending stream read
 * range to finish (stream_read_range_wait) (verified: disassembly). */
#include "script_actions.h"
#include "stream.h"
#include "system.h"

void section_request_load(int section)
{
    printf("blocked %i\n", section);
    stream_read_range_wait();
}
