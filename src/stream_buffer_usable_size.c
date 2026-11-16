/* stream_buffer_usable_size 0x1d95a0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The stream buffer's length less 6144 bytes (verified from the words; the role is inferred). */
#include "stream.h"

OWN(0x410750, int stream_read_length);   /* stream.h names it; the original reaches it gp-relative (it is this file's small data) */

int stream_buffer_usable_size(void)
{
    return stream_read_length - 6144;
}
