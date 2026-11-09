/* corona_reset 0x1ae400: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Resets the corona pool: one free range of 256 points starting at 0, no coronas made, ready flag 1 (verified from the words). */
#include "corona.h"

OWN(0x410320, int corona_count);
OWN(0x410324, int corona_range_count);
OWN(0x410328, int corona_ready);

void corona_reset(void)
{
    int i;
    CoronaRange *range = corona_ranges;

    corona_range_count = 1;
    corona_ranges[0].start = 0;
    range->count = CORONA_POINT_MAX;
    for (i = CORONA_MAX - 1; i >= 0; i--)
        coronas[i].active = 0;
    corona_count = 0;
    corona_ready = 1;
}
