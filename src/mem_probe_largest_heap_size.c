/* mem_probe_largest_heap_size 0x1bbb90: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * binary-searches between 100 MB and 200 MB for the largest block memalign will give (64-aligned), freeing each
 * probe (inferred). Returns it. */
#include "mem.h"
#include "system.h"

int mem_probe_largest_heap_size(void)
{
    unsigned int high = 0xc800000;
    unsigned int low = 0;
    unsigned int mid = 0x6400000;
    void *block;

    do {
        block = memalign(64, mid);
        if (block != 0)
            low = mid;
        else
            high = mid;
        if (block)
            free(block);
        mid = (high + low) >> 1;
    } while (mid != low && mid != high);
    return mid;
}
