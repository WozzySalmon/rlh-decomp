/* path_nearest_of_wrapper 0x1cbce8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts a path_nearest_of search afresh
 * (first = 1, limit 0) and returns the index it found, `count` when none
 * (verified). */
#include "path.h"

int path_nearest_of_wrapper(Actor *actor, PathNode *from, int count, PathNode **candidates, float *distance)
{
    int index;

    index = count;
    if (path_nearest_of(actor, from, count, candidates, &index, distance, 1, 0.0f))
        return index;
    return count;
}
