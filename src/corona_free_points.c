/* corona_free_points 0x1ae5b0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Gives a corona's points back to the free-range list (verified from the words): finds the range that ends just before the run (the test compares against first - 1, as the
 * original does) and the range that starts right after it, merges the run into them (closing the gap by copying later ranges up one slot, as the original does) or adds
 * it as a new range at the end. */
#include "corona.h"

OWN(0x410324, int corona_range_count);

void corona_free_points(Corona *corona)
{
    int first;
    int count;
    int before;
    int after;
    int i;
    int j;

    if (!corona->active)
        return;
    count = corona->count;
    first = corona->points - corona_points;
    if ((unsigned)first > CORONA_POINT_MAX)
        return;
    before = -1;
    after = -1;
    for (i = 0; i < corona_range_count; i++) {
        if (corona_ranges[i].start + corona_ranges[i].count == first - 1)
            before = i;
        else if (corona_ranges[i].start == first + count)
            after = i;
    }
    if (before >= 0) {
        if (after >= 0) {
            corona_ranges[before].count += count + corona_ranges[after].count;
            for (j = after + 1; j < corona_range_count; j++) {
                corona_ranges[j + 1].start = corona_ranges[j].start;
                corona_ranges[j + 1].count = corona_ranges[j].count;
            }
            corona_range_count = corona_range_count - 1;
            return;
        }
        corona_ranges[before].count += count;
        return;
    }
    if (after >= 0) {
        corona_ranges[after].start = first;
        corona_ranges[after].count += count;
        return;
    }
    corona_ranges[corona_range_count].start = first;
    corona_ranges[corona_range_count].count = count;
    corona_range_count = corona_range_count + 1;
}
