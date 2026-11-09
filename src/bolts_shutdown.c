/* bolts_shutdown 0x186040: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees the record array if there is one, destroys the pipeline, clears the active list, count and free list; returns 0 (verified). */
#include "bolt.h"
#include "mem.h"
#include "save.h"

int bolts_shutdown(void)
{
    if (bolt_pool.records != 0) {
        mem_free_tracked(bolt_pool.records);
        bolt_pool.records = 0;
    }
    bolt_pipeline_destroy();
    bolt_pool.count = 0;
    bolt_pool.free = 0;
    bolt_pool.active = 0;
    return 0;
}
