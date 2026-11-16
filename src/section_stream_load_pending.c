/* section_stream_load_pending 0x1e8608: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Returns 1 while a section's asynchronous stream read is in flight, else 0 (verified: the port's note and the
 * words). */
#include "world.h"

int section_stream_load_pending(void)
{
    return section_stream_pending;
}
