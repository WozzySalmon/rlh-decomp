/* corona_alloc_points 0x1ae460: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Takes a run of *count points from the free-range list: the first range that is big enough, else the largest range (and *count is lowered to its size);
 * returns the first point's index or -1. A used-up range is removed by shifting the later ones down, but the range count is not lowered (verified from the words:
 * the original never stores it back here). */
#include "corona.h"

OWN(0x410324, int corona_range_count);

int corona_alloc_points(int *count)
{
    int want = *count;
    int start;
    int fit;
    int largest;
    int largest_at;
    int i;

    if (want > CORONA_POINT_MAX)
        return -1;
    start = -1;
    fit = -1;
    largest = 0;
    largest_at = -1;
    for (i = 0; i < corona_range_count && start < 0; i++) {
        if (corona_ranges[i].count >= want) {
            fit = i;
            start = corona_ranges[i].start;
        } else if (largest < corona_ranges[i].count) {
            largest = corona_ranges[i].count;
            largest_at = i;
        }
    }
    if (start < 0 && largest > 0) {
        *count = largest;
        start = corona_ranges[largest_at].start;
        fit = largest_at;
    }
    if (start >= 0) {
        if (*count < corona_ranges[fit].count) {
            corona_ranges[fit].start += *count;
            corona_ranges[fit].count -= *count;
        } else {
            for (i = fit; i < corona_range_count - 1; i++) {
                corona_ranges[i].count = corona_ranges[i + 1].count;
                corona_ranges[i].start = corona_ranges[i + 1].start;
            }
        }
        return start;
    }
    return -1;
}
