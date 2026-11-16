/* fx_sort_pairs_by_key_desc 0x18a0b8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since a
 * local pointer p = &pairs[j] set after the pivot store and a local n = j + 1 for the second call's count).
 * Sorts `count` depth/particle pairs by depth, descending, with the last pair
 * as the pivot: walks the pairs from the front, moving each pair whose depth is below the pivot to the back and
 * leaving the ones at or above it in place, puts the pivot between the two parts and sorts each part (inferred
 * from the words; a quicksort, and the order of equal depths is the original's own). Returns nothing (the words
 * keep no result). */
#include "effect.h"

void fx_sort_pairs_by_key_desc(DepthEntry *pairs, int count)
{
    int i, j;
    float pivot;
    DepthEntry last;
    DepthEntry *p;
    int n;

    if (count < 2)
        return;
    j = count - 1;
    i = 0;
    pivot = pairs[j].depth;
    last = pairs[j];
    while (i < j) {
        if (pairs[i].depth < pivot) {
            pairs[j] = pairs[i];
            pairs[i] = pairs[j - 1];
            j--;
        } else {
            i++;
        }
    }
    pairs[j] = last;
    p = &pairs[j];
    fx_sort_pairs_by_key_desc(pairs, j);
    n = j + 1;
    fx_sort_pairs_by_key_desc(p + 1, count - n);
}
