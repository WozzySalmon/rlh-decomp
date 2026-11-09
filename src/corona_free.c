/* corona_free 0x1ae9a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the pool's corona count and its ready flag (verified from the words). */
#include "corona.h"

OWN(0x410320, int corona_count);
OWN(0x410328, int corona_ready);

void corona_free(void)
{
    corona_count = 0;
    corona_ready = 0;
}
